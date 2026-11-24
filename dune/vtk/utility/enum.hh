// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <type_traits>

namespace Dune::Vtk
{
  template <class E, class Integer,
    std::enable_if_t<std::is_enum<E>::value, int> = 0>
  constexpr bool is_a(E a, Integer b)
  {
    return (int(a) & int(b)) != 0;
  }

} // end namespace Dune::Vtk
