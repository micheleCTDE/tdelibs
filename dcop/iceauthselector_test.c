#include <KDE-ICE/ICElib.h>
#include <KDE-ICE/ICEutil.h>

#include <errno.h>
#include <fcntl.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int failures;
static struct passwd testPasswd;
static char *testHome;
static int failGetpwuid;

struct passwd *getpwuid(uid_t uid)
{
    if (failGetpwuid)
        return NULL;
    testPasswd.pw_uid = uid;
    testPasswd.pw_dir = testHome;
    return &testPasswd;
}

static void check(int condition, const char *message)
{
    if (!condition)
    {
        fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

static int makeFile(const char *path, mode_t mode)
{
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, mode);
    if (fd < 0)
        return 0;
    if (fchmod(fd, mode) != 0)
    {
        close(fd);
        return 0;
    }
    close(fd);
    return 1;
}

int main(void)
{
    char baseTemplate[] = "/tmp/tde-iceauth-selector-XXXXXX";
    char *base = mkdtemp(baseTemplate);
    char runtime[4096], authority[4096], privateDir[4096], explicitFile[4096];
    char home[4096], homeAuthority[4096], unsafeFile[4096];
    char unsafeDir[4096], publicDir[4096], missingPublic[4096], linkFile[4096];
    char runtimeLink[4096], unsafeRuntime[4096], unsafeRuntimeAuth[4096];
    char unsafeAncestor[4096], unsafeAncestorRuntime[4096];
    char unsafeChild[4096], unsafeChildAuth[4096];
    char tmpFile[] = "/tmp/tde-iceauth-private-XXXXXX";
    char expected[4096], explicitOwned[4096];
    char *selected;
    int fd;

    if (!base)
    {
        perror("mkdtemp");
        return 1;
    }
    snprintf(runtime, sizeof(runtime), "%s/runtime", base);
    snprintf(authority, sizeof(authority), "%s/ICEauthority", runtime);
    snprintf(home, sizeof(home), "%s/home", base);
    snprintf(homeAuthority, sizeof(homeAuthority), "%s/.ICEauthority", home);
    snprintf(privateDir, sizeof(privateDir), "%s/private", base);
    snprintf(explicitFile, sizeof(explicitFile), "%s/ICEauthority", privateDir);
    snprintf(unsafeDir, sizeof(unsafeDir), "%s/group-writable", base);
    snprintf(unsafeFile, sizeof(unsafeFile), "%s/missing", unsafeDir);
    snprintf(publicDir, sizeof(publicDir), "%s/public", base);
    snprintf(missingPublic, sizeof(missingPublic), "/tmp/tde-iceauth-missing-%ld", (long)getpid());
    snprintf(linkFile, sizeof(linkFile), "%s/link", privateDir);
    snprintf(runtimeLink, sizeof(runtimeLink), "%s/runtime-link", base);
    snprintf(unsafeRuntime, sizeof(unsafeRuntime), "%s/unsafe-runtime", base);
    snprintf(unsafeRuntimeAuth, sizeof(unsafeRuntimeAuth), "%s/ICEauthority", unsafeRuntime);
    snprintf(unsafeAncestor, sizeof(unsafeAncestor), "%s/nonsticky-world-writable", base);
    snprintf(unsafeAncestorRuntime, sizeof(unsafeAncestorRuntime), "%s/runtime", unsafeAncestor);
    snprintf(unsafeChild, sizeof(unsafeChild), "%s/userdir", unsafeAncestor);
    snprintf(unsafeChildAuth, sizeof(unsafeChildAuth), "%s/ICEauthority", unsafeChild);

    check(mkdir(runtime, 0700) == 0, "create private runtime directory");
    check(mkdir(home, 0755) == 0, "create effective passwd home with mode 0755");
    testHome = home;
    check(mkdir(privateDir, 0755) == 0, "create 0755 explicit parent");
    check(mkdir(unsafeDir, 0775) == 0, "create group-writable parent");
    check(mkdir(publicDir, 0755) == 0, "create non-writable 0755 parent");
    check(mkdir(unsafeRuntime, 0700) == 0, "create alternate private runtime directory");
    check(mkdir(unsafeAncestor, 0777) == 0,
          "create deliberately world-writable non-sticky ancestor");
    check(chmod(unsafeAncestor, 0777) == 0,
          "ensure unsafe runtime ancestor is world-writable and non-sticky");
    check(mkdir(unsafeAncestorRuntime, 0700) == 0,
          "create EUID-owned private runtime below unsafe ancestor");
    check(mkdir(unsafeChild, 0755) == 0,
          "create owner-controlled child under unsafe ancestor");

    setenv("XDG_RUNTIME_DIR", runtime, 1);
    setenv("XDG_RUNTIME_DIR", "relative-runtime", 1);
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, homeAuthority),
          "READ rejects relative XDG_RUNTIME_DIR");
    selected = IceAuthFileNameForWrite();
    check(selected && !strcmp(selected, homeAuthority),
          "WRITE rejects relative XDG_RUNTIME_DIR");
    setenv("XDG_RUNTIME_DIR", runtime, 1);
    setenv("HOME", "/foreign/home", 1);
    unsetenv("ICEAUTHORITY");
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, authority),
          "READ selects a safe runtime authority before the file exists");
    selected = IceAuthFileNameForWrite();
    check(selected && !strcmp(selected, authority),
          "WRITE accepts a safe missing runtime authority below sticky /tmp");

    setenv("XDG_RUNTIME_DIR", unsafeAncestorRuntime, 1);
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, homeAuthority),
          "READ rejects a private runtime below a world-writable non-sticky ancestor");
    selected = IceAuthFileNameForWrite();
    check(selected && !strcmp(selected, homeAuthority),
          "WRITE uses the same safe passwd-home fallback for an unsafe runtime ancestor");
    setenv("XDG_RUNTIME_DIR", runtime, 1);

    check(symlink(runtime, runtimeLink) == 0, "create symlink runtime path");
    setenv("XDG_RUNTIME_DIR", runtimeLink, 1);
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, homeAuthority),
          "READ rejects a symlink XDG_RUNTIME_DIR");
    setenv("XDG_RUNTIME_DIR", publicDir, 1);
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, homeAuthority),
          "READ rejects a runtime directory whose mode is not 0700");
    setenv("XDG_RUNTIME_DIR", runtime, 1);

    check(makeFile(authority, 0600), "create runtime authority file");
    check(chmod(authority, 0644) == 0,
          "make runtime authority readable by group and other");
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, authority),
          "READ continues to select the safe runtime pathname");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE fails closed when unsafe data occupies the READ runtime pathname");
    check(chmod(authority, 0600) == 0, "restore private runtime authority mode");

    setenv("ICEAUTHORITY", "/etc/passwd", 1);
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, "/etc/passwd"),
          "READ preserves explicit cross-user authority unchanged");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE fails closed for a foreign explicit authority");

    setenv("ICEAUTHORITY", "relative-authority", 1);
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, "relative-authority"),
          "READ preserves a relative explicit ICEAUTHORITY for compatibility");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE fails closed for a relative explicit ICEAUTHORITY");

    setenv("ICEAUTHORITY", unsafeChildAuth, 1);
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE fails closed for an explicit authority below an unsafe ancestor");

    check(makeFile(explicitFile, 0600), "create private explicit authority");
    setenv("ICEAUTHORITY", explicitFile, 1);
    selected = IceAuthFileNameForWrite();
    check(selected && !strcmp(selected, explicitFile),
          "WRITE accepts an owned private explicit authority");

    check(symlink(authority, linkFile) == 0, "create explicit symlink");
    setenv("ICEAUTHORITY", linkFile, 1);
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE fails closed for a symlink explicit authority leaf");

    check(symlink(authority, unsafeRuntimeAuth) == 0,
          "create symlink at implicit runtime authority path");
    setenv("XDG_RUNTIME_DIR", unsafeRuntime, 1);
    unsetenv("ICEAUTHORITY");
    selected = IceAuthFileName();
    snprintf(expected, sizeof(expected), "%s/ICEauthority", unsafeRuntime);
    check(selected && !strcmp(selected, expected),
          "READ selects the runtime pathname even when its leaf is a symlink");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE rejects an unsafe existing implicit runtime authority");
    unlink(unsafeRuntimeAuth);
    setenv("XDG_RUNTIME_DIR", runtime, 1);

    fd = mkstemp(tmpFile);
    check(fd >= 0, "create existing private file in sticky /tmp");
    if (fd >= 0)
    {
        fchmod(fd, 0600);
        close(fd);
        setenv("ICEAUTHORITY", tmpFile, 1);
        selected = IceAuthFileNameForWrite();
        check(selected && !strcmp(selected, tmpFile),
              "WRITE accepts an owned private file in sticky /tmp");
        unlink(tmpFile);
    }

    setenv("ICEAUTHORITY", missingPublic, 1);
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE fails closed for a missing explicit target in sticky /tmp");

    snprintf(expected, sizeof(expected), "%s/missing", unsafeDir);
    setenv("ICEAUTHORITY", expected, 1);
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE fails closed for a missing explicit target in a group-writable parent");

    snprintf(explicitOwned, sizeof(explicitOwned), "%s/ICEauthority", publicDir);
    setenv("ICEAUTHORITY", explicitOwned, 1);
    check(makeFile(explicitOwned, 0600), "create owned explicit file under 0755 parent");
    selected = IceAuthFileNameForWrite();
    check(selected && !strcmp(selected, explicitOwned),
          "WRITE accepts an owned private file below a 0755 parent");

    unsetenv("ICEAUTHORITY");
    setenv("XDG_RUNTIME_DIR", "/", 1);
    setenv("HOME", "/foreign/home", 1);
    snprintf(expected, sizeof(expected), "%s/.ICEauthority", testHome);
    selected = IceAuthFileName();
    check(selected && !strcmp(selected, expected),
          "foreign or unsafe runtime falls back to passwd home, not HOME");
    selected = IceAuthFileNameForWrite();
    check(selected && !strcmp(selected, homeAuthority),
          "passwd-home fallback with owner-only write and mode 0755 is usable");

    check(chmod(home, 0775) == 0, "make passwd-home fallback group-writable");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL, "group-writable passwd-home fallback is rejected");
    check(chmod(home, 0755) == 0, "restore temporary passwd-home permissions");

    check(symlink(authority, homeAuthority) == 0,
          "create unsafe symlink at passwd-home authority path");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL,
          "WRITE rejects unsafe existing passwd-home authority without changing fallback");
    unlink(homeAuthority);

    testHome = "relative-home";
    setenv("XDG_RUNTIME_DIR", "/", 1);
    selected = IceAuthFileName();
    check(selected == NULL, "READ rejects a relative passwd-home fallback");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL, "WRITE rejects a relative passwd-home fallback");
    testHome = home;
    failGetpwuid = 1;
    selected = IceAuthFileName();
    check(selected == NULL, "READ returns NULL when effective passwd entry is unavailable");
    selected = IceAuthFileNameForWrite();
    check(selected == NULL, "WRITE returns NULL when effective passwd entry is unavailable");
    failGetpwuid = 0;

    unlink(unsafeFile);
    unlink(linkFile);
    unlink(runtimeLink);
    unlink(explicitFile);
    unlink(explicitOwned);
    unlink(authority);
    rmdir(home);
    rmdir(privateDir);
    rmdir(unsafeDir);
    rmdir(publicDir);
    rmdir(unsafeRuntime);
    rmdir(unsafeChild);
    rmdir(unsafeAncestorRuntime);
    rmdir(unsafeAncestor);
    rmdir(runtime);
    rmdir(base);
    return failures ? 1 : 0;
}
