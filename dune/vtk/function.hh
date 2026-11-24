// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "The header <dune/vtk/function.hh> is deprecated. Use <dune/vtk/gridfunctions/gridfunction.hh> instead."
#endif

#include <dune/vtk/gridfunctions/gridfunction.hh>

namespace Dune::Vtk {

template <class GridView>
class
#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
[[deprecated("Use Dune::Vtk::GridFunction instead.")]]
#endif
Function
    : public Dune::Vtk::GridFunction<GridView>
{
  using Super = Dune::Vtk::GridFunction<GridView>;

public:
  using Super::Super;
};

} // end namespace Dune::Vtk
