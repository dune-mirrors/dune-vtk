#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtkrectilineargridwriter.hh and VtkRectilinearGridWriter are deprecated. Use rectilineargridwriter.hh and Vtk::RectilinearGridWriter instead."
#endif

#include <dune/vtk/writers/rectilineargridwriter.hh>

namespace Dune
{
  template <class GridView, class DataCollector = Vtk::StructuredDataCollector<GridView>>
  using VtkRectilinearGridWriter [[deprecated("Use Vtk::RectilinearGridWriter instead.")]]
    = Vtk::RectilinearGridWriter<GridView,DataCollector>;

} // end namespace Dune
