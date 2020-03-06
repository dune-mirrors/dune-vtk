#pragma once

#include <vector>

#include <dune/geometry/referenceelements.hh>
#include <dune/grid/common/partitionset.hh>
#include <dune/localfunctions/lagrange/equidistantpoints.hh>

#include <dune/vtk/forward.hh>
#include <dune/vtk/vtktypes.hh>

#include "unstructureddatacollector.hh"

namespace Dune {

/// \brief A set of lagrange points compatible with the number of VTK
/**
 * \tparam K    Field-type for the coordinates
 * \tparam dim  Dimension of the coordinates
 **/
template <class K, unsigned int dim>
class VtkLagrangePointSet
    : public EmptyPointSet<K, dim>
{
  using Super = EmptyPointSet<K, dim>;

public:
  static const unsigned int dimension = dim;

  VtkLagrangePointSet (std::size_t order)
    : Super(order)
  {
    assert(order <= 2 && "Not yet implemented for order >= 2");
  }

  /// Fill the lagrange points for the given geometry type
  void build (GeometryType gt)
  {
    assert(gt.dim() == dimension);
    points_.resize(numLagrangePoints(gt.id(), dimension, order()));

    typename Super::LagrangePoint *p = points_.data();
    std::vector< unsigned int > count;
    for( unsigned int mydim = 0; mydim <= dimension; ++mydim )
    {
      count.resize( Geo::Impl::size( gt.id(), dimension, dimension-mydim ) );
      std::fill( count.begin(), count.end(), 0u );
      p += equidistantLagrangePoints( gt.id(), dimension, dimension-mydim, order(), count.data(), p );
    }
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
};


/// Implementation of \ref DataCollector for lagrange cells, with continuous data.
template <class GridView>
class LagrangeDataCollector
    : public UnstructuredDataCollectorInterface<GridView, LagrangeDataCollector<GridView>, Partitions::All>
{
  using Self = LagrangeDataCollector;
  using Super = UnstructuredDataCollectorInterface<GridView, Self, Partitions::All>;

public:
  using Super::dim;
  using Super::partition; // NOTE: quadratic data-collector currently implemented for the All partition only

public:
  LagrangeDataCollector (GridView const& gridView, std::size_t order = 2)
    : Super(gridView)
  {
    auto const& indexSet = gridView_.indexSet();
    for (auto gt : indexSet.types(0))
      pointSets_.emplace(gt, order);

    for (auto& pointSet : pointSets_)
      pointSet.second.build(pointSet.first);
  }

  /// Return number of lagrange nodes
  std::uint64_t numPointsImpl () const
  {
    auto const& indexSet = gridView_.indexSet();

    std::size_t num = indexSet.size(dim);
    for (auto const& pointSet : pointSets_) {
      auto gt = pointSet.first;
      num += (pointSet.second.size() - referenceElement<double,dim>(gt).size(dim)) * indexSet.size(gt);
    }

    return num;
  }

  /// Return a vector of point coordinates.
  /**
   * The vector of point coordinates is composed of vertex coordinates first and second
   * edge center coordinates.
   **/
  template <class T>
  std::vector<T> pointsImpl () const
  {
    std::vector<T> data(this->numPoints() * 3);
    auto const& indexSet = gridView_.indexSet();

    std::size_t shift = indexSet.size(dim);

    for (auto const& element : elements(gridView_, partition)) {
      auto geometry = element.geometry();
      auto refElem = referenceElement<T,dim>(element.type());

      auto const& pointSet = pointSets_.at(element.type());
      unsigned int vertexDOFs = refElem.size(dim);
      unsigned int innerDOFs = pointSet.size() - vertexDOFs;

      for (std::size_t i = 0; i < pointSet.size(); ++i) {
        assert(i < vertexDOFs && p.localkey().comdim() == dim);
        auto const& p = pointSet[i];
        auto const& localKey = p.localKey();
        std::size_t idx = 3 * (localKey.codim() == dim
            ? indexSet.subIndex(element, localKey.subEntity(), localKey.codim())
            : innerDOFs*indexSet.index(element) + (i - vertexDOFs) + shift);

        auto v = geometry.global(p.point());
        for (std::size_t j = 0; j < v.size(); ++j)
          data[idx + j] = T(v[j]);
        for (std::size_t j = v.size(); j < 3u; ++j)
          data[idx + j] = T(0);
      }
    }
    return data;
  }

  /// Return number of grid cells
  std::uint64_t numCellsImpl () const
  {
    return gridView_.size(0);
  }

  /// \brief Return cell types, offsets, and connectivity. \see Cells
  /**
   * The cell connectivity is composed of cell vertices first and second cell edges,
   * where the indices are grouped [vertex-indices..., (#vertices)+edge-indices...]
   **/
  Cells cellsImpl () const
  {
    Cells cells;
    cells.connectivity.reserve(this->numPoints());
    cells.offsets.reserve(this->numCells());
    cells.types.reserve(this->numCells());

    auto const& indexSet = gridView_.indexSet();
    std::size_t shift = indexSet.size(dim);

    std::int64_t old_o = 0;
    for (auto const& element : elements(gridView_, partition)) {
      auto refElem = referenceElement<double,dim>(element.type());
      Vtk::CellType cellType(element.type(), Vtk::LAGRANGE);

      auto const& pointSet = pointSets_.at(element.type());
      unsigned int vertexDOFs = refElem.size(dim);
      unsigned int innerDOFs = pointSet.size() - vertexDOFs;

      for (std::size_t i = 0; i < pointSet.size(); ++i) {
        auto const& p = pointSet[i];
        auto const& localKey = p.localKey();
        std::size_t idx = (localKey.codim() == dim
            ? indexSet.subIndex(element, localKey.subEntity(), localKey.codim())
            : innerDOFs*indexSet.index(element) + (i - vertexDOFs) + shift);
        cells.connectivity.push_back(idx);
      }

      cells.offsets.push_back(old_o += pointSet.size());
      cells.types.push_back(cellType.type());
    }
    return cells;
  }

  /// Evaluate the `fct` at element vertices and edge centers in the same order as the point coords.
  template <class T, class GlobalFunction>
  std::vector<T> pointDataImpl (GlobalFunction const& fct) const
  {
    std::vector<T> data(this->numPoints() * fct.ncomps());
    auto const& indexSet = gridView_.indexSet();

    std::size_t shift = indexSet.size(dim);

    auto localFct = localFunction(fct);
    for (auto const& element : elements(gridView_, partition)) {
      localFct.bind(element);
      auto refElem = referenceElement<T,dim>(element.type());

      auto const& pointSet = pointSets_.at(element.type());
      unsigned int vertexDOFs = refElem.size(dim);
      unsigned int innerDOFs = pointSet.size() - vertexDOFs;

      for (std::size_t i = 0; i < pointSet.size(); ++i) {
        auto const& p = pointSet[i];
        auto const& localKey = p.localKey();
        std::size_t idx = fct.ncomps() * (localKey.codim() == dim
            ? indexSet.subIndex(element, localKey.subEntity(), localKey.codim())
            : innerDOFs*indexSet.index(element) + (i - vertexDOFs) + shift);

        for (int comp = 0; comp < fct.ncomps(); ++comp)
          data[idx + comp] = T(localFct.evaluate(comp, p.point()));
      }
      localFct.unbind();
    }
    return data;
  }

protected:
  using Super::gridView_;

  using PointSet = VtkLagrangePointSet<typename GridView::ctype, GridView::dimension>;
  std::map<GeometryType, PointSet> pointSets_;
};

} // end namespace Dune
