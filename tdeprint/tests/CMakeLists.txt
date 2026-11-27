include_directories(
  ${CUPS_INCLUDE_DIR}
  ${TQT_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}
  ${CMAKE_BINARY_DIR}/tdecore
  ${CMAKE_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/dcop
  ${CMAKE_SOURCE_DIR}/tdecore
  ${CMAKE_SOURCE_DIR}/tdeui
  ${CMAKE_SOURCE_DIR}/tdeio
  ${CMAKE_SOURCE_DIR}/tdeio/tdeio
  ${CMAKE_SOURCE_DIR}/tdeprint
)

link_directories( ${TQT_LIBRARY_DIRS} )

tde_add_check_executable( kmvirtualmanagertest
  SOURCES kmvirtualmanagertest.cpp
  LINK tdeprint-shared ${CUPS_LIBRARIES}
  TEST
)
