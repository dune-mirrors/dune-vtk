#pragma once

#include <cassert>
#include <array>

#include <dune/common/exceptions.hh>
#include <dune/geometry/type.hh>
#include <dune/localfunctions/lagrange/equidistantpoints.hh>

namespace Dune {

namespace Impl {
  // forward declaration
  template <class K, unsigned int dim>
  class VtkLagrangePointSetBuilder;
}


/// \brief A set of lagrange points compatible with the numbering of VTK
/**
 * \tparam K    Field-type for the coordinates
 * \tparam dim  Dimension of the coordinates
 **/
template <class Field, unsigned int dim>
class VtkLagrangePointSet
    : public EmptyPointSet<K, dim>
{
  using Super = EmptyPointSet<K, dim>;

public:
  static const unsigned int dimension = dim;

  VtkLagrangePointSet (std::size_t order)
    : Super(order)
  {
    assert(order > 0);
  }

  /// Fill the lagrange points for the given geometry type
  void build (GeometryType gt)
  {
    assert(gt.dim() == dimension);
    builder_(gt, order(), points_);
  }

  /// Fill the lagrange points for the given topology type `Topology`
  template <class Topology>
  bool build ()
  {
    build(GeometryType(Topology{}));
    return true;
  }

  /// Returns whether the point set support the given topology type `Topology` and can
  /// generate point for the given order.
  template <class Topology>
  static bool supports (std::size_t order)
  {
    return true;
  }

  using Super::order;

private:
  using Super::points_;
  Impl::VtkLagrangePointSetBuilder<K,dim> builder_;
};


namespace Impl {

template <class K, unsigned int dim>
class VtkLagrangePointSetBuilder
{
public:
  template <class Points>
  void operator()(GeometryType, unsigned int, Points& points) const
  {
    DUNE_THROW(Dune::NotImplemented,
      "Lagrange points not yet implemented for this GeometryType.");
  }
};


// Lagrange points on point geometries
template <class K>
class VtkLagrangePointSetBuilder<K,0>
{
  static constexpr int dim = 0;
  using LP = LagrangePoint<K,dim>;
  using Vec = typename LP::Vector;
  using Key = LocalKey;

public:
  template <class Points>
  void operator()(GeometryType gt, unsigned int, Points& points) const
  {
    assert(gt.isVertex());
    points.push_back(LP{Vec{},Key{0,0,0}});
  }
};


// Lagrange points on line geometries
template <class K>
class VtkLagrangePointSetBuilder<K,1>
{
  static constexpr int dim = 1;
  using LP = LagrangePoint<K,dim>;
  using Vec = typename LP::Vector;
  using Key = LocalKey;

public:
  template <class Points>
  void operator()(GeometryType gt, unsigned int order, Points& points) const
  {
    assert(gt.isLine());

    // Vertex nodes
    points.push_back(LP{Vec{0.0}, Key{0,dim,0}});
    points.push_back(LP{Vec{1.0}, Key{1,dim,0}});

    if (order > 1) {
      // Inner nodes
      Vec p{0.0};
      for (unsigned int i = 0; i < order-1; i++)
      {
        p[0] += 1.0 / order;
        points.push_back(LP{p,Key{0,dim-1,i}});
      }
    }
  }
};


// Lagrange points on 2d geometries
template <class K>
class VtkLagrangePointSetBuilder<K,2>
{
  static constexpr int dim = 2;
  using LP = LagrangePoint<K,dim>;
  using Vec = typename LP::Vector;
  using Key = LocalKey;

public:
  template <class Points>
  void operator()(GeometryType gt, unsigned int order, Points& points) const
  {
    std::size_t nPoints = numLagrangePoints(gt.id(), 2, order);

    if (gt.isTriangle())
      buildTriangle(nPoints, order, points);
    else if (gt.isQuadrilateral())
      buildQuad(nPoints, order, points);
    else {
      DUNE_THROW(Dune::NotImplemented,
        "Lagrange points not yet implemented for this GeometryType.");
    }

    assert(points.size() == nPoints);
  }

private:
  template <class Points>
  void buildTriangle(std::size_t nPoints, int order, Points& points) const
  {
    points.reserve(nPoints);

    auto calcKey = [&points,order](unsigned int codim, bool inner, int d, unsigned int i) -> Key
    {
      if (inner) {
        unsigned int index = points.size() - 3 - 3*(order-1);
        return Key{0, 0, index};
      }
      else { // vertex/edge nodes
        unsigned int entityIndex = (3 - d) % 3;
        return Key{entityIndex, codim, i};
      }
    };


    double max = double(order);
    double min = 0.0;
    std::array<K,3> p;

    int ord = order;
    for (; ord > 0; ord -= 3)
    {
      const double min_over_order = min / order;
      const double max_over_order = max / order;

      // Vertex nodes
      points.push_back(LP{Vec{min_over_order, min_over_order}, calcKey(dim, ord < order, 0, 0)});
      points.push_back(LP{Vec{max_over_order, min_over_order}, calcKey(dim, ord < order, 2, 0)});
      points.push_back(LP{Vec{min_over_order, max_over_order}, calcKey(dim, ord < order, 1, 0)});

      // Edge nodes
      if (ord > 1)
      {
        for (int d = 0; d < 3; d++)
        {
          p[d] = min_over_order;
          p[(d + 1) % 3] = min_over_order;
          p[(d + 2) % 3] = max_over_order;
          for (int i = 0; i < ord - 1; i++)
          {
            p[d] += 1.0 / order;
            p[(d + 2) % 3] -= 1.0 / order;

            Key key = calcKey(dim-1, ord < order, d, i);
            points.push_back(LP{Vec{p[0],p[1]}, key});
          }
        }
      }
      max -= 2.0;
      min += 1.0;
    }

    // Center node
    if (ord == 0)
    {
      const double min_over_order = min / order;
      points.push_back(LP{Vec{min_over_order, min_over_order}, calcKey(dim-2, true, 0, 0)});
    }
  }


  template <class Points>
  void buildQuad(std::size_t nPoints, int order, Points& points) const
  {
    points.resize(nPoints);

    const int orders[2] = {order, order};
    std::array<Vec,4> nodes{Vec{0., 0.}, Vec{1., 0.}, Vec{1., 1.}, Vec{0., 1.}};

    for (int n = 0; n <= orders[1]; ++n)
    {
      for (int m = 0; m <= orders[0]; ++m)
      {
        int idx = pointIndexFromIJ(m, n, orders);

        const double r = double(m) / orders[0];
        const double s = double(n) / orders[1];
        Vec p = (1.0 - r) * (nodes[3] * s + nodes[0] * (1.0 - s)) +
                r *         (nodes[2] * s + nodes[1] * (1.0 - s));
        points[idx] = LP{p, calcQuadKey(n,m,orders)};
      }
    }
  }

private:
  int pointIndexFromIJ(int i, int j, const int order[2]) const
  {
    const bool jbdy = (i == 0 || i == order[0]);
    const bool ibdy = (j == 0 || j == order[1]);
    // How many boundaries do we lie on at once?
    int nbdy = (jbdy ? 1 : 0) + (ibdy ? 1 : 0);

    if (nbdy == 2) // Vertex DOF
    { // ijk is a corner node. Return the proper index (somewhere in [0,7]):
      return (i ? (j ? 2 : 1) : (j ? 3 : 0));
    }

    int offset = 4;
    if (nbdy == 1) // Edge DOF
    {
      if (!jbdy) // On i axis
        return (i - 1) + (j ? order[0] - 1 + order[1] - 1 : 0) + offset;

      if (!ibdy) // On j axis
        return (j - 1) + (i ? order[0] - 1 : 2 * (order[0] - 1) + order[1] - 1) + offset;
    }

    offset += 2 * (order[0] - 1 + order[1] - 1);
    // nbdy == 0: Face DOF
    return offset + (i - 1) + (order[0] - 1) * ((j - 1));
  }

  Key calcQuadKey (int i, int j, const int order[2]) const
  {
    const bool ibdy = (i == 0 || i == order[0]);
    const bool jbdy = (j == 0 || j == order[1]);
    // How many boundaries do we lie on at once?
    int nbdy = (jbdy ? 1 : 0) + (ibdy ? 1 : 0);

    // vertex DOFs
    if (nbdy == 2) {
      unsigned int entityIndex = (j == 0 ? (i == 0 ? 0 : 2) : (i == 0 ? 1 : 3));
      return Key{entityIndex, dim, 0};
    }
    // edge DOFs
    else if (nbdy == 1) {
      unsigned int entityIndex = (j == 0 ? 0 : (j == order[1] ? 1 : (i == 0 ? 2 : (i == order[0] ? 3 : -1))));
      unsigned int index = (jbdy ? i : ibdy ? j : -1) - 1;
      return Key{entityIndex, dim-1, index};
    }
    // inner DOFs
    else {
      unsigned int index = (order[1] - 1) * (i - 1) + j - 1;
      return Key{0, dim-2, index};
    }
  }
};

}} // end namespace Dune::Impl
