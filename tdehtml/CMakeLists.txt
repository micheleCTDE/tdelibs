#################################################
#
#  (C) 2010 Serghei Amelian
#  serghei (DOT) amelian (AT) gmail.com
#
#  Improvements and feedback are welcome
#
#  This file is released under GPL >= 2
#
#################################################

set( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${WOVERLOADED_VIRTUAL}" )

add_subdirectory( misc )
add_subdirectory( dom )
add_subdirectory( css )
add_subdirectory( xml )
add_subdirectory( html )
add_subdirectory( rendering )
add_subdirectory( java )
add_subdirectory( ecma )
add_subdirectory( tdemultipart )

include_directories(
  ${TQT_INCLUDE_DIRS}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_BINARY_DIR}
  ${CMAKE_BINARY_DIR}/kjs
  ${CMAKE_BINARY_DIR}/tdeio/kssl
  ${CMAKE_BINARY_DIR}/tdecore
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/dcop
  ${CMAKE_SOURCE_DIR}/tdefx
  ${CMAKE_SOURCE_DIR}/tdecore
  ${CMAKE_SOURCE_DIR}/tdeui
  ${CMAKE_SOURCE_DIR}/tdeio
  ${CMAKE_SOURCE_DIR}/tdeio/tdeio
  ${CMAKE_SOURCE_DIR}/tdeio/tdefile
  ${CMAKE_SOURCE_DIR}/tdeio/kssl
  ${CMAKE_SOURCE_DIR}/tdeutils
  ${CMAKE_SOURCE_DIR}/tdewallet/client
  ${CMAKE_SOURCE_DIR}/tdeprint
)

link_directories(
  ${TQT_LIBRARY_DIRS}
)


##### headers ###################################

install( FILES
    tdehtmlview.h tdehtml_part.h tdehtml_events.h
    tdehtml_settings.h tdehtmldefaults.h
  DESTINATION ${INCLUDE_INSTALL_DIR} )


##### other data ################################

tde_create_translated_desktop(
  SOURCE tdehtml.desktop tdehtmlimage.desktop
  DESTINATION ${SERVICES_INSTALL_DIR}
  PO_DIR tdehtml-desktops
)

install( FILES tdehtml.rc tdehtml_browser.rc tdehtml_popupmenu.rc DESTINATION ${DATA_INSTALL_DIR}/tdehtml )


##### tdehtml #####################################

set( target tdehtml )

set( ${target}_SRCS
  tdehtmlview.cpp tdehtml_part.cpp tdehtml_run.cpp
  tdehtml_factory.cpp tdehtml_settings.cpp tdehtml_events.cpp
  tdehtml_ext.cpp tdehtml_pagecache.cpp tdehtml_iface.cpp
  tdehtml_printsettings.cpp tdehtmlimage.cpp kjserrordlg.ui
  htmlpageinfo.ui tdehtml_iface.skel
)

### FIXME what is this?
### if include_VERSION_SCRIPT
### VSCRIPT = -Wl,--version-script=$(srcdir)/libtdehtml.map
### endif

### FIXME what about java?
### FIXME maybe static libs must be embedded?

tde_add_library( ${target} SHARED AUTOMOC
  SOURCES ${${target}_SRCS}
  VERSION 14.0.0
  LINK ${VSCRIPT} kjava-static kjs_html-static tdehtmldom-static tdehtmlcss-static
    tdehtmlhtml-static tdehtmlxml-static tdehtmlrender-static tdehtmlmisc-static
    tdeutils-shared tdeprint-shared
  LINK_PRIVATE kjs-shared
  DESTINATION ${LIB_INSTALL_DIR}
)


##### libtdehtmlpart ##############################

set( target libtdehtmlpart )

set( ${target}_SRCS
  dummy.cpp
)

file( WRITE ${CMAKE_CURRENT_BINARY_DIR}/dummy.cpp
"#include <tdelibs_export.h>
extern \"C\" TDE_EXPORT void* init_libtdehtml();
extern \"C\" TDE_EXPORT void* init_libtdehtmlpart() { return init_libtdehtml(); }
" )

tde_add_kpart( ${target}
  SOURCES ${${target}_SRCS}
  LINK tdehtml-shared
  DESTINATION ${PLUGIN_INSTALL_DIR}
)


##### tdehtmlimagepart ############################

set( target tdehtmlimagepart )

set( ${target}_SRCS
  imgdummy.cpp
)

file( WRITE ${CMAKE_CURRENT_BINARY_DIR}/imgdummy.cpp
"
#include <tdelibs_export.h>
extern \"C\"  TDE_EXPORT void* init_tdehtmlimagefactory();
extern \"C\"  TDE_EXPORT void* init_tdehtmlimagepart() { return init_tdehtmlimagefactory(); }
" )

tde_add_kpart( ${target}
  SOURCES ${${target}_SRCS}
  LINK tdehtml-shared
  DESTINATION ${PLUGIN_INSTALL_DIR}
)


##### regression test harness ####################

# Keep the historical TDEHTML regression runner available from the
# CMake build.  It is intentionally not registered as a plain CTest
# because it needs an explicit regression data directory.
set( testregression_SRCS test_regression.cpp )

# test_regression_fontoverload.cpp uses TQt's private font engine API to
# make paint dumps deterministic.  Some distributions do not install that
# private header, so keep the regression runner usable without it.
find_path( TQT_QFONTENGINE_PRIVATE_DIR
  NAMES qfontengine_p.h
  PATHS ${TQT_INCLUDE_DIRS}
  PATH_SUFFIXES private
)

if( TQT_QFONTENGINE_PRIVATE_DIR )
  list( APPEND testregression_SRCS test_regression_fontoverload.cpp )
else()
  message( STATUS "TQt private qfontengine_p.h not found; testregression will use the system font engine" )
endif()

# RenderLayer::dump() is compiled when the active C++ configuration omits NDEBUG.
string( TOUPPER "${CMAKE_BUILD_TYPE}" _tdehtml_build_type )
set( _tdehtml_active_cxx_flags "${CMAKE_CXX_FLAGS_${_tdehtml_build_type}}" )
set( _tdehtml_saved_required_flags "${CMAKE_REQUIRED_FLAGS}" )
set( CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} ${_tdehtml_active_cxx_flags}" )
unset( TDEHTML_HAS_RENDERLAYER_DUMP CACHE )
unset( TDEHTML_HAS_RENDERLAYER_DUMP )
check_cxx_source_compiles( "
#ifdef NDEBUG
#error NDEBUG disables RenderLayer::dump()
#endif
int main() { return 0; }"
  TDEHTML_HAS_RENDERLAYER_DUMP )
set( CMAKE_REQUIRED_FLAGS "${_tdehtml_saved_required_flags}" )
unset( _tdehtml_build_type )
unset( _tdehtml_active_cxx_flags )
unset( _tdehtml_saved_required_flags )

if( TDEHTML_HAS_RENDERLAYER_DUMP )
  tde_add_check_executable( testregression AUTOMOC
    SOURCES ${testregression_SRCS}
    LINK tdehtml-shared kjs-shared
  )
endif()
