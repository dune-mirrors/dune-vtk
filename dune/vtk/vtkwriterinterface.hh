#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtkwriterinterface.hh and VtkWriterInterface are deprecated. Use vtkwriterbase.hh and Vtk::VtkWriterBase instead."
#endif

#include <dune/vtk/vtkwriterbase.hh>

namespace Dune
{
  template <class GV, class DC>
  using VtkWriterInterface [[deprecated("Use Vtk::VtkWriterInterface instead.")]]
    = Vtk::VtkWriterBase<GV,DC>;

} // end namespace Dune
