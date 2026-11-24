// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <memory>

#include <dune/grid/io/file/vtk/function.hh>

namespace Dune::Vtk
{
  /// Type erasure for Legacy VTKFunction
  template <class GridView>
  class VTKFunctionWrapper
  {
    using Entity = typename GridView::template Codim<0>::Entity;
    using Domain = typename Entity::Geometry::LocalCoordinate;

  public:
    /// Constructor. Stores a shared pointer to the passed Dune::VTKFunction
    explicit VTKFunctionWrapper (std::shared_ptr<VTKFunction<GridView> const> fct)
      : fct_(std::move(fct))
    {}

    /// Stores a pointer to the passed entity
    void bind (Entity const& entity)
    {
      entity_ = &entity;
    }

    /// Unsets the stored entity pointer
    void unbind ()
    {
      entity_ = nullptr;
    }

    /// Evaluate the Dune::VTKFunction in LocalCoordinates on the stored Entity
    double evaluate (int comp, Domain const& x) const
    {
      return fct_->evaluate(comp, *entity_, x);
    }

    friend VTKFunctionWrapper localFunction (const VTKFunctionWrapper& self)
    {
      return self;
    }

  private:
    std::shared_ptr<VTKFunction<GridView> const> fct_;
    Entity const* entity_ = nullptr;
  };

} // end namespace Dune::Vtk
