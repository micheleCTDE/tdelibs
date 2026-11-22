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

##### check for yacc (bison) and lex (flex) #####

find_program( BISON_EXECUTABLE bison )
if( NOT BISON_EXECUTABLE )
  tde_message_fatal( "bison is required, but not found on your system" )
endif( )

find_program( FLEX_EXECUTABLE NAMES flex lex )
if( NOT FLEX_EXECUTABLE )
  tde_message_fatal( "flex is required, but not found on your system" )
endif( )


include_directories(
  ${TQT_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}
)

link_directories(
  ${TQT_LIBRARY_DIRS}
)


##### lex/yacc generation ##########################

add_custom_command(
  OUTPUT yacc.cpp yacc.cpp.h
  COMMAND ${BISON_EXECUTABLE}
  ARGS -t -d -v -o yacc.cpp --defines=yacc.cpp.h ${CMAKE_CURRENT_SOURCE_DIR}/yacc.yy
  DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/yacc.yy
)

add_custom_command(
  OUTPUT scanner.cpp
  COMMAND ${FLEX_EXECUTABLE}
  ARGS -B -8 -o scanner.cpp ${CMAKE_CURRENT_SOURCE_DIR}/scanner.ll
  DEPENDS yacc.cpp.h ${CMAKE_CURRENT_SOURCE_DIR}/scanner.ll
)

add_custom_target( dcopidl-parser
  DEPENDS yacc.cpp yacc.cpp.h scanner.cpp
)


##### dcopidl ###################################

set( target dcopidl )

set( ${target}_SRCS
  main.cpp
  ${CMAKE_CURRENT_BINARY_DIR}/yacc.cpp
  ${CMAKE_CURRENT_BINARY_DIR}/scanner.cpp
)

tde_add_executable( ${target}
  SOURCES ${${target}_SRCS}
  LINK DCOP-shared
  DESTINATION ${BIN_INSTALL_DIR}
  DEPENDENCIES dcopidl-parser
)
