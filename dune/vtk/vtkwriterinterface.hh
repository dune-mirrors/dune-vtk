// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtkwriterinterface.hh and VtkWriterInterface are deprecated. Use vtkwriterbase.hh and Vtk::VtkWriterBase instead."
#endif

#include <dune/vtk/vtkwriterbase.hh>

namespace Dune
{
  template <class GV, class DC>
  class [[deprecated("Use Vtk::VtkWriterInterface instead.")]] VtkWriterInterface
    : public Vtk::VtkWriterBase<GV,DC>
  {
    using Base = Vtk::VtkWriterBase<GV,DC>;
  public:
    using Base::Base;
  };

} // end namespace Dune
