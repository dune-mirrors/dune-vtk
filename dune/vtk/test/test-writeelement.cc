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
#include <dune/common/test/testsuite.hh>
#include <dune/functions/gridfunctions/analyticgridviewfunction.hh>
#include <dune/grid/onedgrid.hh>
#include <dune/grid/uggrid.hh>
#include <dune/vtk/vtkwriter.hh>
#include <dune/vtk/datacollectors/discontinuouslagrangedatacollector.hh>
#include <dune/vtk/datacollectors/lagrangedatacollector.hh>
#include <dune/vtk/datacollectors/quadraticdatacollector.hh>

template <class DataCollector>
Dune::TestSuite testGridView (std::string prefix, DataCollector& dataCollector, int order = 4)
{
  std::cout << "Element: " << prefix << std::endl;
  Dune::TestSuite subTestSuite("GridView: " + prefix);
  Dune::Vtk::UnstructuredGridWriter vtk(dataCollector);
  auto& gridView = dataCollector.gridView();

  auto f1 = Dune::Functions::makeAnalyticGridViewFunction([](const auto& x) { return x.two_norm(); }, gridView);
  vtk.addCellData(f1, "scalar-valued");

  auto f2 = Dune::Functions::makeAnalyticGridViewFunction([](const auto& x) { return x; }, gridView);
  vtk.addPointData(f2, "vector-valued");

  // ASCII files
  {
    vtk.setFormat(Dune::Vtk::FormatTypes::ASCII);
    std::string name = vtk.write(prefix + "_ascii");
  }

  return subTestSuite;
}

template <int dim>
struct GridType {
  using type = Dune::UGGrid<dim>;
};

template <>
struct GridType<1> {
  using type = Dune::OneDGrid;
};


template <int dim>
Dune::TestSuite testElement (std::string prefix, Dune::GeometryType const& gt,
    Dune::Vtk::CellType::Parametrization param)
{
  Dune::TestSuite subTestSuite("Element: " + prefix);

  using Grid = typename GridType<dim>::type;
  using Factory = Dune::GridFactory<Grid>;
  Factory factory;

  auto refElem = Dune::referenceElement<double,dim>(gt);

  std::vector<unsigned int> connectivity;
  for (int i = 0; i < refElem.size(dim); ++i) {
    factory.insertVertex(refElem.position(i,dim));
    connectivity.push_back(i);
  }
  factory.insertElement(gt, connectivity);

  auto gridPtr = factory.createGrid();
  if (param == Dune::Vtk::CellType::QUADRATIC || param == Dune::Vtk::CellType::MULTI_QUADRATIC) {
    Dune::Vtk::QuadraticDataCollector dataCollector(gridPtr->leafGridView(), param);
    subTestSuite.subTest(testGridView(prefix, dataCollector));
  } else if (param == Dune::Vtk::CellType::LAGRANGE) {
    Dune::Vtk::LagrangeDataCollector dataCollector1(gridPtr->leafGridView(), 4);
    subTestSuite.subTest(testGridView(prefix, dataCollector1));
    Dune::Vtk::DiscontinuousLagrangeDataCollector dataCollector2(gridPtr->leafGridView(), 4);
    subTestSuite.subTest(testGridView("dg-" + prefix, dataCollector2));
  }

  return subTestSuite;
}

int main (int argc, char** argv)
{
  Dune::MPIHelper::instance(argc, argv);

  Dune::TestSuite test;

  // test quadratic elements
  test.subTest(testElement<1>("line", Dune::GeometryTypes::line, Dune::Vtk::CellType::QUADRATIC));
  test.subTest(testElement<2>("tri", Dune::GeometryTypes::simplex(2), Dune::Vtk::CellType::QUADRATIC));
  test.subTest(testElement<2>("quad", Dune::GeometryTypes::cube(2), Dune::Vtk::CellType::QUADRATIC));
  test.subTest(testElement<3>("tet", Dune::GeometryTypes::simplex(3), Dune::Vtk::CellType::QUADRATIC));
  test.subTest(testElement<3>("hex", Dune::GeometryTypes::cube(3), Dune::Vtk::CellType::QUADRATIC));
  test.subTest(testElement<3>("prism", Dune::GeometryTypes::prism, Dune::Vtk::CellType::QUADRATIC));
  test.subTest(testElement<3>("pyramid", Dune::GeometryTypes::pyramid, Dune::Vtk::CellType::QUADRATIC));

  // test bi/tri-quadratic elements
  test.subTest(testElement<2>("bi-quad", Dune::GeometryTypes::cube(2), Dune::Vtk::CellType::MULTI_QUADRATIC));
  test.subTest(testElement<3>("tri-hex", Dune::GeometryTypes::cube(3), Dune::Vtk::CellType::MULTI_QUADRATIC));
  test.subTest(testElement<3>("tri-pyramid", Dune::GeometryTypes::pyramid, Dune::Vtk::CellType::MULTI_QUADRATIC));

  // test Lagrange elements
  test.subTest(testElement<1>("lagrange-line", Dune::GeometryTypes::line, Dune::Vtk::CellType::LAGRANGE));
  test.subTest(testElement<2>("lagrange-tri", Dune::GeometryTypes::simplex(2), Dune::Vtk::CellType::LAGRANGE));
  test.subTest(testElement<2>("lagrange-quad", Dune::GeometryTypes::cube(2), Dune::Vtk::CellType::LAGRANGE));
  test.subTest(testElement<3>("lagrange-tet", Dune::GeometryTypes::simplex(3), Dune::Vtk::CellType::LAGRANGE));
  test.subTest(testElement<3>("lagrange-hex", Dune::GeometryTypes::cube(3), Dune::Vtk::CellType::LAGRANGE));
  test.subTest(testElement<3>("lagrange-prism", Dune::GeometryTypes::prism, Dune::Vtk::CellType::LAGRANGE));
  // test.subTest(testElement<3>("lagrange-pyramid", Dune::GeometryTypes::pyramid, Dune::Vtk::CellType::LAGRANGE));

  return test.exit();
}
