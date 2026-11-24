// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <type_traits>
#include <utility>

namespace Dune::Vtk
{
  /// Extract the first argument of the variadic list that is the same as one of
  /// the types {T,...} and return its value.
  /**
    * This utility can be used to implement function parameters with flexible order.
    *
    * Example:
    * ```
    * template <class... Args>
    * void foo(Args const&... args)
    * {
    *   int i = getArg<int>(args...);
    *   double d = getArg<double>(args..., 42.0); // with default value
    * }
    * ```
    *
    * The arguments are tested from first to last. Thus, a default parameter could be given at
    * the end of the variadic list that is chosen if no argument matches the requested type.
    **/
  template <class... T, class Arg0, class... Args>
  decltype(auto) getArg(Arg0&& arg0, Args&&... args)
  {
    using A = std::decay_t<Arg0>;
    if constexpr ((std::is_same_v<A,T> ||...))
      return std::forward<Arg0>(arg0);
    else
      return getArg<T...>(std::forward<Args>(args)...);
  }

} // end namespace Dune::Vtk
