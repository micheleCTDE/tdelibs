include_directories(
  ${TQT_INCLUDE_DIRS}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/tdecore
  ${CMAKE_SOURCE_DIR}/tdehtml
)

link_directories(
  ${TQT_LIBRARY_DIRS}
)

tde_add_check_executable( tdehtmlrenderselectnoselectiontest
  SOURCES renderselectnoselectiontest.cpp
  LINK tdehtml-shared
)

add_dependencies( tdehtmlrenderselectnoselectiontest tdebuildsycoca )

set( _renderselect_test_home "${CMAKE_CURRENT_BINARY_DIR}/renderselect-test-home" )
add_test( NAME tdehtmlrenderselectnoselectiontest-sycoca
  COMMAND ${CMAKE_COMMAND} -E env
    "TDEHOME=${_renderselect_test_home}"
    "TMPDIR=${CMAKE_CURRENT_BINARY_DIR}"
    $<TARGET_FILE:tdebuildsycoca> --noincremental )
set_tests_properties( tdehtmlrenderselectnoselectiontest-sycoca PROPERTIES
  FIXTURES_SETUP tdehtmlrenderselectnoselectiontest_home )

add_test( NAME tdehtml/tdehtmlrenderselectnoselectiontest
  COMMAND ${CMAKE_COMMAND} -E env
    "TDEHOME=${_renderselect_test_home}"
    "TMPDIR=${CMAKE_CURRENT_BINARY_DIR}"
    $<TARGET_FILE:tdehtmlrenderselectnoselectiontest> )
set_tests_properties( tdehtml/tdehtmlrenderselectnoselectiontest PROPERTIES
  FIXTURES_REQUIRED tdehtmlrenderselectnoselectiontest_home )
