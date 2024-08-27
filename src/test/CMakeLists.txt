dune_add_test(NAME dunevtk_reader_writer_test
              SOURCES reader_writer_test.cc
              LINK_LIBRARIES dunevtk)

dune_add_test(NAME dunevtk_parallel_reader_writer_test
              SOURCES parallel_reader_writer_test.cc
              LINK_LIBRARIES dunevtk)

dune_add_test(NAME dunevtk_mixed_element_test
              SOURCES mixed_element_test.cc
              LINK_LIBRARIES dunevtk)
