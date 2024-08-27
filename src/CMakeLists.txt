set(GRID_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../doc/")

dune_add_test(NAME dunevtk_vtkreader
              SOURCES vtkreader.cc
              LINK_LIBRARIES dunevtk)

dune_add_test(NAME dunevtk_legacyvtkwriter
              SOURCES legacyvtkwriter.cc
              LINK_LIBRARIES dunevtk)


dune_add_test(NAME dunevtk_vtkwriter
              SOURCES vtkwriter.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_benchmark
              SOURCES benchmark.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_datacollector
              SOURCES datacollector.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_datareader
              SOURCES datareader.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_dunegridvtkreader
              SOURCES dunegridvtkreader.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD "dune-uggrid_FOUND OR dune-alugrid_FOUND")

dune_add_test(NAME dunevtk_lagrangepoints SOURCES lagrangepoints.cc
  LINK_LIBRARIES dunevtk)

dune_add_test(NAME dunevtk_lagrangereader
              SOURCES lagrangereader.cc
              COMPILE_DEFINITIONS "GRID_PATH=\"${GRID_PATH}\""
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-foamgrid_FOUND)

dune_add_test(NAME dunevtk_structuredgridwriter
              SOURCES structuredgridwriter.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_geometrygrid
              SOURCES geometrygrid.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_timeserieswriter
              SOURCES timeserieswriter.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_pvdwriter
              SOURCES pvdwriter.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_vectorwriter
              SOURCES vectorwriter.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_codimwriter
              SOURCES codimwriter.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD dune-functions_FOUND)

if (dune-polygongrid_FOUND)
  # CMAKE_GUARD can not be used, since a dummy target is created and linked against dunepolygongrid
  dune_add_test(NAME dunevtk_polygongrid
                SOURCES polygongrid.cc
                LINK_LIBRARIES dunevtk dunepolygongrid)
endif ()

add_subdirectory(test)
