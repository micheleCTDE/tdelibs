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

tde_add_check_executable( tdehtmlselectremoveconversiontest
  SOURCES htmlselectremoveconversiontest.cpp
  LINK tdehtml-shared
)

add_dependencies( tdehtmlselectremoveconversiontest tdebuildsycoca )

tde_add_check_executable( tdehtmldomintegerconversiontest
  SOURCES htmldomintegerconversiontest.cpp
  LINK tdehtml-shared
)

add_dependencies( tdehtmldomintegerconversiontest tdebuildsycoca )

set( _select_remove_test_home "${CMAKE_CURRENT_BINARY_DIR}/select-remove-test-home" )
add_test( NAME tdehtmlselectremoveconversiontest-sycoca
  COMMAND ${CMAKE_COMMAND} -E env
    "TDEHOME=${_select_remove_test_home}"
    "TMPDIR=${CMAKE_CURRENT_BINARY_DIR}"
    $<TARGET_FILE:tdebuildsycoca> --noincremental )
set_tests_properties( tdehtmlselectremoveconversiontest-sycoca PROPERTIES
  FIXTURES_SETUP tdehtmlselectremoveconversiontest_home )

add_test( NAME tdehtml/tdehtmlselectremoveconversiontest
  COMMAND ${CMAKE_COMMAND} -E env
    "TDEHOME=${_select_remove_test_home}"
    "TMPDIR=${CMAKE_CURRENT_BINARY_DIR}"
    $<TARGET_FILE:tdehtmlselectremoveconversiontest> )
set_tests_properties( tdehtml/tdehtmlselectremoveconversiontest PROPERTIES
  FIXTURES_REQUIRED tdehtmlselectremoveconversiontest_home )

add_test( NAME tdehtml/tdehtmldomintegerconversiontest
  COMMAND ${CMAKE_COMMAND} -E env
    "TDEHOME=${_select_remove_test_home}"
    "TMPDIR=${CMAKE_CURRENT_BINARY_DIR}"
    $<TARGET_FILE:tdehtmldomintegerconversiontest> )
set_tests_properties( tdehtml/tdehtmldomintegerconversiontest PROPERTIES
  FIXTURES_REQUIRED tdehtmlselectremoveconversiontest_home )
