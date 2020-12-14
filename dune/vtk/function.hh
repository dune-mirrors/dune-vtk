#pragma once

#include <type_traits>

#include <dune/common/typetraits.hh>

#include "localfunction.hh"
#include "types.hh"

namespace Dune
{
  // forward declarations
  template <class T, int N>
  class FieldVector;

  template <class T, int N, int M>
  class FieldMatrix;

  namespace Vtk
  {
    /// Wrapper class for functions allowing local evaluations.
    template <class GridView>
    class Function
    {
      template <class F>
      using LocalFunction = decltype(localFunction(std::declval<F>()));

      template <class LF, class E>
      using HasBind = decltype(std::declval<LF>().bind(std::declval<E>()));

      using Element = typename GridView::template Codim<0>::Entity;
      using LocalDomain = typename Element::Geometry::LocalCoordinate;

      template <class F, class D>
      using Range = std::decay_t<std::result_of_t<F(D)>>;

    private:

      template <class T, int N>
      static auto sizeOfImpl (FieldVector<T,N> const&)
        -> std::integral_constant<int, N> { return {}; }

      template <class T, int N, int M>
      static auto sizeOfImpl (FieldMatrix<T,N,M> const&)
        -> std::integral_constant<int, N*M> { return {}; }

      static auto sizeOfImpl (...)
        -> std::integral_constant<int, 1> { return {}; }

      template <class T>
      static constexpr int sizeOf () { return decltype(sizeOfImpl(std::declval<T>()))::value; }

    public:
      /// Construct from a LocalFunction directly
      /**
      * \param localFct   A local-function, providing a `bind(Element)` and an `operator()(LocalDomain)`
      * \param name    The name to use as identification in the VTK file
      * \param ncomps  Number of components of the pointwise data. Is extracted
      *                from the range type of the GridFunction if not given.
      * \param type    The \ref Vtk::DataTypes used in the output. E.g. FLOAT32,
      *                or FLOAT64. Is extracted from the range type of the
      *                GridFunction if not given.
      *
      * NOTE: Stores the localFunction by value.
      **/
      template <class LF,
        class = void_t<HasBind<LF,Element>>,
        class R = Range<LF,LocalDomain> >
      Function (LF&& localFct, std::string name, int ncomps = sizeOf<R>(),
                Vtk::DataTypes type = Vtk::dataTypeOf<R>())
        : localFct_(std::forward<LF>(localFct))
        , name_(std::move(name))
      {
        setNumComponents(ncomps);
        setDataType(type);
      }

      /// Construct from a GridFunction
      /**
      * \param fct   A Grid(View)-function, providing a `localFunction(fct)`
      * \param name  The name to use as identification in the VTK file
      *
      * Forwards all other arguments to the local-function constructor.
      *
      * NOTE: Stores the localFunction(fct) by value.
      */
      template <class F, class... Args,
        disableCopyMove<Function,F> = 0,
        class = void_t<LocalFunction<F>> >
      Function (F&& fct, std::string name, Args&&... args)
        : Function(localFunction(std::forward<F>(fct)), std::move(name), std::forward<Args>(args)...)
      {}

      /// Constructor that forwards the number of components and data type to the other constructor
      template <class F>
      Function (F&& fct, Vtk::FieldInfo info)
        : Function(std::forward<F>(fct), info.name(), info.numComponents(), info.dataType())
      {}

      /// Constructor that forwards the number of components and data type to the other constructor
      template <class F>
      Function (F&& fct, Dune::VTK::FieldInfo info)
        : Function(std::forward<F>(fct), info.name(), info.size(), dataTypeOf(info.precision()))
      {}

      /// Construct from legacy VTKFunction
      /**
      * \param fct  The Dune::VTKFunction to wrap
      **/
      explicit Function (std::shared_ptr<VTKFunction<GridView> const> const& fct)
        : localFct_(fct)
        , name_(fct->name())
      {
        setNumComponents(fct->ncomps());
        setDataType(dataTypeOf(fct->precision()));
      }

      Function () = default;

      /// Create a LocalFunction
      friend Vtk::LocalFunction<GridView> localFunction (Function const& self)
      {
        return self.localFct_;
      }

      /// Return a name associated with the function
      std::string const& name () const
      {
        return name_;
      }

      /// Set the function name
      void setName (std::string name)
      {
        name_ = std::move(name);
      }

      /// Return the number of components of the Range as it is written to the file
      int numComponents () const
      {
        return ncomps_ > 3 ? 9 : ncomps_ > 1 ? 3 : 1; // tensor, vector, scalar
      }

      /// Set the number of components of the Range
      void setNumComponents (int ncomps)
      {
        ncomps_ = ncomps;
        localFct_.setNumComponents(ncomps_);
      }

      /// Return the VTK Datatype associated with the functions range type
      Vtk::DataTypes dataType () const
      {
        return dataType_;
      }

      /// Set the data-type for the components
      void setDataType (Vtk::DataTypes type)
      {
        dataType_ = type;
      }

    private:
      Vtk::LocalFunction<GridView> localFct_;
      std::string name_;
      int ncomps_ = 1;
      Vtk::DataTypes dataType_ = Vtk::DataTypes::FLOAT32;
    };

  } // end namespace Vtk
} // end namespace Dune
