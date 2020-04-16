#pragma once

#include <map>

#include <dune/geometry/type.hh>
#include <dune/localfunctions/lagrange.hh>
#include <dune/vtk/utility/lagrangepoints.hh>

namespace Dune 
{
  // LocalFiniteElement for the lagrange pointset compatible with VTK
  template <class Domain, class Range, int dim, int ORDER=-1>
  class LagrangeLFECache
  {
  public:
    using FiniteElementType = LagrangeLocalFiniteElement<VtkLagrangePointSet, dim, Domain, Range>;

    LagrangeLFECache (unsigned int order = ORDER)
      : order_(order)
    {}

    FiniteElementType const& get (GeometryType type)
    {
      auto it = data_.find(type);
      if (it == data_.end())
        it = data_.emplace(type,FiniteElementType(type,order_)).first;
      return it->second;
    }

  private:
    unsigned int order_;
    std::map<GeometryType, FiniteElementType> data_;
  };

} // end namespace Dune 
