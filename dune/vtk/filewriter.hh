// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <optional>
#include <string>

namespace Dune::Vtk
{
  class FileWriter
  {
  public:
    /// Virtual destructor
    virtual ~FileWriter () = default;

    /// Write to file given by `filename` and (optionally) store additional data in `dataDir`
    virtual std::string write (std::string const& filename, std::optional<std::string> dataDir = {}) const = 0;
  };

} // end namespace Dune::Vtk
