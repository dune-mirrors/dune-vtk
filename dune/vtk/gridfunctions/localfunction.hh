// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <memory>
#include <type_traits>
#include <vector>

#include <dune/common/concept.hh>
#include <dune/common/referencehelper.hh>
#include <dune/common/typetraits.hh>
#include <dune/vtk/gridfunctions/rangeproxy.hh>

namespace Dune::Vtk {
namespace Impl {

template <class ElementType, class ComponentMapperType>
struct LocalFunctionDefinition
{
  using Element = ElementType;
  using ComponentMapper = ComponentMapperType;
  using Domain = typename Element::Geometry::LocalCoordinate;

  // Definition of the interface a LocalFunction must fulfill
  struct Interface
  {
    virtual ~Interface() = default;
    virtual Interface* clone () const = 0;
    virtual void bind(Element const&) = 0;
    virtual void unbind() = 0;
    virtual double evaluate (int, Domain const&) const = 0;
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

    void bind(Element const& e) final { impl().bind(e); }
    void unbind() final { impl().unbind(); }
    double evaluate(int i, Domain const& x) const final {
      return ComponentMapper::map(i, x, impl()); }

  private:
    Impl impl_;
  };

  // The Concept definition of a LocalFunction
  struct Concept
  {
    template <class LOp>
    auto require(LOp&& lop) -> decltype
    (
      lop.bind(std::declval<Element>()),
      lop.unbind()
    );
  };
};

} // end namespace Impl



  /// \brief A Vtk::LocalFunction is a function-like object that can be bound to a grid element
  /// an that provides an evaluate method with a component argument.
  /**
  * Stores internally a Vtk::LocalFunctionInterface object for the concrete evaluation.
  **/
  template <class Element, class ComponentMapper>
  class LocalFunction
  {
    using Definition = Impl::LocalFunctionDefinition<Element,ComponentMapper>;
    using Interface = typename Definition::Interface;
    using Domain = typename Definition::Domain;

    template <class LF>
    using Model = typename Definition::template Model<std::remove_reference_t<LF>>;

  public:
    /// \brief Constructor. Pass any type supporting the \ref LocalOperatorInterface
    template <class LF>
    LocalFunction (LF&& lf, std::vector<int> components)
      : interface_(std::make_unique<Model<LF>>(std::forward<LF>(lf)))
      , components_(std::move(components))
    {
      static_assert(models<typename Definition::Concept,ResolveRef_t<LF>>(),
        "Implementation does not model the LocalFunction concept.");
    }

    /// Default Constructor.
    LocalFunction () = default;

    /// Move Constructor.
    LocalFunction (LocalFunction&&) = default;

    /// Move assignment-operator.
    LocalFunction& operator= (LocalFunction&&) = default;

    /// Copy constructor, clones the underlying implementation
    LocalFunction (const LocalFunction& other)
      : interface_(other.interface_ ? other.interface_->clone() : nullptr)
      , components_(other.components_)
    {}

    /// Copy assignment operator, clones the underlying implementation
    LocalFunction& operator= (const LocalFunction& other)
    {
      return *this = LocalFunction(other);
    }

    /// Binds the local function to an `element`.
    void bind (Element const& element)
    {
      interface_->bind(element);
    }

    /// Unbinds function from element.
    void unbind ()
    {
      interface_->unbind();
    }

    /// Return a proxy object to access the components of the range vector
    Impl::RangeProxy<LocalFunction,Domain> operator() (Domain const& x) const
    {
      return {this, x};
    }

    /// Evaluate the `i`th component of the Range value at local coordinate `x`
    double evaluate (int i, Domain const& x) const
    {
      return i < int(components_.size()) && components_[i] >= 0
        ? interface_->evaluate(components_[i], x) : 0.0;
    }

    /// Return the number of components as written to the file
    int numComponents () const
    {
      return components_.size();
    }

    /// Return the components vector. An entry `-1` represents a zero-padded component.
    const std::vector<int>& components () const
    {
      return components_;
    }

    /// Use the passed `components` for evaluation of the range
    void setComponents (std::vector<int> components)
    {
      components_ = std::move(components);
    }

  private:
    std::unique_ptr<Interface> interface_;
    std::vector<int> components_{};
  };

} // end namespace Dune::Vtk
