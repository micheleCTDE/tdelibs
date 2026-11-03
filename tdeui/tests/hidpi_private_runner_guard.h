/* Copyright (C) 2026 Trinity Desktop Project */
#ifndef TDE_HIDPI_PRIVATE_RUNNER_GUARD_H
#define TDE_HIDPI_PRIVATE_RUNNER_GUARD_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline int tdeHidpiPrivateRunnerPathIsWithin(const char *path, const char *root)
{
    const size_t rootLength = strlen(root);
    return path && strncmp(path, root, rootLength) == 0 &&
           path[rootLength] == '/' && path[rootLength + 1] != '\0';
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
           strstr(proof, authority) && strstr(proof, sessionRoot);
}
#endif
