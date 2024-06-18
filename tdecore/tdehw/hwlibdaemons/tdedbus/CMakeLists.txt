#################################################
#
#  (C) 2020 Emanoil Kotsev
#  deloptes (AT) gmail.com
#
#  Improvements and feedback are welcome
#
#  This file is released under GPL >= 3
#
#################################################

add_definitions(
#  -DQT_THREAD_SUPPORT
  ${TQT_CFLAGS_OTHER}
)

add_subdirectory( interfaces )

include_directories(
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}
  ${CMAKE_BINARY_DIR}/interfaces
  ${TDE_INCLUDE_DIR}
  ${TQT_INCLUDE_DIRS}
  ${DBUS_TQT_INCLUDE_DIRS}
)

link_directories(
  ${TQT_LIBRARY_DIRS}
  ${TDE_LIB_DIR}
)

##### tde_dbus_hardwarecontrol ##################
tde_add_executable( tde_dbus_hardwarecontrol  AUTOMOC
  SOURCES HardwareControl.cpp main.cpp hardwarecontrolService.cpp
          BrightnessService.cpp CPUGovernorService.cpp DeviceServiceBase.cpp
          InputEventsService.cpp PowerService.cpp PropertiesService.cpp
  LINK ${DBUS_TQT_LIBRARIES} hwcontrolinterfaces-static tdecore-shared
  DESTINATION ${BIN_INSTALL_DIR}
)


##### other data ################################

configure_file( org.trinitydesktop.hardwarecontrol.service.cmake org.trinitydesktop.hardwarecontrol.service @ONLY )

install( FILES
    org.trinitydesktop.hardwarecontrol.conf
  DESTINATION ${DBUS_SYSTEM_CONF_DIRECTORY} )

install( FILES
    ${CMAKE_CURRENT_BINARY_DIR}/org.trinitydesktop.hardwarecontrol.service
  DESTINATION ${DBUS_SERVICE_DIRECTORY} )
