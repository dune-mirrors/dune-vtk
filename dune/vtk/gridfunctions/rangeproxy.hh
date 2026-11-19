// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <cstddef>

namespace Dune::Vtk::Impl {

/// The evaluation of a function represented as a vector-like object
template <class Function, class Domain>
struct RangeProxy
{
  using size_type = std::size_t;
  using value_type = double;
  using field_type = double;

  /// Number of components the function represents, as written to the file
  size_type size () const
  {
    return f_->numComponents();
  }

  /// Vector like interface representing the evaluation of the `i`'th component
  /// of the function at point `x_`.
  value_type operator[] (size_type i) const
  {
    return f_->evaluate(i, x_);
  }

  Function const* f_;
  Domain x_;
};

} // end namespace Dune::Vtk::Impl
