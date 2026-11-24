// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

#include <config.h>

#include <cmath>
#include <iostream>
#include <optional>
#include <vector>

#include <dune/common/fmatrix.hh>
#include <dune/common/fvector.hh>
#include <dune/common/parallel/mpihelper.hh>
#include <dune/grid/yaspgrid.hh>
#include <dune/vtk/types.hh>
#include <dune/vtk/gridfunctions/gridfunction.hh>
#include <dune/vtk/gridfunctions/rangetype.hh>

// Wrapper for constant global-coordinate functions returning `value`
template <class GridView, class Range>
class ConstantFunction
{
  using Element = typename GridView::template Codim<0>::Entity;
  using Geometry = typename Element::Geometry;

public:
  ConstantFunction (Range const& value)
    : value_(value)
  {}

  struct LocalFunction
  {
    void bind(Element const&) {}
    void unbind() {}
    Range operator() (typename Geometry::LocalCoordinate const&) const { return value_; }
    Range value_;
  };

  Range operator() (typename Geometry::GlobalCoordinate const&) const { return value_; }

  friend LocalFunction localFunction (const ConstantFunction& self)
  {
    return LocalFunction{self.value_};
  }

private:
  Range value_;
};

int numErrors = 0;

// Compare the written components of `gf`, evaluated globally and locally, with `expected`
template <class GridView>
void check (std::string const& name, GridView const& gridView,
            Dune::Vtk::GridFunction<GridView> const& gf, std::vector<double> const& expected)
{
  auto const& element = *gridView.template begin<0>();
  auto local = element.geometry().local(element.geometry().center());
  auto global = element.geometry().center();

  auto lf = localFunction(gf);
  lf.bind(element);

  std::vector<double> localValues, globalValues;
  for (int i = 0; i < gf.numComponents(); ++i) {
    localValues.push_back(lf.evaluate(i, local));
    globalValues.push_back(gf.evaluate(i, global));
  }

  bool ok = int(lf.numComponents()) == gf.numComponents()
         && localValues == expected && globalValues == expected;
  if (!ok) {
    ++numErrors;
    std::cerr << "Error in '" << name << "': expected [";
    for (double v : expected) std::cerr << " " << v;
    std::cerr << " ], got local [";
    for (double v : localValues) std::cerr << " " << v;
    std::cerr << " ], global [";
    for (double v : globalValues) std::cerr << " " << v;
    std::cerr << " ]" << std::endl;
  }
}

int main (int argc, char** argv)
{
  using namespace Dune;
  MPIHelper::instance(argc, argv);

  YaspGrid<2> grid({1.0,1.0}, {1,1});
  using GridView = YaspGrid<2>::LeafGridView;
  GridView gridView = grid.leafGridView();

  using RT = Vtk::RangeTypes;
  using GF = Vtk::GridFunction<GridView>;

  // create a function with the default FieldInfo as used in `VtkWriter::addPointData(f, name)`
  auto make = [](auto const& value, std::optional<RT> rangeType = std::nullopt,
                 std::optional<int> size = std::nullopt) {
    using Range = std::decay_t<decltype(value)>;
    int n = size.value_or(Vtk::dimRange<Range>());
    return GF{ConstantFunction<GridView,Range>{value}, Vtk::FieldInfo{"f", n, rangeType.value_or(RT::AUTO)}};
  };

  FieldVector<double,2> v2{1,2};
  FieldVector<double,9> v9{1,2,3,4,5,6,7,8,9};
  FieldMatrix<double,1,2> m12{{1,2}};
  FieldMatrix<double,2,1> m21{{1},{2}};
  FieldMatrix<double,2,2> m22{{1,2},{3,4}};
  FieldMatrix<double,3,2> m32{{1,2},{3,4},{5,6}};
  FieldMatrix<double,3,3> m33{{1,2,3},{4,5,6},{7,8,9}};

  // scalars
  check("scalar", gridView, make(42.0), {42});
  check("scalar unspecified", gridView, make(42.0, RT::UNSPECIFIED), {42});

  // vectors are padded with zeros
  check("vector2", gridView, make(v2), {1,2,0});
  check("matrix<1,2> as vector", gridView, make(m12), {1,2,0});
  check("matrix<2,1> as vector", gridView, make(m21), {1,2,0});
  check("matrix<2,2> as vector", gridView, make(m22, RT::VECTOR), {1,2,3});

  // tensors are padded to 3x3 respecting the matrix shape
  check("matrix<2,2> as tensor", gridView, make(m22), {1,2,0, 3,4,0, 0,0,0});
  check("matrix<2,2> as tensor (9 components)", gridView, make(m22, RT::TENSOR, 9), {1,2,0, 3,4,0, 0,0,0});
  check("matrix<3,2> as tensor", gridView, make(m32), {1,2,0, 3,4,0, 5,6,0});
  check("matrix<3,3> as tensor", gridView, make(m33), {1,2,3, 4,5,6, 7,8,9});
  check("vector9 as tensor", gridView, make(v9), {1,2,3, 4,5,6, 7,8,9});

  // without range-type restriction the components are flattened lexicographically
  check("matrix<2,2> unspecified", gridView, make(m22, RT::UNSPECIFIED), {1,2,3,4});

  // component selection
  GF sel = make(m22, RT::UNSPECIFIED);
  sel.setComponents({3,0});
  check("matrix<2,2> components {3,0}", gridView, sel, {4,1});

  // wrapping a GridFunction into another GridFunction does not change the layout
  GF inner = make(m22);
  check("wrapped matrix<2,2> as tensor", gridView, GF{inner, Vtk::FieldInfo{"f", 9, RT::TENSOR}}, {1,2,0, 3,4,0, 0,0,0});
  GF innerVec = make(v2);
  check("wrapped vector2", gridView, GF{innerVec, Vtk::FieldInfo{"f", 3, RT::VECTOR}}, {1,2,0});

  return numErrors > 0 ? 1 : 0;
}
