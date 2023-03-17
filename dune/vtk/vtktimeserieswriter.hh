#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtktimeserieswriter.hh and VtkTimeseriesWriter are deprecated. Use timeserieswriter.hh and Vtk::TimeseriesWriter instead."
#endif

#include <dune/vtk/timeserieswriter.hh>

namespace Dune
{
  template <class VtkWriter>
  using VtkTimeseriesWriter [[deprecated("Use Vtk::TimeseriesWriter instead.")]]
    = Vtk::TimeseriesWriter<VtkWriter>;

} // end namespace Dune
