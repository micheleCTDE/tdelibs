#################################################
#
#  Lzip compression filter
#
#################################################

include_directories(
  ${TQT_INCLUDE_DIRS}
  ${LZIP_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}
  ${CMAKE_BINARY_DIR}/tdecore
  ${CMAKE_SOURCE_DIR}/tdecore
  ${CMAKE_SOURCE_DIR}/tdeio/tdeio
)

link_directories(
  ${TQT_LIBRARY_DIRS}
)


##### other data ################################

tde_create_translated_desktop(
  SOURCE klzipfilter.desktop
  DESTINATION ${SERVICES_INSTALL_DIR}
  PO_DIR tdeioslave-desktops
)


##### klzipfilter ###############################

set( target klzipfilter )

set( ${target}_SRCS
  klzipfilter.cpp
)

tde_add_kpart( ${target} AUTOMOC
  SOURCES ${${target}_SRCS}
  LINK tdeio-shared ${LZIP_LIBRARIES}
  DESTINATION ${PLUGIN_INSTALL_DIR}
)
