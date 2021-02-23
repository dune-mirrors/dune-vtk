#pragma once

#include <numeric>
#include <type_traits>

#include <dune/common/typetraits.hh>
#include <dune/common/version.hh>

#include <dune/vtk/fieldinfo.hh>
#include <dune/vtk/localfunction.hh>
#include <dune/vtk/types.hh>
#include <dune/vtk/utility/arguments.hh>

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
      using Element = typename GridView::template Codim<0>::Entity;
      using LocalDomain = typename Element::Geometry::LocalCoordinate;

      template <class GF>
      using IsGridFunction = decltype(localFunction(std::declval<GF>()));

      template <class LocalFunction, class LF = std::decay_t<LocalFunction>>
      using IsLocalFunction = decltype((
        std::declval<LF&>().bind(std::declval<Element>()),
        std::declval<LF&>().unbind(),
        std::declval<LF>()(std::declval<LocalDomain>()),
      0));

      template <class F, class D>
      using Range = std::decay_t<std::result_of_t<F(D)>>;

    private:

      template <class T, int N>
      static auto sizeOfImpl (FieldVector<T,N>) -> std::integral_constant<int, N> { return {}; }

      template <class T, int N, int M>
      static auto sizeOfImpl (FieldMatrix<T,N,M>) -> std::integral_constant<int, N*M> { return {}; }

      static auto sizeOfImpl (...) -> std::integral_constant<int, 1> { return {}; }

      template <class T>
      static constexpr int sizeOf () { return decltype(sizeOfImpl(std::declval<T>()))::value; }

      static std::vector<int> allComponents(int n)
      {
        assert(n > 0);
        std::vector<int> components(n);
        std::iota(components.begin(), components.end(), 0);
        return components;
      }

      struct _internal {};


    public:

      /// (1) Constructor. Extract the name, size and other properties from the VtkInfo argument
      template <class F>
      Function (F&& fct, Vtk::FieldInfo info)
        : Function(std::forward<F>(fct), info.name, info.size, info.shape, info.precision)
      {}

      /// (2) Construct from a GridFunction
      /**
      * \param fct   A Grid(View)-function, providing a `localFunction(fct)`
      * \param args... Additional arguments, like name, size, shape and precision
      */
      template <class F, class... Args,
        disableCopyMove<Function, F> = 0,
        class = IsGridFunction<F>>
      explicit Function (F&& fct, Args&&... args)
        : Function(_internal{}, localFunction(std::forward<F>(fct)), std::forward<Args>(args)...)
      {}

      /// (3) Automatically extract name and num components from GridFunction if available
      template <class F, class... Args,
        disableCopyMove<Function, F> = 0,
        class = decltype(localFunction(std::declval<F>())),
        class = decltype(std::declval<F>().name()),
        class = decltype(std::declval<F>().numComponents()),
        class = decltype(std::declval<F>().dataType()) >
      explicit Function (F&& fct, ...)
        : Function(localFunction(std::forward<F>(fct)), fct.name(), fct.numComponents(),
                   Vtk::RangeTypes::UNSPECIFIED, fct.dataType())
      {}

      /// (4) Construct from legacy VTKFunction
      /**
      * \param fct  The Dune::VTKFunction to wrap
      **/
      explicit Function (std::shared_ptr<VTKFunction<GridView> const> const& fct, ...)
        : localFct_(fct)
        , name_(fct->name())
      {
        setComponents(fct->ncomps());
        setDataType(dataTypeOf(fct->precision()));
        setRangeType(rangeTypeOf(fct->ncomps()));
      }

      /// (5) Construct from a Vtk::Function. Either extract the parameters from the Function, or
      /// replace it with one of the additional arguments.
      template <class... Args>
      explicit Function (Function<GridView> const& fct, Args&&... args)
        : Function(_internal{}, fct.localFct_,
                   getArg<std::string, char const*>(args..., fct.name_),
                   getArg<int,unsigned int,long,unsigned long,std::vector<int>>(args..., fct.components_),
                   getArg<Vtk::RangeTypes>(args..., fct.rangeType_),
                   getArg<Vtk::DataTypes>(args..., fct.dataType_))
      {}

      /// (6) Construct from grid-function and legacy VTK::FieldInfo
      template <class F>
      Function (F&& fct, Dune::VTK::FieldInfo info)
        : Function(std::forward<F>(fct), info.name(), info.size(), rangeTypeOf(info.type()), dataTypeOf(info.precision()))
      {}

      /// (7) Default constructor. After construction, the function is an an invalid state.
      Function () = default;


    private:

      /// Construct from a LocalFunction directly
      /**
      * \param localFct    A local-function, providing a `bind(Element)` and an `operator()(LocalDomain)`
      * \param name        The name to use as identification in the VTK file
      * \param components  A vector of component indices to extract from the range type
      * \param rangeType   The \ref Vtk::RangeTypes category for the range. [Vtk::RangeTypes::UNSPECIFIED]
      * \param dataType    The \ref Vtk::DataTypes used in the output. [Vtk::DataTypes::FLOAT64]
      *
      * The arguments `rangeType` and `dataType` can be passed in any order.
      *
      * NOTE: Stores the localFunction by value.
      **/
      template <class LF>
      Function (_internal, LF&& localFct, std::string name, std::vector<int> components,
                Vtk::RangeTypes shape = Vtk::RangeTypes::UNSPECIFIED,
                Vtk::DataTypes precision = Vtk::DataTypes::FLOAT64)
        : localFct_(std::forward<LF>(localFct))
        , name_(std::move(name))
      {
        setComponents(std::move(components));
        setRangeType(shape, components_.size());
        setDataType(precision);
      }

      // If no size is given, extract the number of components from the range
      template <class LF, class... Args,
        class R = Range<LF,LocalDomain> >
      Function (_internal, LF&& localFct, std::string name, int size = sizeOf<R>(),
                Vtk::RangeTypes shape = Vtk::RangeTypes::UNSPECIFIED,
                Vtk::DataTypes precision = Vtk::DataTypes::FLOAT64)
        : Function(_internal{}, std::forward<LF>(localFct), std::move(name), allComponents(size), shape, precision)
      {}


    public:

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
        return rangeType_ == Vtk::RangeTypes::SCALAR ? 1 :
               rangeType_ == Vtk::RangeTypes::VECTOR ? 3 :
               rangeType_ == Vtk::RangeTypes::TENSOR ? 9 : int(components_.size());
      }

      /// Set the components of the Range to visualize
      void setComponents (std::vector<int> components)
      {
        components_ = components;
        localFct_.setComponents(components_);
      }

      /// Set the number of components of the Range and generate component range [0...ncomps)
      void setComponents (int ncomps)
      {
        setComponents(allComponents(ncomps));
      }

      /// Return the VTK Datatype associated with the functions range type
      Vtk::DataTypes dataType () const
      {
        return dataType_;
      }

      /// Set the precision for the components
      void setDataType (Vtk::DataTypes precision)
      {
        dataType_ = precision;
      }

      /// The shape of the range, SCALAR, VECTOR, TENSOR, or UNSPECIFIED
      Vtk::RangeTypes rangeType () const
      {
        return rangeType_;
      }

      /// Set the shape of the range, SCALAR, VECTOR, TENSOR, or UNSPECIFIED
      void setRangeType (Vtk::RangeTypes shape, int size = 1)
      {
        rangeType_ = shape;
        if (shape == Vtk::RangeTypes::AUTO)
          rangeType_ = rangeTypeOf(size);
      }

      /// Set all the parameters from a FieldInfo object
      void setFieldInfo (Vtk::FieldInfo info)
      {
        setName(info.name);
        setComponents(info.size);
        setRangeType(info.shape);
        setDataType(info.precision);
      }

    private:
      Vtk::LocalFunction<GridView> localFct_;
      std::string name_;
      std::vector<int> components_;
      Vtk::DataTypes dataType_ = Vtk::DataTypes::FLOAT64;
      Vtk::RangeTypes rangeType_ = Vtk::RangeTypes::UNSPECIFIED;
    };

  } // end namespace Vtk
} // end namespace Dune
