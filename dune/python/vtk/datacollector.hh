// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include "dune/geometry/refinement/base.cc"
#include <dune/common/exceptions.hh>
#include <dune/common/typelist.hh>
#include <dune/python/pybind11/pytypes.h>
#include <dune/vtk/types.hh>
#include <dune/vtk/datacollectors/celltypedatacollector.hh>
#include <dune/vtk/datacollectors/codimdatacollector.hh>
#include <dune/vtk/datacollectors/discontinuousdatacollector.hh>
#include <dune/vtk/datacollectors/discontinuouslagrangedatacollector.hh>
#include <dune/vtk/datacollectors/lagrangedatacollector.hh>
#include <dune/vtk/datacollectors/spdatacollector.hh>
#include <dune/vtk/datacollectors/subdivisiondatacollector.hh>
#include <dune/vtk/datacollectors/yaspdatacollector.hh>

namespace Dune::Vtk::Impl {

// Construct a data collector with additional optional arguments given via pybind11::args

template< class DataCollector, class GridView >
DataCollector pyMakeDataCollector(MetaType<DataCollector>, const GridView& gv, pybind11::args args)
{
  return DataCollector(gv);
}

template< class GridView >
CellTypeDataCollector<GridView>
pyMakeDataCollector(MetaType<CellTypeDataCollector<GridView>>, const GridView& gv, pybind11::args args)
{
  if (args.size() == 0)
    return CellTypeDataCollector<GridView>(gv);
  else if (args.size() == 1)
    return CellTypeDataCollector<GridView>(gv, args[0].cast<Vtk::CellType::Parametrization>());
  else {
    DUNE_THROW(Dune::Exception, "Cannot constructor CellTypeDataCollector with the passed arguments");
  }
}

template< class GridView, class P >
CodimDataCollector<GridView,P>
pyMakeDataCollector(MetaType<CodimDataCollector<GridView,P>>, const GridView& gv, pybind11::args args)
{
  if (args.size() == 0)
    return CodimDataCollector<GridView,P>(gv);
  else if (args.size() == 1)
    return CodimDataCollector<GridView,P>(gv, args[0].cast<int>());
  else {
    DUNE_THROW(Dune::Exception, "Cannot constructor CodimDataCollector with the passed arguments");
  }
}

template< class GridView, int O >
LagrangeDataCollector<GridView,O>
pyMakeDataCollector(MetaType<LagrangeDataCollector<GridView,O>>, const GridView& gv, pybind11::args args)
{
  if (args.size() == 0)
    return LagrangeDataCollector<GridView,O>(gv);
  else if (args.size() == 1)
    return LagrangeDataCollector<GridView,O>(gv, args[0].cast<int>());
  else {
    DUNE_THROW(Dune::Exception, "Cannot constructor LagrangeDataCollector with the passed arguments");
  }
}

template< class GridView, int O >
DiscontinuousLagrangeDataCollector<GridView,O>
pyMakeDataCollector(MetaType<DiscontinuousLagrangeDataCollector<GridView,O>>, const GridView& gv, pybind11::args args)
{
  if (args.size() == 0)
    return DiscontinuousLagrangeDataCollector<GridView,O>(gv);
  else if (args.size() == 1)
    return DiscontinuousLagrangeDataCollector<GridView,O>(gv, args[0].cast<int>());
  else {
    DUNE_THROW(Dune::Exception, "Cannot constructor DiscontinuousLagrangeDataCollector with the passed arguments");
  }
}

template< class GridView >
SubdivisionDataCollector<GridView>
pyMakeDataCollector(MetaType<SubdivisionDataCollector<GridView>>, const GridView& gv, pybind11::args args)
{
  if (args.size() == 0)
    return SubdivisionDataCollector<GridView>(gv);
  else if (args.size() == 3) {
    int intervals = args[0].cast<int>();
    int levels = args[1].cast<int>();
    Vtk::Subdivision subdivision = args[2].cast<Vtk::Subdivision>();
    if (intervals > 0)
      return SubdivisionDataCollector<GridView>(gv, Dune::refinementIntervals(intervals), subdivision);
    else if (levels > 0)
      return SubdivisionDataCollector<GridView>(gv, Dune::refinementLevels(levels), subdivision);
    else
      return SubdivisionDataCollector<GridView>(gv);
  }
  DUNE_THROW(Dune::Exception, "Cannot constructor SubdivisionDataCollector with the passed arguments: " << args);
  return SubdivisionDataCollector<GridView>(gv);
}

} // end namespace Dune::Vtk
