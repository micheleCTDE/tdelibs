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

##### other data ################################

foreach( _mimetype
    mixed.desktop x-mixed-replace.desktop
)
  tde_create_translated_desktop(
    SOURCE ${_mimetype}
    DESTINATION ${MIME_INSTALL_DIR}/multipart
    PO_DIR ${CMAKE_SOURCE_DIR}/translations/desktop_files/mimetypes
  )
endforeach()
