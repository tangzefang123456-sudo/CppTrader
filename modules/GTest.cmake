# Google Test (GTest) CMake configuration
#
# This module will download and configure Google Test library.

if(NOT TARGET GTest)
  # Download and configure Google Test
  include(ExternalProject)
  ExternalProject_Add(GTest
    PREFIX ${CMAKE_CURRENT_BINARY_DIR}/googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG main
    CMAKE_ARGS -DCMAKE_INSTALL_PREFIX=${CMAKE_CURRENT_BINARY_DIR}/googletest/install
    UPDATE_DISCONNECTED ON
    BUILD_BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/googletest/install/lib/libgtest.a
                     ${CMAKE_CURRENT_BINARY_DIR}/googletest/install/lib/libgtest_main.a
  )

  # Create GTest imported target
  add_library(GTest::GTest STATIC IMPORTED)
  set_target_properties(GTest::GTest PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_BINARY_DIR}/googletest/install/lib/libgtest.a
    INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_BINARY_DIR}/googletest/install/include
  )

  add_library(GTest::Main STATIC IMPORTED)
  set_target_properties(GTest::Main PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_BINARY_DIR}/googletest/install/lib/libgtest_main.a
  )

  # Make sure GTest is built before any target that depends on it
  add_dependencies(GTest::GTest GTest)
  add_dependencies(GTest::Main GTest)
endif()
