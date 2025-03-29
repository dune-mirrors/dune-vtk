#pragma once

#include <cassert>

#include <dune/vtk/types.hh>

#include "celltypedatacollector.hh"

namespace Dune::Vtk
{
  /// Implementation of \ref DataCollector for quadratic cells, with continuous data.
  template <class GridView>
  class QuadraticDataCollector
      : public CellTypeDataCollector<GridView>
  {
    using Self = QuadraticDataCollector;
    using Super = CellTypeDataCollector<GridView>;

  public:
    QuadraticDataCollector (GridView const& gridView, Vtk::CellType::Parametrization param = Vtk::CellType::QUADRATIC)
      : Super(gridView, param)
    {
      assert(param == Vtk::CellType::QUADRATIC || param == Vtk::CellType::MULTI_QUADRATIC);
    }
  };

} // end namespace Dune::Vtk
