// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <type_traits>
#include <dune/geometry/type.hh>

namespace Dune::Vtk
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

  template <class GridFunction, class GF = std::decay_t<GridFunction>>
  using IsGridFunction = decltype((
    localFunction(std::declval<GF const&>()),
  true));

  template <class LocalFunction, class LocalContext,
            class LF = std::decay_t<LocalFunction>,
            class LC = std::decay_t<LocalContext>>
  using IsLocalFunction = decltype((
    std::declval<LF&>().bind(std::declval<LC const&>()),
    std::declval<LF&>().unbind(),
    std::declval<LF>()(std::declval<typename LocalContext::Geometry::LocalCoordinate>()),
  true));

} // end namespace Dune::Vtk
