#pragma once

#include <memory>
#include <numeric>
#include <string>
#include <type_traits>
#include <vector>

#include <dune/common/concept.hh>
#include <dune/common/referencehelper.hh>
#include <dune/common/typetraits.hh>
#include <dune/vtk/types.hh>
#include <dune/vtk/gridfunctions/componentmapper.hh>
#include <dune/vtk/gridfunctions/localfunction.hh>
#include <dune/vtk/gridfunctions/rangeproxy.hh>
#include <dune/vtk/gridfunctions/rangetype.hh>
#include <dune/vtk/gridfunctions/vtkfunctionwrapper.hh>

namespace Dune::Vtk {
namespace Impl {

template <class GridViewType, class ComponentMapperType>
struct GridFunctionDefinition
{
  using GridView = GridViewType;
  using ComponentMapper = ComponentMapperType;
  using Element = typename GridView::template Codim<0>::Entity;
  using Domain = typename Element::Geometry::GlobalCoordinate;
  using LocalFunction = Vtk::LocalFunction<Element,ComponentMapper>;

  // Definition of the interface a LocalFunction must fulfill
  struct Interface
  {
    virtual ~Interface() = default;
    virtual Interface* clone () const = 0;
    virtual double evaluate (int, Domain const&) const = 0;
    virtual LocalFunction asLocalFunction(std::vector<int> const&) const = 0;

  };

  // Templatized implementation of the interface
  template <class Impl>
  struct Model : public Interface
  {
    template <class I, disableCopyMove<Model,I> = 0>
    Model(I&& impl) : impl_(std::forward<I>(impl)) {}
    Model* clone() const final { return new Model(*this); }
    auto& impl() { return resolveRef(impl_); }
    const auto& impl() const { return resolveRef(impl_); }

    double evaluate(int i, Domain const& x) const final {
      return ComponentMapper::map(i, x, impl()); }
    LocalFunction asLocalFunction(std::vector<int> const& comp) const final {
      return LocalFunction{localFunction(impl()), comp};
    }

  private:
    Impl impl_;
  };

  // The Concept definition of a LocalFunction
  struct Concept
  {
    using LFConcept = typename LocalFunctionDefinition<Element,ComponentMapper>::Concept;

    template <class F>
    auto require(F&& f) -> decltype
    (
      Dune::Concept::requireConcept<LFConcept>(localFunction(f))
    );
  };
};

} // end namespace Impl



/// \brief A Vtk::GridFunction is a function-like object that can be bound to a grid element
/// an that provides an evaluate method with a component argument.
/**
* Stores internally a Vtk::LocalFunctionInterface object for the concrete evaluation.
**/
template <class GridView, class ComponentMapper = DefaultComponentMapper>
class GridFunction
{
  using Definition = Impl::GridFunctionDefinition<GridView,ComponentMapper>;
  using Interface = typename Definition::Interface;
  using Domain = typename Definition::Domain;
  using LocalFunction = typename Definition::LocalFunction;

  template <class F>
  using Model = typename Definition::template Model<std::remove_reference_t<F>>;

public:
  /// \brief Constructor. Pass any type `F` supporting the \ref FunctionInterface
  /// the name of the function and a number of components in the range (optional).
  template <class F,
    class R = RangeType<ResolveRef_t<F>,Domain>>
  GridFunction (F&& f, std::string name, int numComponents = dimRange<R>())
    : GridFunction(std::forward<F>(f), Vtk::FieldInfo{std::move(name), numComponents, RangeTypes::UNSPECIFIED, DataTypes::FLOAT64})
  {}

  /// \brief Constructor. Pass any type `F` supporting the \ref FunctionInterface
  /// that provides the field information itself, e.g., another `Vtk::GridFunction`.
  template <class F, disableCopyMove<GridFunction, F> = 0,
    decltype(std::declval<F>().name(), bool{}) = true,
    decltype(std::declval<F>().numComponents(), bool{}) = true,
    decltype(std::declval<F>().dataType(), bool{}) = true>
  GridFunction (F&& f)
    : GridFunction(std::forward<F>(f), Vtk::FieldInfo{f.name(), f.numComponents(), rangeTypeImpl(f, Dune::PriorityTag<1>{}), f.dataType()})
  {}

  /// \brief Constructor. Pass any type `F` supporting the \ref FunctionInterface
  /// and the `FieldInfo` describing this function.
  template <class F>
  GridFunction (F&& f, const Vtk::FieldInfo& info)
    : interface_(std::make_unique<Model<F>>(std::forward<F>(f)))
    , name_(info.name())
  {
    static_assert(models<typename Definition::Concept,ResolveRef_t<F>>(),
      "Implementation does not model the Function concept.");

    setComponents(info.size());
    setRangeType(info.rangeType());
    setDataType(info.dataType());
  }

  /// \brief Default Constructor, creates an invalid function that must be
  /// assigned a valid function object.
  GridFunction () = default;
  GridFunction (GridFunction &&) = default;
  GridFunction& operator= (GridFunction&&) = default;

  /// Copy constructor, clones the underlying implementation
  GridFunction (const GridFunction& other)
    : interface_(other.interface_ ? other.interface_->clone() : nullptr)
    , name_(other.name_)
    , components_(other.components_)
    , dataType_(other.dataType_)
    , rangeType_(other.rangeType_)
  {}

  /// Copy assignment operator, clones the underlying implementation
  GridFunction& operator= (const GridFunction& other)
  {
    return *this = GridFunction(other);
  }

  /// Return a proxy object to access the components of the range vector
  Impl::RangeProxy<GridFunction,Domain> operator() (Domain const& x) const
  {
    return {this, x};
  }

  /// Evaluate the `i`th component of the Range value at coordinate `x`
  double evaluate (int i, Domain const& x) const
  {
    return i < int(components_.size()) ? interface_->evaluate(components_[i], x) : 0.0;
  }

  /// Create the associated local function
  friend LocalFunction localFunction (GridFunction const& self)
  {
    return self.interface_->asLocalFunction(self.components_);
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

  /// Return the components vector
  const std::vector<int>& components () const
  {
    return components_;
  }

  /// Set the components of the Range to visualize
  void setComponents (std::vector<int> components)
  {
    components_ = components;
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

  /// Set the data-type for the components
  void setDataType (Vtk::DataTypes type)
  {
    dataType_ = type;
  }

  /// The category of the range, SCALAR, VECTOR, TENSOR, or UNSPECIFIED
  Vtk::RangeTypes rangeType () const
  {
    return rangeType_;
  }

  /// Set the category of the range, SCALAR, VECTOR, TENSOR, or UNSPECIFIED
  void setRangeType (Vtk::RangeTypes type, std::size_t ncomp = 1)
  {
    rangeType_ = type;
    if (type == Vtk::RangeTypes::AUTO)
      rangeType_ = rangeTypeOf(ncomp);
  }

  /// Set all the parameters from a FieldInfo object
  void setFieldInfo (const Vtk::FieldInfo& info)
  {
    setName(info.name());
    setComponents(info.size());
    setRangeType(info.rangeType());
    setDataType(info.dataType());
  }

private:
  std::vector<int> allComponents (int n) const
  {
    std::vector<int> components(n);
    std::iota(components.begin(), components.end(), 0);
    return components;
  }

  // Forward the range-type of `f` if available
  template <class F>
  static auto rangeTypeImpl (F const& f, Dune::PriorityTag<1>)
    -> decltype(Vtk::RangeTypes(f.rangeType()))
  {
    return f.rangeType();
  }

  template <class F>
  static Vtk::RangeTypes rangeTypeImpl (F const& /*f*/, Dune::PriorityTag<0>)
  {
    return Vtk::RangeTypes::UNSPECIFIED;
  }

private:
  std::unique_ptr<Interface> interface_;
  std::string name_{};
  std::vector<int> components_{};
  Vtk::DataTypes dataType_ = Vtk::DataTypes::FLOAT64;
  Vtk::RangeTypes rangeType_ = Vtk::RangeTypes::UNSPECIFIED;
};

} // end namespace Dune::Vtk
