#pragma once

#include <type_traits>
#include <dune/geometry/type.hh>

namespace Dune
{
  namespace Vtk
  {
    template <class...> struct CheckTypes {};

    template <class DataCollector, class DC = std::decay_t<DataCollector>>
    using IsDataCollector = decltype((
      std::declval<DC&>().update(),
      std::declval<DC>().numPoints(),
      std::declval<DC>().numCells(),
      CheckTypes<typename DC::GridView>{},
    true));

    template <class GridView, class GV = std::decay_t<GridView>>
    using IsGridView = decltype((
      std::declval<GV>().grid(),
      std::declval<GV>().indexSet(),
      std::declval<GV>().size(0),
      std::declval<GV>().size(std::declval<Dune::GeometryType>()),
      CheckTypes<typename GV::Grid, typename GV::IndexSet>{},
    true));

  } // end namespace Vtk
} // end namespace Dune
