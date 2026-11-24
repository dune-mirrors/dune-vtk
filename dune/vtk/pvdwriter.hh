// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <iosfwd>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <tuple>

#include <dune/common/typeutilities.hh>
#include <dune/vtk/types.hh>
#include <dune/vtk/filewriter.hh>

namespace Dune::Vtk
{
  /// File-Writer for ParaView .pvd files
  template <class W>
  class PvdWriter
      : public Vtk::FileWriter
  {
    using Self = PvdWriter;

  public:
    /// Type of the Vtk writer to call on each timestep
    using Writer = W;

  public:
    /// Constructor. Stores the shared_ptr to the vtk writer
    explicit PvdWriter (std::shared_ptr<Writer> vtkWriter)
      : vtkWriter_(std::move(vtkWriter))
      , format_(vtkWriter_->getFormat())
      , datatype_(vtkWriter_->getDatatype())
    {}

    /// Constructor. Stores the references to the passed vtk writer in a non-destroying shared_ptr
    explicit PvdWriter (Writer& vtkWriter)
      : PvdWriter(stackobject_to_shared_ptr(vtkWriter))
    {}

    /// Constructor, creates a VtkWriter with constructor arguments forwarded
    template <class... Args,
      disableCopyMove<Self,Args...> = 0>
    explicit PvdWriter (Args&&... args)
      : PvdWriter(std::make_shared<Writer>(std::forward<Args>(args)...))
    {}

    /// \brief Write the attached data to the file
    /**
     * Create timestep files for the data associated to the current timestep `time`.
     *
     * \param time  The time value of the written data
     * \param fn    Filename of the PVD file to write to. The base part is used to
     *              create filenames for the timestep files that are stored in \ref timesteps_.
     *              May contain directory and any filename extension.
     * \param dir   Specifies where to write the timestep files.
     * \param writeCollection  Create a collection .pvd file directly
     **/
    void writeTimestep (double time, std::string const& fn, std::optional<std::string> dir = {},
                        bool writeCollection = true) const;

    /// \brief Writes collection of timesteps to .pvd file.
    // NOTE: requires an aforegoing call to \ref writeTimestep
    /**
     * \param fn  The filename of the PVD file. May contain directory and any filename extension.
     * \param dir (Ignored) Timestep files are already written and their filenames are
     *            stored in \ref timesteps_.
     **/
    std::string write (std::string const& fn, std::optional<std::string> dir = {}) const override;

    /// Attach point data to the writer, \see Vtk::GridFunction for possible arguments
    template <class Function, class... Args>
    PvdWriter& addPointData (Function const& fct, Args&&... args)
    {
      vtkWriter_->addPointData(fct, std::forward<Args>(args)...);
      return *this;
    }

    /// Attach cell data to the writer, \see Vtk::GridFunction for possible arguments
    template <class Function, class... Args>
    PvdWriter& addCellData (Function const& fct, Args&&... args)
    {
      vtkWriter_->addCellData(fct, std::forward<Args>(args)...);
      return *this;
    }

  protected:
    /// Write a series of vtk files in a .pvd ParaView Data file
    void writeFile (std::ofstream& out) const;

  private:
    std::shared_ptr<Writer> vtkWriter_;
    Vtk::FormatTypes format_ = Vtk::FormatTypes::UNKNOWN;
    Vtk::DataTypes datatype_ = Vtk::DataTypes::UNKNOWN;

    mutable std::vector<std::pair<double, std::string>> timesteps_;
  };

} // end namespace Dune::Vtk

namespace Dune
{
  template <class VtkWriter>
  class [[deprecated("Use Vtk::PvdWriter instead.")]] PvdWriter
    : public Vtk::PvdWriter<VtkWriter>
  {
    using Base =  Vtk::PvdWriter<VtkWriter>;
  public:
    using Base::Base;
  };

} // end namespace Dune

#include "pvdwriter.impl.hh"
