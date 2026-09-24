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

#include "externalthumbnailer.h"

#include <stdlib.h>
#include <limits.h>

#include <tqdir.h>
#include <tqfileinfo.h>

#include <tdesimpleconfig.h>
#include <tdestandarddirs.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

namespace
{

static TQStringList dataDirectories()
{
    TQStringList result;
    const char *dataHome = getenv("XDG_DATA_HOME");
    TQString userDir;

    if (dataHome && *dataHome)
        userDir = TQString::fromLocal8Bit(dataHome);
    else
        userDir = TQDir::homeDirPath() + "/.local/share";

    if (!userDir.isEmpty() && !TQDir::isRelativePath(userDir))
        result.append(userDir);

    const char *dataDirs = getenv("XDG_DATA_DIRS");
    TQString systemDirs;
    if (dataDirs && *dataDirs)
        systemDirs = TQString::fromLocal8Bit(dataDirs);
    else
        systemDirs = "/usr/local/share:/usr/share";

    TQStringList configuredDirs = TQStringList::split(":", systemDirs, true);
    for (TQStringList::ConstIterator it = configuredDirs.begin();
         it != configuredDirs.end(); ++it)
    {
        if (!(*it).isEmpty() && !TQDir::isRelativePath(*it))
            result.append(*it);
    }

    return result;
}

static bool isWithinDirectory(const TQString &path, const TQString &directory)
{
    TQString prefix = directory;
    if (!prefix.endsWith("/"))
        prefix += "/";
    return path.startsWith(prefix);
}

static TQString canonicalPath(const TQString &path)
{
    char resolvedPath[PATH_MAX];
    if (!realpath(path.local8Bit(), resolvedPath))
        return TQString::null;
    return TQString::fromLocal8Bit(resolvedPath);
}

static bool isValidMimeType(const TQString &mimeType)
{
    int slash = mimeType.find('/');
    if (slash <= 0 || slash == (int)mimeType.length() - 1 ||
        mimeType.find('/', slash + 1) != -1)
        return false;

    for (uint i = 0; i < mimeType.length(); ++i)
    {
        TQChar c = mimeType[i];
        if (c == '/')
            continue;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '!' || c == '#' || c == '$' ||
            c == '&' || c == '^' || c == '_' || c == '.' || c == '+' ||
            c == '-')
            continue;
        return false;
    }

    return true;
}

static TQStringList parseMimeTypes(const TQString &value)
{
    TQStringList result;
    int start = 0;
    while (start <= (int)value.length())
    {
        int separator = value.find(';', start);
        TQString mimeType = (separator == -1)
            ? value.mid(start) : value.mid(start, separator - start);
        mimeType = mimeType.stripWhiteSpace().lower();
        if (isValidMimeType(mimeType) && !result.contains(mimeType))
            result.append(mimeType);
        if (separator == -1)
            break;
        start = separator + 1;
    }
    return result;
}

}

namespace TDEIO
{

const char *ExternalThumbnailer::providerIdentifier()
{
    return "externalthumbnailers";
}

ExternalThumbnailer::ExternalThumbnailer()
{
}

ExternalThumbnailer::ExternalThumbnailer(const TQString &path,
                                         const TQString &exec,
                                         const TQString &tryExec,
                                         const TQStringList &mimeTypes)
    : m_path(path), m_exec(exec), m_tryExec(tryExec), m_mimeTypes(mimeTypes)
{
}

ExternalThumbnailer::List ExternalThumbnailer::all()
{
    List result;
    TQStringList seenBasenames;
    TQStringList seenDirectories;
    TQStringList directories = dataDirectories();

    for (TQStringList::ConstIterator dirIt = directories.begin();
         dirIt != directories.end(); ++dirIt)
    {
        TQDir dir(*dirIt + "/thumbnailers");
        if (!dir.exists())
            continue;

        TQString canonicalDirectory = canonicalPath(dir.absPath());
        if (canonicalDirectory.isEmpty() ||
            seenDirectories.contains(canonicalDirectory))
            continue;
        seenDirectories.append(canonicalDirectory);

        TQStringList files = dir.entryList("*.thumbnailer",
                                          TQDir::Files | TQDir::Readable,
                                          TQDir::Name);
        for (TQStringList::ConstIterator fileIt = files.begin();
             fileIt != files.end(); ++fileIt)
        {
            if (seenBasenames.contains(*fileIt))
                continue;
            seenBasenames.append(*fileIt);

            TQString descriptorPath = canonicalPath(dir.absPath() + "/" + *fileIt);
            if (descriptorPath.isEmpty() ||
                !isWithinDirectory(descriptorPath, canonicalDirectory))
                continue;

            ExternalThumbnailer descriptor;
            if (readDescriptor(descriptorPath, descriptor))
                result.append(descriptor);
        }
    }

    TQStringList claimedMimeTypes;
    List filtered;
    for (List::ConstIterator it = result.begin(); it != result.end(); ++it)
    {
        TQStringList uniqueMimeTypes;
        TQStringList mimeTypes = (*it).mimeTypes();
        for (TQStringList::ConstIterator mimeIt = mimeTypes.begin();
             mimeIt != mimeTypes.end(); ++mimeIt)
        {
            if (!claimedMimeTypes.contains(*mimeIt))
            {
                claimedMimeTypes.append(*mimeIt);
                uniqueMimeTypes.append(*mimeIt);
            }
        }
        if (!uniqueMimeTypes.isEmpty())
            filtered.append(ExternalThumbnailer((*it).path(), (*it).exec(),
                                                (*it).tryExec(), uniqueMimeTypes));
    }
    return filtered;
}

TQStringList ExternalThumbnailer::supportedMimeTypes()
{
    TQStringList result;
    List descriptors = all();
    for (List::ConstIterator it = descriptors.begin(); it != descriptors.end(); ++it)
    {
        TQStringList mimeTypes = (*it).mimeTypes();
        for (TQStringList::ConstIterator mimeIt = mimeTypes.begin();
             mimeIt != mimeTypes.end(); ++mimeIt)
        {
            if (!result.contains(*mimeIt))
                result.append(*mimeIt);
        }
    }
    return result;
}

bool ExternalThumbnailer::findForMimeType(const TQString &mimeType,
                                          ExternalThumbnailer &thumbnailer)
{
    TQString normalizedMimeType = mimeType.stripWhiteSpace().lower();
    List descriptors = all();
    for (List::ConstIterator it = descriptors.begin(); it != descriptors.end(); ++it)
    {
        if ((*it).mimeTypes().contains(normalizedMimeType))
        {
            thumbnailer = *it;
            return true;
        }
    }
    return false;
}

bool ExternalThumbnailer::findByPath(const TQString &path,
                                     ExternalThumbnailer &thumbnailer)
{
    if (!path.endsWith(".thumbnailer"))
        return false;
    TQString requestedPath = canonicalPath(path);
    if (requestedPath.isEmpty())
        return false;

    List descriptors = all();
    for (List::ConstIterator it = descriptors.begin(); it != descriptors.end(); ++it)
    {
        if ((*it).path() == requestedPath)
        {
            thumbnailer = *it;
            return true;
        }
    }
    return false;
}

bool ExternalThumbnailer::readDescriptor(const TQString &path,
                                         ExternalThumbnailer &thumbnailer)
{
    TQFileInfo info(path);
    if (!info.isFile() || !info.isReadable() ||
        !info.fileName().endsWith(".thumbnailer"))
        return false;

    TDESimpleConfig config(path, true);
    if (!config.hasGroup("Thumbnailer Entry"))
        return false;
    config.setGroup("Thumbnailer Entry");

    if (!config.hasKey("Exec"))
        return false;
    TQString exec = config.readEntry("Exec");
    if (exec.stripWhiteSpace().isEmpty() || !config.hasKey("MimeType"))
        return false;

    TQStringList mimeTypes = parseMimeTypes(config.readEntry("MimeType"));
    if (mimeTypes.isEmpty())
        return false;

    TQString tryExec;
    if (config.hasKey("TryExec"))
    {
        tryExec = config.readEntry("TryExec");
        TQString executableName = tryExec.stripWhiteSpace();
        if (!executableName.isEmpty())
        {
            TQString executable = TDEStandardDirs::findExe(executableName);
            if (executable.isEmpty())
                return false;
        }
    }

    thumbnailer = ExternalThumbnailer(path, exec, tryExec, mimeTypes);
    return true;
}

}
