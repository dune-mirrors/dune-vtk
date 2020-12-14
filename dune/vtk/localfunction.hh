#pragma once

#include <memory>
#include <type_traits>

#include <dune/common/std/type_traits.hh>

#include "localfunctioninterface.hh"
#include "legacyvtkfunction.hh"
#include "defaultvtkfunction.hh"

namespace Dune
{
  namespace Vtk
  {
    /// \brief A Vtk::LocalFunction is a function-like object that can be bound to a grid element
    /// an that provides an evaluate method with a component argument.
    /**
    * Stores internally a Vtk::LocalFunctionInterface object for the concrete evaluation.
    **/
    template <class GridView>
    class LocalFunction
    {
      using Self = LocalFunction;
      using Entity = typename GridView::template Codim<0>::Entity;
      using LocalCoordinate = typename Entity::Geometry::LocalCoordinate;

      template <class LF, class E>
      using HasBind = decltype(std::declval<LF>().bind(std::declval<E>()));

    private:
      struct RangeProxy
      {
        using field_type = double;

        RangeProxy (LocalFunctionInterface<GridView> const& localFct,
                    std::size_t size, LocalCoordinate const& local)
          : localFct_(localFct)
          , size_(size)
          , local_(local)
        {}

        std::size_t size () const
        {
          return size_;
        }

        double operator[] (std::size_t i) const
        {
          return i < size_ ? localFct_.evaluate(i, local_) : 0.0;
        }

      private:
        LocalFunctionInterface<GridView> const& localFct_;
        std::size_t size_;
        LocalCoordinate local_;
      };

    public:
      /// Construct the Vtk::LocalFunction from any function object that has a bind(element) method.
      template <class LF,
        disableCopyMove<Self, LF> = 0,
        class = void_t<HasBind<LF,Entity>> >
      explicit LocalFunction (LF&& lf, int ncomps = 1)
        : localFct_(std::make_shared<LocalFunctionWrapper<GridView,LF>>(std::forward<LF>(lf)))
        , ncomps_(ncomps)
      {}

      /// Construct a Vtk::LocalFunction from a legacy VTKFunction
      explicit LocalFunction (std::shared_ptr<VTKFunction<GridView> const> const& lf, int ncomps = 1)
        : localFct_(std::make_shared<VTKLocalFunctionWrapper<GridView>>(lf))
        , ncomps_(ncomps)
      {}

      /// Allow the default construction of a Vtk::LocalFunction
      LocalFunction () = default;

      /// Bind the function to the grid entity
      void bind (Entity const& entity)
      {
        assert(bool(localFct_));
        localFct_->bind(entity);
      }

      /// Unbind from the currently bound entity
      void unbind ()
      {
        assert(bool(localFct_));
        localFct_->unbind();
      }

      /// Return a proxy object to access the components of the range vector
      RangeProxy operator() (LocalCoordinate const& xi) const
      {
        assert(bool(localFct_));
        return {*localFct_, ncomps_, xi};
      }

      /// Evaluate the `comp` component of the Range value at local coordinate `xi`
      double evaluate (int comp, LocalCoordinate const& xi) const
      {
        assert(bool(localFct_));
        return comp < ncomps_ ? localFct_->evaluate(comp, xi) : 0.0;
      }

      void setNumComponents (int ncomps)
      {
        ncomps_ = ncomps;
      }

    private:
      std::shared_ptr<LocalFunctionInterface<GridView>> localFct_ = nullptr;
      int ncomps_ = 1;
    };

  } // end namespace Vtk
} // end namespace Dune
