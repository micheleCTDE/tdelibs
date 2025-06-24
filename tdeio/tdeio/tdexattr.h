/*******************************************************************************
  Extended attributes support for TDE
  Copyright © 2025 Philippe Mavridis <philippe.mavridis@yandex.com>

  Based on xattr_p.h from KFileMetaData
  Copyright © 2014 Raphael Kubo da Costa <rakuco@FreeBSD.org>

  This program or library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Lesser General Public License as
  published by the Free Software Foundation; either version 2.1 of the License,
  or (at your option) any later version.

  This library is distributed in the hope that it will be useful, but WITHOUT
  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
  FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public License for more
  details.

  You should have received a copy of the GNU Lesser General Public License
  along with this library; if not, write to the Free Software Foundation, Inc.,
  51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA

*******************************************************************************/

#ifndef __TDEXATTR_H
#define __TDEXATTR_H

#include <kurl.h>
#include <tdeio/global.h>
#include <tqvaluelist.h>

/**
 * Extended attributes support class for TDE.
 *
 * This class implements extended attributes support for TDE. Static methods are
 * provided which can list, read and write user-defined extended attributes of
 * local files.
 *
 * @author Philippe Mavridis <philippe.mavridis@yandex.com>
 */

class TDEIO_EXPORT TDEXAttr
{
  public:
    /**
     * List all the extended attributes of a file.
     * @param url the URL of the file
     * @param list pointer to a TQCString list where the list of attributes will be stored
     * @return the status of the operation (0 for success, enum TDEIO::Error otherwise)
     */
    static uint list(const KURL& url, const TQCString &ns, TQValueList<TQCString> *list);

    /**
     * Read the value of an extended attribute.
     * @param url the URL of the file
     * @param attr attribute name
     * @param value pointer to TQCString where the value of the attribute @p attr will be stored
     * @return the status of the operation (0 for success, enum TDEIO::Error otherwise)
     */
    static uint read(const KURL& url, const TQCString &ns, const TQCString& attribute, TQCString *value);

    /**
     * Modify the value of an extended attribute.
     *
     * @param url the URL of the file
     * @param attr attribute name
     * @param value new value of the attribute @p attr
     * @return the status of the operation (0 for success, enum TDEIO::Error otherwise)
     */
    static uint write(const KURL& url, const TQCString &ns, const TQCString& attribute, const TQCString& value);

    /**
     * Remove an extended attribute.
     *
     * @param url the URL of the file
     * @param attr attribute name
     * @return the status of the operation (0 for success, enum TDEIO::Error otherwise)
     */
    static uint remove(const KURL& url, const TQCString &ns, const TQCString& attribute);

    /**
      * Check if reading extended attributes is supported for the given URL
      * and namespace.
      *
      * @param url the URL of the file
      * @return true if extended attributes are supported, false otherwise
      */
    static bool readSupported(const KURL& url, const TQCString &ns);

    /**
      * Check if writing extended attributes is supported for the given URL
      * and namespace.
      *
      * @param url the URL of the file
      * @return true if extended attributes are supported, false otherwise
      */
    static bool writeSupported(const KURL& url, const TQCString &ns);

  private:
    static TQCString getLocalAttributeName(const TQCString& attr);
    static TQCString getVisibleAttributeName(const TQCString& attr);
    static uint parseError(int _errno, int command);
};

#endif // __TDEXATTR_H
// kate: replace-tabs true; tab-width 2;