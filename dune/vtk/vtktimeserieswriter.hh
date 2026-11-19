// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtktimeserieswriter.hh and VtkTimeseriesWriter are deprecated. Use timeserieswriter.hh and Vtk::TimeseriesWriter instead."
#endif

#include <dune/vtk/timeserieswriter.hh>

namespace Dune
{
  template <class VtkWriter>
  class [[deprecated("Use Vtk::TimeseriesWriter instead.")]] VtkTimeseriesWriter
    : public Vtk::TimeseriesWriter<VtkWriter>
  {
    using Base = Vtk::TimeseriesWriter<VtkWriter>;
  public:
    using Base::Base;
  };

} // end namespace Dune
