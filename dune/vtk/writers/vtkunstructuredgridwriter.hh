#pragma once

#ifndef DUNE_VTK_DISABLE_DEPRECATION_WARNING
#warning "File vtkunstructuredgridwriter.hh and VtkUnstructuredGridWriter are deprecated. Use unstructuredgridwriter.hh and Vtk::UnstructuredGridWriter instead."
#endif

#include <dune/vtk/writers/unstructuredgridwriter.hh>

namespace Dune
{
  template <class GridView, class DataCollector = Vtk::ContinuousDataCollector<GridView>>
  using VtkUnstructuredGridWriter [[deprecated("Use Vtk::UnstructuredGridWriter instead.")]]
    = Vtk::UnstructuredGridWriter<GridView,DataCollector>;

} // end namespace Dune
