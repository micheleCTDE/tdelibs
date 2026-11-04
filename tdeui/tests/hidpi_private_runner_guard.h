/* Copyright (C) 2026 Trinity Desktop Project */
#ifndef TDE_HIDPI_PRIVATE_RUNNER_GUARD_H
#define TDE_HIDPI_PRIVATE_RUNNER_GUARD_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static inline int tdeHidpiPrivateRunnerPathIsWithin(const char *path, const char *root)
{
    const size_t rootLength = strlen(root);
    return path && strncmp(path, root, rootLength) == 0 &&
           path[rootLength] == '/' && path[rootLength + 1] != '\0';
}

static inline int tdeHidpiPrivateExpectedStylePluginIsMapped()
{
    const char *expected = getenv("TDE_HIDPI_EXPECT_STYLE_PLUGIN");
    const char *pluginRoot = getenv("TDE_HIDPI_STYLE_PLUGIN_PATH");
    char expectedReal[PATH_MAX];
    char line[8192];
    FILE *maps;
    if (!pluginRoot || !*pluginRoot)
        return expected == NULL || !*expected;
    if (!expected || !*expected || !realpath(expected, expectedReal))
        return 0;
    maps = fopen("/proc/self/maps", "r");
    if (!maps) return 0;
    while (fgets(line, sizeof(line), maps)) {
        char *mapped = strchr(line, '/');
        char *newline;
        char mappedReal[PATH_MAX];
        if (!mapped) continue;
        newline = strchr(mapped, '\n');
        if (newline) *newline = '\0';
        newline = strstr(mapped, " (deleted)");
        if (newline) *newline = '\0';
        if (realpath(mapped, mappedReal) && strcmp(mappedReal, expectedReal) == 0) {
            fclose(maps);
            return 1;
        }
    }
    fclose(maps);
    return 0;
}

static inline int tdeHidpiPrivateRuntimeLibrariesAreExpected()
{
    const char *sonames[] = {"libtqt-mt.so.3", "libtdecore.so.14", "libtdeui.so.14"};
    const char *libraryPath = getenv("LD_LIBRARY_PATH");
    int index;
    if (!libraryPath || !*libraryPath) return 0;
    for (index = 0; index < 3; ++index) {
        char *copy = strdup(libraryPath);
        char *save = NULL;
        char *directory;
        char expected[PATH_MAX];
        int expectedFound = 0;
        int mappedFound = 0;
        FILE *maps;
        char line[8192];
        if (!copy) return 0;
        for (directory = strtok_r(copy, ":", &save); directory;
             directory = strtok_r(NULL, ":", &save)) {
            char candidate[PATH_MAX];
            if (!directory[0] || directory[0] != '/') { free(copy); return 0; }
            if (snprintf(candidate, sizeof(candidate), "%s/%s", directory,
                         sonames[index]) >= (int)sizeof(candidate)) continue;
            if (realpath(candidate, expected)) { expectedFound = 1; break; }
        }
        free(copy);
        maps = fopen("/proc/self/maps", "r");
        if (!maps) return 0;
        while (fgets(line, sizeof(line), maps)) {
            char permissions[5] = {0};
            char *mapped = strchr(line, '/');
            char *base;
            char *newline;
            char actual[PATH_MAX];
            if (!mapped || sscanf(line, "%*s %4s", permissions) != 1 ||
                !strchr(permissions, 'x')) continue;
            base = strrchr(mapped, '/');
            base = base ? base + 1 : mapped;
            if (strncmp(base, sonames[index], strlen(sonames[index])) != 0 ||
                (base[strlen(sonames[index])] != '\0' &&
                 base[strlen(sonames[index])] != '.')) continue;
            newline = strchr(mapped, '\n');
            if (newline) *newline = '\0';
            newline = strstr(mapped, " (deleted)");
            if (newline) *newline = '\0';
            mappedFound = 1;
            if (!expectedFound || !realpath(mapped, actual) || strcmp(actual, expected) != 0) {
                fclose(maps);
                return 0;
            }
        }
        fclose(maps);
        if (index == 0 && (!expectedFound || !mappedFound)) return 0;
        if (mappedFound && !expectedFound) return 0;
    }
    return 1;
}

static inline int tdeHidpiPrivateRunnerIsActive()
{
    const char *required = getenv("TDE_HIDPI_ISOLATION_REQUIRED");
    const char *token = getenv("TDE_HIDPI_ISOLATION_TOKEN");
    const char *proofPath = getenv("TDE_HIDPI_ISOLATION_PROOF");
    const char *display = getenv("DISPLAY");
    const char *authority = getenv("XAUTHORITY");
    const char *sessionRoot = getenv("TDE_HIDPI_SESSION_ROOT");
    const char *home = getenv("HOME");
    const char *tdehome = getenv("TDEHOME");
    const char *tdetmp = getenv("TDETMP");
    const char *tdevartmp = getenv("TDEVARTMP");
    const char *runtime = getenv("XDG_RUNTIME_DIR");
    const char *xdgConfigHome = getenv("XDG_CONFIG_HOME");
    const char *xdgCacheHome = getenv("XDG_CACHE_HOME");
    const char *xdgDataHome = getenv("XDG_DATA_HOME");
    const char *dbus = getenv("DBUS_SESSION_BUS_ADDRESS");
    char proof[4096];
    FILE *file;
    size_t count;
    if (!required || strcmp(required, "1") || !token || !*token ||
        !proofPath || !display || !authority || !sessionRoot || !home ||
        !tdehome || !tdetmp || !tdevartmp || !runtime || !xdgConfigHome ||
        !xdgCacheHome || !xdgDataHome || !dbus || !*dbus || getenv("SESSION_MANAGER") ||
        getenv("WAYLAND_DISPLAY") || (getenv("DCOPSERVER") && *getenv("DCOPSERVER")))
        return 0;
    if (!tdeHidpiPrivateRunnerPathIsWithin(home, sessionRoot) ||
        !tdeHidpiPrivateRunnerPathIsWithin(tdehome, sessionRoot) ||
        !tdeHidpiPrivateRunnerPathIsWithin(tdetmp, sessionRoot) ||
        !tdeHidpiPrivateRunnerPathIsWithin(tdevartmp, sessionRoot) ||
        !tdeHidpiPrivateRunnerPathIsWithin(runtime, sessionRoot) ||
        !tdeHidpiPrivateRunnerPathIsWithin(xdgConfigHome, sessionRoot) ||
        !tdeHidpiPrivateRunnerPathIsWithin(xdgCacheHome, sessionRoot) ||
        !tdeHidpiPrivateRunnerPathIsWithin(xdgDataHome, sessionRoot))
        return 0;
    file = fopen(proofPath, "rb");
    if (!file) return 0;
    count = fread(proof, 1, sizeof(proof) - 1, file);
    fclose(file);
    proof[count] = '\0';
    return strstr(proof, token) && strstr(proof, display) &&
           strstr(proof, authority) && strstr(proof, sessionRoot) &&
           tdeHidpiPrivateRuntimeLibrariesAreExpected();
}
#endif
