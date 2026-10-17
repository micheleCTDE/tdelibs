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

include_directories(
  ${TQT_INCLUDE_DIRS}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/tdecore
  ${CMAKE_SOURCE_DIR}/tdeui
  ${CMAKE_SOURCE_DIR}/tdefx
  ${CMAKE_SOURCE_DIR}/dcop
)

link_directories(
  ${TQT_LIBRARY_DIRS}
)

set( check_PROGS
  kaboutdialogtest kblendtest kbuttonboxtest kcharselecttest
  kcolortest kcolordlgtest kcomboboxtest kcompletiontest
  kdatepicktest kdatewidgettest kdialogbasetest
  kdockwidgetdemo kdockwidgettest
  kdualcolortest keditlistboxtest tdefontdialogtest
  kgradienttest khashtest kdesattest
  kledtest klineedittest klineeditdlgtest
  kmessageboxtest knuminputtest
  kpalettetest
  tdepopuptest kprogresstest krulertest kseparatortest
  kstatusbartest ktabctltest
  kunbalancedgrdtest twindowtest kwizardtest
  itemcontainertest kpanelmenutest kedittest
  kxmlguitest tdeaccelgentest ksystemtraytest tdelistviewtest
  ktextedittest tdemainwindowtest tdemainwindowrestoretest
  tdeactiontest kdatetimewidgettest ktimewidgettest
  tdespelltest kinputdialogtest ktabwidgettest kwordwraptest
  kdocktest qxembedtest ksqueezedtextlabeltest
  kpixmapregionselectordialogtest kjanuswidgettest tdetoolbarlabelactiontest
)

foreach( PROG ${test_PROGS} )
  tde_add_check_executable( ${PROG} AUTOMOC LINK tdeui-shared )
endforeach( PROG ${test_PROGS} )


##### shared pixmap lifecycle test ################

find_package( X11 REQUIRED )
find_program( XVFB_RUN_EXECUTABLE xvfb-run )
find_program( XAUTH_EXECUTABLE xauth )

include_directories( ${X11_INCLUDE_DIR} )

if( NOT XVFB_RUN_EXECUTABLE OR NOT XAUTH_EXECUTABLE )
  message( FATAL_ERROR
    "BUILD_TDEUI_TESTS requires xvfb-run and xauth for the shared pixmap tests." )
endif( )

tde_add_check_executable( ksharedpixmap_lifecycle_test AUTOMOC
  LINK tdeui-shared ${X11_LIBRARIES} )

set( _sharedpixmap_test_scenarios
  valid invalid-geometry bad-type bad-format bad-size property-new-value
  geometry-pending destroy-pending kroot-geometry-pending
  kroot-destroy-pending )

foreach( _scenario ${_sharedpixmap_test_scenarios} )
  add_test( NAME "tdeui/ksharedpixmap_${_scenario}"
    COMMAND ${XVFB_RUN_EXECUTABLE} -a
      $<TARGET_FILE:ksharedpixmap_lifecycle_test> ${_scenario} )
endforeach( _scenario ${_sharedpixmap_test_scenarios} )
