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
#include <dune/vtk/datacollectors/quadraticdatacollector.hh>

template <class DataCollector>
Dune::TestSuite testGridView (std::string prefix, DataCollector& dataCollector, int order = 4)
{
  Dune::TestSuite subTestSuite("GridView: " + prefix);

  enum { dim = DataCollector::GridView :: dimension };

  Dune::Vtk::UnstructuredGridWriter vtk(dataCollector);

  auto f1 = Dune::Functions::makeAnalyticGridViewFunction([](const auto& x) { return std::sin(x.two_norm()); },dataCollector.gridView());
  vtk.addCellData(f1, "scalar-valued lambda");

  auto f2 = Dune::Functions::makeAnalyticGridViewFunction([](const auto& x) { return x; },dataCollector.gridView());
  vtk.addPointData(f2, "vector-valued lambda");

  // ASCII files
  {
    vtk.setFormat(Dune::Vtk::FormatTypes::ASCII);
    std::string name = vtk.write(prefix + "_ascii");
  }

  // BINARY files
  {
    vtk.setFormat(Dune::Vtk::FormatTypes::BINARY);
    std::string name = vtk.write(prefix + "_binary");
  }

  // COMPRESSED files
  {
    vtk.setFormat(Dune::Vtk::FormatTypes::COMPRESSED);
    std::string name = vtk.write(prefix + "_compressed");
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
Dune::TestSuite testElement (std::string prefix, Dune::GeometryType const& gt, Dune::Vtk::CellType::Parametrization parametrization = Dune::Vtk::CellType::QUADRATIC)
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

  Dune::Vtk::QuadraticDataCollector<typename Grid::LeafGridView> dataCollector(gridPtr->leafGridView(), parametrization);
  subTestSuite.subTest(testGridView(prefix, dataCollector));

  return subTestSuite;
}

int main (int argc, char** argv)
{
  Dune::MPIHelper::instance(argc, argv);

  Dune::TestSuite test;

  test.subTest(testElement<1>("line", Dune::GeometryTypes::line));
  test.subTest(testElement<2>("tri", Dune::GeometryTypes::simplex(2)));
  test.subTest(testElement<2>("quad", Dune::GeometryTypes::cube(2)));
  test.subTest(testElement<3>("tet", Dune::GeometryTypes::simplex(3)));
  test.subTest(testElement<3>("hex", Dune::GeometryTypes::cube(3)));
  test.subTest(testElement<3>("prism", Dune::GeometryTypes::prism));
  test.subTest(testElement<3>("pyramid", Dune::GeometryTypes::pyramid));

  test.subTest(testElement<2>("bi-quad", Dune::GeometryTypes::cube(2), Dune::Vtk::CellType::MULTI_QUADRATIC));
  test.subTest(testElement<3>("tri-hex", Dune::GeometryTypes::cube(3), Dune::Vtk::CellType::MULTI_QUADRATIC));
  test.subTest(testElement<3>("tri-pyramid", Dune::GeometryTypes::pyramid, Dune::Vtk::CellType::MULTI_QUADRATIC));

  return test.exit();
}
