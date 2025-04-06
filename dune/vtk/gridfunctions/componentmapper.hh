#pragma once

#include <cassert>
#include <type_traits>

#include <dune/common/exceptions.hh>
#include <dune/common/fmatrix.hh>
#include <dune/common/fvector.hh>
#include <dune/common/typetraits.hh>
#include <dune/vtk/types.hh>

namespace Dune::Vtk {

class DefaultComponentMapper
{
private:
  // Evaluate a component of a vector valued data
  template <class T, int N, int M>
  static double getImpl (RangeTypes rangeType, int comp, FieldMatrix<T,N,M> const& mat)
  {
    if (rangeType == RangeTypes::TENSOR) {
      const int r3 = comp / 3;
      const int c3 = comp % 3;
      return r3 < N && c3 < M ? double(mat[r3][c3]) : 0.0;
    } else {
      const int r = comp / M;
      const int c = comp % M;
      return r < N && c < M ? double(mat[r][c]) : 0.0;
    }
  }

  // Evaluate a component of a vector valued data
  template <class T, int N>
  static double getImpl (RangeTypes rangeType, int comp, FieldVector<T,N> const& vec)
  {
    return comp < N ? double(vec[comp]) : 0.0;
  }

  // Evaluate a component of a vector valued data
  template <class Vector,
    std::enable_if_t<IsIndexable<Vector,int>::value, int> = 0>
  static double getImpl (RangeTypes rangeType, int comp, Vector const& vec)
  {
    return comp < vec.size() ? double(vec[comp]) : 0.0;
  }

  // Return the scalar values
  template <class T,
    std::enable_if_t<not IsIndexable<T,int>::value, int> = 0>
  static double getImpl ([[maybe_unused]] RangeTypes rangeType, [[maybe_unused]] int comp, T const& value)
  {
    assert(rangeType == RangeTypes::SCALAR);
    assert(comp == 0);
    return value;
  }

  // If `f` has an `evalute(comp,x)` method
  template <class D, class F>
  static auto mapImpl (RangeTypes /*rangeType*/, int comp, D const& x, F const& f, Dune::PriorityTag<2>)
    -> decltype(f.evaluate(comp,x))
  {
    return f.evaluate(comp,x);
  }

  // If `f` is callable with `x`
  template <class D, class F>
  static auto mapImpl (RangeTypes rangeType, int comp, D const& x, F const& f, Dune::PriorityTag<1>)
    -> decltype(getImpl(rangeType, comp, f(x)))
  {
    return getImpl(rangeType, comp, f(x));
  }

  template <class D, class F>
  static double mapImpl (RangeTypes rangeType, int comp, D const& x, F const& f, Dune::PriorityTag<0>)
  {
    DUNE_THROW(Dune::NotImplemented, "Evaluation of the grid function is not implemented");
    return 0.0;
  }


public:

  /**
   * \brief Return the `comp`th component of the range `f(x)`.
   *
   * Multiple mappings of the component index to the returned value are implemented.
   * - dispatch between `f.evaluate(comp,x)` and `get(comp, f(x))`
   * - the `get(rangeType, comp, range)` method is specialized for scalars, vectors, and matrices.
   **/
  template <class D, class F>
  static double map (RangeTypes rangeType, int comp, D const& x, F const& f)
  {
    return mapImpl(rangeType,comp,x,f,Dune::PriorityTag<3>{});
  }
};

} // end namespace Dune::Vtk
