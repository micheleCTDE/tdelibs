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

#include <tdeio/externalthumbnailer.h>
#include <tdeio/previewjob.h>

#include <tdeinstance.h>

#include <tqdir.h>
#include <tqfile.h>
#include <tqfileinfo.h>
#include <tqtextstream.h>

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

static int failures = 0;

static void check(bool condition, const char *message)
{
    if (!condition)
    {
        fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

static bool makeDir(const TQString &path)
{
    if (TQDir(path).exists())
        return true;
    TQDir parent(TQFileInfo(path).dirPath(true));
    return parent.mkdir(TQFileInfo(path).fileName());
}

static bool writeFile(const TQString &path, const TQString &contents)
{
    TQFile file(path);
    if (!file.open(IO_WriteOnly))
        return false;
    TQTextStream stream(&file);
    stream << contents;
    file.close();
    return true;
}

static void clearDirectory(const TQString &path)
{
    TQDir dir(path);
    if (!dir.exists())
        return;
    TQStringList entries = dir.entryList(TQDir::Files | TQDir::Hidden);
    for (TQStringList::ConstIterator it = entries.begin(); it != entries.end(); ++it)
        TQFile::remove(path + "/" + *it);
}

static TQString descriptor(const TQString &exec, const TQString &mimeTypes,
                          const TQString &tryExec = TQString::null,
                          const TQString &group = "[Thumbnailer Entry]\n")
{
    TQString result = group;
    if (!exec.isNull())
        result += "Exec=" + exec + "\n";
    if (!mimeTypes.isNull())
        result += "MimeType=" + mimeTypes + "\n";
    if (!tryExec.isNull())
        result += "TryExec=" + tryExec + "\n";
    return result;
}

static void removeTree(const TQString &path)
{
    TQDir dir(path);
    if (!dir.exists())
        return;
    TQStringList entries = dir.entryList(TQDir::Dirs | TQDir::Files | TQDir::Hidden);
    for (TQStringList::ConstIterator it = entries.begin(); it != entries.end(); ++it)
    {
        if (*it == "." || *it == "..")
            continue;
        TQString child = path + "/" + *it;
        if (TQFileInfo(child).isDir() && !TQFileInfo(child).isSymLink())
            removeTree(child);
        else
            TQFile::remove(child);
    }
    dir.rmdir(path);
}

int main()
{
    TDEInstance instance("externalthumbnailertest");
    char tempTemplate[] = "/tmp/tde-thumbnailer-test-XXXXXX";
    char *temp = mkdtemp(tempTemplate);
    if (!temp)
    {
        perror("mkdtemp");
        return 1;
    }

    TQString root = TQString::fromLocal8Bit(temp) + "/fixture with spaces";
    TQString home = root + "/home";
    TQString userData = root + "/user data";
    TQString systemOne = root + "/system one";
    TQString systemTwo = root + "/system two";
    TQString userThumbs = userData + "/thumbnailers";
    TQString systemOneThumbs = systemOne + "/thumbnailers";
    TQString systemTwoThumbs = systemTwo + "/thumbnailers";
    TQString bin = root + "/bin";

    makeDir(root);
    makeDir(home);
    makeDir(userData);
    makeDir(systemOne);
    makeDir(systemTwo);
    makeDir(userThumbs);
    makeDir(systemOneThumbs);
    makeDir(systemTwoThumbs);
    makeDir(bin);

    setenv("HOME", home.local8Bit(), 1);
    setenv("XDG_DATA_HOME", userData.local8Bit(), 1);
    TQString systemPath = ":" + systemOne + "/:" + systemOne + ":" +
                         systemTwo + "::";
    setenv("XDG_DATA_DIRS", systemPath.local8Bit(), 1);

    TQStringList nativeMimeTypes = TDEIO::PreviewJob::supportedMimeTypes();
    check(TQString::fromLatin1(TDEIO::ExternalThumbnailer::providerIdentifier()) ==
          "externalthumbnailers", "stable external provider identifier");

    // Explicit XDG_DATA_HOME keeps the fixture isolated from HOME/.local/share.
    makeDir(home + "/.local");
    makeDir(home + "/.local/share");
    makeDir(home + "/.local/share/thumbnailers");
    writeFile(home + "/.local/share/thumbnailers/real-user.thumbnailer",
              descriptor("hidden", "application/x-real-user;"));

    writeFile(userThumbs + "/basic.thumbnailer",
              descriptor("fake-thumbnailer %i %o %s",
                         " application/x-example ; application/x-example; ;bad;image/foo;application/x-foo;"));
    TDEIO::ExternalThumbnailer selected;
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-example", selected),
          "basic descriptor found by exact MIME type");
    check(selected.path().endsWith("/basic.thumbnailer"),
          "basic descriptor has an absolute path containing spaces");
    check(selected.exec() == "fake-thumbnailer %i %o %s", "Exec is returned as a scalar");
    check(selected.mimeTypes().contains("application/x-example"), "MIME capability present");
    check(selected.mimeTypes().contains("image/foo") &&
          selected.mimeTypes().contains("application/x-foo"), "multiple MIME values parsed");
    check(selected.mimeTypes().count() == 3, "duplicate and malformed MIME fields excluded");
    check(!selected.path().isEmpty() && selected.path()[0] == '/', "descriptor path is absolute");
    check(!TDEIO::ExternalThumbnailer::supportedMimeTypes().contains("application/x-real-user"),
          "test does not discover the home directory thumbnailer");
    TQStringList available = TDEIO::PreviewJob::availablePlugins();
    check(available.contains(TDEIO::ExternalThumbnailer::providerIdentifier()),
          "available plugins includes external provider when descriptors exist");
    int providerCount = 0;
    for (TQStringList::ConstIterator it = available.begin(); it != available.end(); ++it)
        if (*it == TDEIO::ExternalThumbnailer::providerIdentifier())
            ++providerCount;
    check(providerCount == 1, "external provider is listed once");
    TQStringList previewMimeTypes = TDEIO::PreviewJob::supportedMimeTypes();
    check(previewMimeTypes.contains("application/x-example") &&
          previewMimeTypes.contains("image/foo") &&
          previewMimeTypes.contains("application/x-foo"),
          "PreviewJob reports external MIME capabilities");
    for (TQStringList::ConstIterator it = nativeMimeTypes.begin(); it != nativeMimeTypes.end(); ++it)
        check(previewMimeTypes.contains(*it), "native MIME capabilities remain available");
    int exampleMimeCount = 0;
    for (TQStringList::ConstIterator it = previewMimeTypes.begin();
         it != previewMimeTypes.end(); ++it)
        if (*it == "application/x-example")
            ++exampleMimeCount;
    check(exampleMimeCount == 1, "external MIME capability is not duplicated");
    writeFile(userThumbs + "/second.thumbnailer",
              descriptor("another-thumbnailer", "application/x-second;application/x-example;"));
    previewMimeTypes = TDEIO::PreviewJob::supportedMimeTypes();
    check(previewMimeTypes.contains("application/x-second"),
          "PreviewJob merges MIME capabilities from multiple descriptors");
    exampleMimeCount = 0;
    for (TQStringList::ConstIterator it = previewMimeTypes.begin();
         it != previewMimeTypes.end(); ++it)
        if (*it == "application/x-example")
            ++exampleMimeCount;
    check(exampleMimeCount == 1, "overlapping external MIME capability is not duplicated");

    clearDirectory(userThumbs);
    const char *malformedNames[] = { "missing-group", "missing-exec", "empty-exec",
                                     "missing-mime", "empty-mime", "invalid-mime" };
    writeFile(userThumbs + "/missing-group.thumbnailer",
              descriptor("x", "application/x-a;", TQString::null, "[Wrong Group]\n"));
    writeFile(userThumbs + "/missing-exec.thumbnailer",
              descriptor(TQString::null, "application/x-a;"));
    writeFile(userThumbs + "/empty-exec.thumbnailer",
              descriptor("   ", "application/x-a;"));
    writeFile(userThumbs + "/missing-mime.thumbnailer",
              descriptor("x", TQString::null));
    writeFile(userThumbs + "/empty-mime.thumbnailer",
              descriptor("x", " ; ; "));
    writeFile(userThumbs + "/invalid-mime.thumbnailer",
              descriptor("x", "bad;application//bad; ;"));
    check(TDEIO::ExternalThumbnailer::all().isEmpty(), "malformed descriptors are excluded");
    check(!TDEIO::PreviewJob::availablePlugins().contains(
              TDEIO::ExternalThumbnailer::providerIdentifier()),
          "available plugins omits external provider when no usable descriptor exists");
    for (unsigned int i = 0; i < sizeof(malformedNames) / sizeof(malformedNames[0]); ++i)
        check(!TDEIO::ExternalThumbnailer::findByPath(
                  userThumbs + "/" + malformedNames[i] + ".thumbnailer", selected),
              "malformed descriptor cannot be selected by path");

    clearDirectory(userThumbs);
    writeFile(userThumbs + "/no-tryexec.thumbnailer",
              descriptor("x", "application/x-no-tryexec;"));
    writeFile(userThumbs + "/empty-tryexec.thumbnailer",
              descriptor("x", "application/x-empty-tryexec;", TQString::fromLatin1("")));
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-no-tryexec", selected),
          "TryExec may be absent");
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-empty-tryexec", selected),
          "empty TryExec does not disable a descriptor");

    TQString fakeExecutable = bin + "/fake-thumbnailer";
    writeFile(fakeExecutable, "#!/bin/sh\nexit 0\n");
    chmod(fakeExecutable.local8Bit(), 0700);
    setenv("PATH", bin.local8Bit(), 1);
    writeFile(userThumbs + "/tryexec-found.thumbnailer",
              descriptor("x", "application/x-tryexec-found;", "fake-thumbnailer"));
    writeFile(userThumbs + "/tryexec-missing.thumbnailer",
              descriptor("x", "application/x-tryexec-missing;", "no-such-thumb-command-98731"));
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-tryexec-found", selected),
          "TryExec found on PATH is accepted");
    check(selected.tryExec() == "fake-thumbnailer", "TryExec retains the descriptor value");
    check(!TDEIO::ExternalThumbnailer::findForMimeType("application/x-tryexec-missing", selected),
          "unresolved TryExec does not contribute a MIME capability");
    check(!TDEIO::PreviewJob::supportedMimeTypes().contains("application/x-tryexec-missing"),
          "TryExec-invalid descriptor does not contribute PreviewJob capability");

    clearDirectory(userThumbs);
    clearDirectory(systemOneThumbs);
    clearDirectory(systemTwoThumbs);
    writeFile(systemOneThumbs + "/from-first.thumbnailer",
              descriptor("first-system", "application/x-system-order;"));
    writeFile(systemTwoThumbs + "/from-second.thumbnailer",
              descriptor("second-system", "application/x-system-order;"));
    writeFile(systemOneThumbs + "/system-order-a.thumbnailer",
              descriptor("system-first", "application/x-system-only-order;"));
    writeFile(systemTwoThumbs + "/system-order-b.thumbnailer",
              descriptor("system-second", "application/x-system-only-order;"));
    writeFile(userThumbs + "/user-provider.thumbnailer",
              descriptor("user", "application/x-system-order;"));
    writeFile(systemOneThumbs + "/a-sorted.thumbnailer",
              descriptor("sorted-first", "application/x-sort;"));
    writeFile(systemOneThumbs + "/z-sorted.thumbnailer",
              descriptor("sorted-last", "application/x-sort;"));
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-system-order", selected),
          "conflicting provider resolved");
    check(selected.exec() == "user", "user directory wins before system directories");
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-system-only-order", selected),
          "system-only conflicting provider resolved");
    check(selected.exec() == "system-first", "XDG_DATA_DIRS order is preserved");
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-sort", selected),
          "same-directory conflict resolved");
    check(selected.path().endsWith("/a-sorted.thumbnailer"),
          "filenames are processed in deterministic sorted order");

    clearDirectory(userThumbs);
    clearDirectory(systemOneThumbs);
    clearDirectory(systemTwoThumbs);
    writeFile(userThumbs + "/duplicate-name.thumbnailer",
              descriptor("user-name", "application/x-duplicate-name;"));
    writeFile(systemOneThumbs + "/duplicate-name.thumbnailer",
              descriptor("system-name", "application/x-duplicate-name;"));
    writeFile(systemOneThumbs + "/a-provider.thumbnailer",
              descriptor("first", "application/x-shared;application/x-a-only;"));
    writeFile(systemTwoThumbs + "/b-provider.thumbnailer",
              descriptor("second", "application/x-shared;application/x-b-only;"));
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-duplicate-name", selected),
          "same-basename descriptor found");
    check(selected.exec() == "user-name", "user basename masks system basename");
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-shared", selected),
          "duplicate MIME provider found");
    check(selected.exec() == "first", "first configured system directory wins MIME conflict");
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-b-only", selected),
          "later descriptor retains its non-conflicting MIME capabilities");
    check(selected.exec() == "second", "later descriptor remains usable for its unique MIME type");

    clearDirectory(userThumbs);
    TQString outside = root + "/outside.thumbnailer";
    writeFile(outside, descriptor("outside", "application/x-outside;"));
    symlink(outside.local8Bit(), (userThumbs + "/outside-link.thumbnailer").local8Bit());
    check(!TDEIO::ExternalThumbnailer::supportedMimeTypes().contains("application/x-outside"),
          "symlink to a descriptor outside the configured directory is rejected");

    clearDirectory(userThumbs);
    clearDirectory(systemOneThumbs);
    clearDirectory(systemTwoThumbs);
    writeFile(userThumbs + "/ignored.desktop", descriptor("x", "application/x-ignored;"));
    writeFile(userThumbs + "/ignored.txt", descriptor("x", "application/x-ignored-text;"));
    check(TDEIO::ExternalThumbnailer::all().isEmpty(), "unrelated extensions are ignored");

    clearDirectory(userThumbs);
    setenv("XDG_DATA_HOME", (root + "/missing user").local8Bit(), 1);
    setenv("XDG_DATA_DIRS", (root + "/missing system").local8Bit(), 1);
    check(TDEIO::ExternalThumbnailer::all().isEmpty(),
          "nonexistent thumbnailer directories are harmless");

    // Unset variables exercise the XDG defaults; HOME remains isolated above.
    unsetenv("XDG_DATA_HOME");
    unsetenv("XDG_DATA_DIRS");
    writeFile(home + "/.local/share/thumbnailers/default.thumbnailer",
              descriptor("x", "application/x-default-home;"));
    check(TDEIO::ExternalThumbnailer::findForMimeType("application/x-default-home", selected),
          "unset XDG_DATA_HOME defaults to HOME/.local/share");

    removeTree(TQString::fromLocal8Bit(temp));
    if (failures)
        fprintf(stderr, "%d external thumbnailer test(s) failed\n", failures);
    else
        fprintf(stdout, "External thumbnailer discovery tests passed\n");
    return failures ? 1 : 0;
}
