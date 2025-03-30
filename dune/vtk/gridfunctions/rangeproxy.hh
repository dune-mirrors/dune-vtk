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

  /// Number of components the function represented
  size_type size () const
  {
    return f_->components().size();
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
