add_python_targets(vtk
  __init__
)
dune_add_pybind11_module(NAME _vtk)
target_link_libraries(_vtk PUBLIC Dune::Vtk)
if(SKBUILD)
  install(TARGETS _vtk LIBRARY DESTINATION python/dune/vtk)
endif()
