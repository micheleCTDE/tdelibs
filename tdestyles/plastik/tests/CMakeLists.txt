include_directories(
  ${TQT_INCLUDE_DIRS}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/tdefx
  ${CMAKE_SOURCE_DIR}/tdecore
)

link_directories(
  ${TQT_LIBRARY_DIRS}
)

tde_add_check_executable( plastik-cache-regression AUTOMOC
  SOURCES cache-regression.cpp ../plastik.cpp ../misc.cpp
  LINK tdefx-shared
)
target_compile_definitions( plastik-cache-regression PRIVATE PLASTIK_CACHE_TEST )
add_dependencies( plastik-cache-regression plastik-module )
add_custom_command( TARGET plastik-cache-regression POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory
    "${CMAKE_CURRENT_BINARY_DIR}/test-plugin-root/styles"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:plastik-module>"
    "${CMAKE_CURRENT_BINARY_DIR}/test-plugin-root/styles/plastik.so"
)

option( PLASTIK_CACHE_TEST_SANITIZERS
  "Build the Plastik cache regression test with address and undefined sanitizers" OFF )
if( PLASTIK_CACHE_TEST_SANITIZERS )
  if( CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" )
    target_compile_options( plastik-cache-regression PRIVATE
      -fsanitize=address,undefined -fno-omit-frame-pointer )
    set_property( TARGET plastik-cache-regression APPEND_STRING PROPERTY LINK_FLAGS
      " -fsanitize=address,undefined" )
  else( )
    message( FATAL_ERROR "PLASTIK_CACHE_TEST_SANITIZERS requires GCC or Clang" )
  endif( )
endif( )

find_program( XVFB_RUN_EXECUTABLE xvfb-run )
foreach( _case collision reject-gradient reject-pixel eviction )
  if( XVFB_RUN_EXECUTABLE )
    add_test( NAME tdestyles/plastik/cache-${_case}
      COMMAND ${XVFB_RUN_EXECUTABLE} -a $<TARGET_FILE:plastik-cache-regression> ${_case} )
  else( )
    add_test( NAME tdestyles/plastik/cache-${_case}
      COMMAND plastik-cache-regression ${_case} )
  endif( )
endforeach( )
if( XVFB_RUN_EXECUTABLE )
  add_test( NAME tdestyles/plastik/plugin-integration
    COMMAND ${XVFB_RUN_EXECUTABLE} -a $<TARGET_FILE:plastik-cache-regression>
      plugin-integration "${CMAKE_CURRENT_BINARY_DIR}/test-plugin-root" )
else( )
  add_test( NAME tdestyles/plastik/plugin-integration
    COMMAND plastik-cache-regression plugin-integration
      "${CMAKE_CURRENT_BINARY_DIR}/test-plugin-root" )
endif( )
