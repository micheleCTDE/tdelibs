/* This file is part of the TDE libraries
   Copyright (C) 2026 Sebastião Guerra <sebastiao.luiz.guerra@gmail.com>

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU Library General Public License for more details.

   You should have received a copy of the GNU Library General Public License
   along with this library; see the file COPYING.LIB.  If not, write to
   the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.
*/

#ifndef TDEIO_EXTERNALTHUMBNAILER_H
#define TDEIO_EXTERNALTHUMBNAILER_H

#include <tqstring.h>
#include <tqstringlist.h>
#include <tqvaluelist.h>

#include <tdelibs_export.h>

namespace TDEIO
{

/** A validated external thumbnailer descriptor.
 *
 * This class only discovers and reads descriptors.  It never executes the
 * command stored in Exec.
 */
class TDEIO_EXPORT ExternalThumbnailer
{
public:
    typedef TQValueList<ExternalThumbnailer> List;

    /** Stable enabledPlugins identifier for external thumbnailers. */
    static const char *providerIdentifier();

    ExternalThumbnailer();

    /** Return valid descriptors in XDG search and conflict order. */
    static List all();

    /** Return MIME types claimed by valid descriptors, without duplicates. */
    static TQStringList supportedMimeTypes();

    /** Find the first valid descriptor claiming an exact MIME type. */
    static bool findForMimeType(const TQString &mimeType,
                                ExternalThumbnailer &thumbnailer);

    /** Revalidate a descriptor path against current XDG discovery paths. */
    static bool findByPath(const TQString &path,
                           ExternalThumbnailer &thumbnailer);

    TQString path() const { return m_path; }
    TQString exec() const { return m_exec; }
    TQString tryExec() const { return m_tryExec; }
    TQStringList mimeTypes() const { return m_mimeTypes; }

private:
    ExternalThumbnailer(const TQString &path, const TQString &exec,
                        const TQString &tryExec, const TQStringList &mimeTypes);
    static bool readDescriptor(const TQString &path,
                               ExternalThumbnailer &thumbnailer);

    TQString m_path;
    TQString m_exec;
    TQString m_tryExec;
    TQStringList m_mimeTypes;
};

}

#endif
