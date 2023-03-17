#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtkstructuredgridwriter.hh and VtkStructuredGridWriter are deprecated. Use structuredgridwriter.hh and Vtk::StructuredGridWriter instead."
#endif

#include <dune/vtk/writers/structuredgridwriter.hh>

namespace Dune
{
  template <class GridView, class DataCollector = Vtk::StructuredDataCollector<GridView>>
  using VtkStructuredGridWriter [[deprecated("Use Vtk::StructuredGridWriter instead.")]]
    = Vtk::StructuredGridWriter<GridView,DataCollector>;

} // end namespace Dune
