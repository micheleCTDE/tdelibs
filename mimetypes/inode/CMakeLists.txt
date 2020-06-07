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
    block.desktop chardevice.desktop directory-locked.desktop
    directory.desktop fifo.desktop socket.desktop
)
  tde_create_translated_desktop(
    SOURCE ${_mimetype}
    DESTINATION ${MIME_INSTALL_DIR}/inode
    PO_DIR ${CMAKE_SOURCE_DIR}/translations/desktop_files/mimetypes
  )
endforeach()
