#include <config.h>

#include <optional>

#include <dune/grid/io/file/vtk/common.hh>
#include <dune/grid/utility/structuredgridfactory.hh>
#include <dune/vtk/function.hh>
#include <dune/vtk/vtkwriter.hh>

#if HAVE_DUNE_UGGRID
  #include <dune/grid/uggrid.hh>
  using GridType = Dune::UGGrid<2>;
#else
  #include <dune/grid/yaspgrid.hh>
  using GridType = Dune::YaspGrid<2>;
#endif


// Wrapper for global-coordinate functions F
template <class GridView, class F>
class GlobalFunction
{
  using Element = typename GridView::template Codim<0>::Entity;
  using Geometry = typename Element::Geometry;

public:
  GlobalFunction (GridView const& gridView, F const& f)
    : gridView_(gridView)
    , f_(f)
  {}

  void bind(Element const& element) { geometry_.emplace(element.geometry()); }
  void unbind() { geometry_.reset(); }

  auto operator() (typename Geometry::LocalCoordinate const& local) const
  {
    assert(!!geometry_);
    return f_(geometry_->global(local));
  }

private:
  GridView gridView_;
  F f_;
  std::optional<Geometry> geometry_;
};

int main (int argc, char** argv)
{
  using namespace Dune;
  MPIHelper::instance(argc, argv);

  auto grid = StructuredGridFactory<GridType>::createCubeGrid({0.0,0.0}, {1.0,2.0}, {2u,4u});

  using GridView = typename GridType::LeafGridView;
  GridView gridView = grid->leafGridView();
  VtkWriter writer{gridView, Vtk::FormatTypes::ASCII};

  // 1. add (legacy) VTKFunction
  std::vector<double> p1function(gridView.size(2), 1.0);
  using P1Function = P1VTKFunction<GridView,std::vector<double>>;
  std::shared_ptr<VTKFunction<GridView> const> f1(new P1Function(gridView, p1function, "p1"));
  writer.addPointData(f1);

  // 2. Add GlobalFunction
  auto f2 = GlobalFunction{gridView, [](auto x) { return x[0]+x[1]; }};
  writer.addPointData(f2, "global");

  // 3. Add data + Vtk::FieldInfo description
  auto f3 = GlobalFunction{gridView, [](auto x) { return x; }};
  writer.addPointData(f3, Dune::Vtk::FieldInfo{"vector1", 3, Vtk::RangeTypes::VECTOR});

  // 4. Add data + Dune::VTK::FieldInfo description
  writer.addPointData(f3, Dune::VTK::FieldInfo{"vector2", Dune::VTK::FieldInfo::Type::vector, 3, Dune::VTK::Precision::float64});

  // 5. Wrap function explicitly into Vtk::Function
  writer.addPointData(Vtk::Function<GridView>{f3, "vector3", 3}); // calls copy-constructor of Vtk::Function
  writer.addPointData(Vtk::Function<GridView>{f3, "vector3", 3}, "vector4", 3); // calls grid-function constructor

  writer.addPointData(Vtk::Function<GridView>{f3, "vector5", {0,1}});
  writer.addPointData(Vtk::Function<GridView>{f3, "vector5"}, "vector6", std::vector{0}, Vtk::RangeTypes::VECTOR);


  // test default constructible
  Vtk::Function<GridView> func0;

  // test constructible by (legacy) VTKFunction
  Vtk::Function<GridView> func1{f1};
  writer.addPointData(func1);

  // test constructible by local-function
  Vtk::Function<GridView> func2{f2, "f2"};
  writer.addPointData(func2);
  Vtk::Function<GridView> func3{f3, "f3", 3};
  writer.addPointData(func3);

  // test constructible with component vector
  Vtk::Function<GridView> func4a{f3, "f4a", 1};
  Vtk::Function<GridView> func4b{f3, "f4b", {1}}; // == func4a
  Vtk::Function<GridView> func4c{f3, "f4c", std::vector{1}};
  writer.addPointData(func4a);
  writer.addPointData(func4b);
  writer.addPointData(func4c);

  // Test copy-constructible
  auto func5{func3};
  auto func6 = func3;

  // Test move-constructible
  auto func7{std::move(func5)};
  writer.addPointData(func7, "f7");

  auto func8 = std::move(func6);
  writer.addPointData(func8, "f8");

  writer.write("test-function.vtu");
}