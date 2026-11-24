// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
// -*- tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 2 -*-
// vi: set et ts=4 sw=2 sts=2:
#include <config.h>

#include <algorithm>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#include <dune/common/fvector.hh>
#include <dune/common/parallel/mpihelper.hh>
#include <dune/functions/gridfunctions/analyticgridviewfunction.hh>
#include <dune/grid/yaspgrid.hh>
#if HAVE_DUNE_UGGRID
  #include <dune/grid/uggrid.hh>
  #include <dune/grid/utility/structuredgridfactory.hh>
#endif
#include <dune/vtk/types.hh>
#include <dune/vtk/vtkwriter.hh>
#include <dune/vtk/datacollectors/celltypedatacollector.hh>
#include <dune/vtk/datacollectors/subdivisiondatacollector.hh>

#include <doc/grids/gridfactory/hybridtestgrids.hh>

#include "checkvtkfile.hh"

// accumulate exit status
void acc (int &accresult, int result)
{
  if (accresult == 0 || (accresult == 77 && result != 0))
    accresult = result;
}

struct Acc
{
  int operator() (int v1, int v2) const
  {
    acc(v1, v2);
    return v1;
  }
};

template <class DataCollector>
void testDataCollector (std::string prefix, Dune::VTKChecker& vtkChecker, DataCollector& dataCollector)
{
  Dune::Vtk::UnstructuredGridWriter vtk(dataCollector, Dune::Vtk::FormatTypes::ASCII);

  using Dune::Functions::makeAnalyticGridViewFunction;
  auto f1 = makeAnalyticGridViewFunction([](const auto& x) { return x.two_norm(); }, dataCollector.gridView());
  vtk.addCellData(f1, Dune::Vtk::FieldInfo{"scalar-valued", 1, Dune::Vtk::RangeTypes::SCALAR});

  unsigned int dim = DataCollector::GridView::dimensionworld;
  auto f2 = makeAnalyticGridViewFunction([](const auto& x) { return x; }, dataCollector.gridView());
  vtk.addPointData(f2, Dune::Vtk::FieldInfo{"vector-valued", dim, Dune::Vtk::RangeTypes::VECTOR});

  std::string name = vtk.write(prefix);
  if (dataCollector.gridView().comm().rank() == 0)
    vtkChecker.push(name);
}


template <class GridView>
void testGridView (std::string prefix, Dune::VTKChecker& vtkChecker, GridView const& gridView)
{
  {
    Dune::Vtk::CellTypeDataCollector<GridView> dataCollector(gridView, Dune::Vtk::CellType::LINEAR);
    testDataCollector(prefix + "-linear", vtkChecker, dataCollector);
  }

  {
    Dune::Vtk::CellTypeDataCollector<GridView> dataCollector(gridView, Dune::Vtk::CellType::QUADRATIC);
    testDataCollector(prefix + "-quadratic", vtkChecker, dataCollector);
  }

  {
    Dune::Vtk::CellTypeDataCollector<GridView> dataCollector(gridView, Dune::Vtk::CellType::MULTI_QUADRATIC);
    testDataCollector(prefix + "-multiquadratic", vtkChecker, dataCollector);
  }

  {
    Dune::Vtk::SubdivisionDataCollector<GridView> dataCollector1(gridView, Dune::RefinementIntervals(1), Dune::Vtk::Subdivision::REFINEMENT);
    testDataCollector(prefix + "-ref0", vtkChecker, dataCollector1);

    Dune::Vtk::SubdivisionDataCollector<GridView> dataCollector2(gridView, Dune::RefinementIntervals(1), Dune::Vtk::Subdivision::TRIANGULATION);
    testDataCollector(prefix + "-triangulate0", vtkChecker, dataCollector2);

    Dune::Vtk::SubdivisionDataCollector<GridView> dataCollector3(gridView, Dune::RefinementIntervals(2), Dune::Vtk::Subdivision::REFINEMENT);
    testDataCollector(prefix + "-ref1", vtkChecker, dataCollector3);

    Dune::Vtk::SubdivisionDataCollector<GridView> dataCollector4(gridView, Dune::RefinementIntervals(2), Dune::Vtk::Subdivision::TRIANGULATION);
    testDataCollector(prefix + "-triangulate1", vtkChecker, dataCollector4);
  }
}

template <class Grid>
void testGrid (std::string prefix, Dune::VTKChecker& vtkChecker, Grid& grid)
{
  if (grid.comm().rank() == 0)
    std::cout << "vtkCheck(" << prefix << ")" << std::endl;

  grid.globalRefine(1);
  testGridView( prefix + "_leaf",   vtkChecker, grid.leafGridView() );
  testGridView( prefix + "_level0", vtkChecker, grid.levelGridView(0) );
  testGridView( prefix + "_level1", vtkChecker, grid.levelGridView(grid.maxLevel()) );
}

int main (int argc, char** argv)
{
  using namespace Dune;
  const MPIHelper& mpiHelper = MPIHelper::instance(argc, argv);

  if (mpiHelper.rank() == 0)
    std::cout << "vtktest: MPI_Comm_size == " << mpiHelper.size() << std::endl;

  VTKChecker vtkChecker;

#if HAVE_DUNE_UGGRID
  {
    auto grid2d = Dune::make2DHybridTestGrid<UGGrid<2>>();
    testGrid("uggrid_hybrid_2d", vtkChecker, *grid2d);

    auto grid3d = Dune::make3DHybridTestGrid<UGGrid<3>>();
    testGrid("uggrid_hybrid_3d", vtkChecker, *grid3d);
  }
#endif

  int result = vtkChecker.check();
  mpiHelper.getCommunication().allreduce<Acc>(&result, 1);
  return result;
}
