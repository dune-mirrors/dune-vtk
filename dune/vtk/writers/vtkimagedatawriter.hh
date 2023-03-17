#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtkimagedatawriter.hh and VtkImageDataWriter are deprecated. Use imagedatawriter.hh and Vtk::ImageDataWriter instead."
#endif

#include <dune/vtk/writers/imagedatawriter.hh>

namespace Dune
{
  template <class GridView, class DataCollector = Vtk::StructuredDataCollector<GridView>>
  using VtkImageDataWriter [[deprecated("Use Vtk::ImageDataWriter instead.")]]
    = Vtk::ImageDataWriter<GridView,DataCollector>;

} // end namespace Dune
