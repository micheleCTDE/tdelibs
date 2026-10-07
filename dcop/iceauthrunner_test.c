#include "iceauthrunner.h"
#include "dcopserver_shutdown_args.h"
#include <KDE-ICE/ICElib.h>
#include <KDE-ICE/ICEutil.h>

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int failures;

static void check(int condition, const char *message)
{
    if (!condition)
    {
        fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

static int makeScript(const char *path)
{
    static const char contents[] =
        "#!/bin/sh\n"
        "printf '%s\\n' --CALL-- \"$@\" >> \"$ICEAUTH_TEST_LOG\"\n"
        "exit \"${ICEAUTH_TEST_EXIT:-0}\"\n";
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0700);
    if (fd < 0)
        return 0;
    if (write(fd, contents, sizeof(contents) - 1) != (ssize_t)(sizeof(contents) - 1))
    {
        close(fd);
        return 0;
    }
    fchmod(fd, 0700);
    close(fd);
    return 1;
}

static int contains(const char *path, const char *needle)
{
    FILE *file = fopen(path, "r");
    char line[8192];
    int found = 0;
    if (!file)
        return 0;
    while (fgets(line, sizeof(line), file))
        if (strstr(line, needle)) found = 1;
    fclose(file);
    return found;
}

static int countLines(const char *path, const char *expected)
{
    FILE *file = fopen(path, "r");
    char line[8192];
    int count = 0;
    if (!file)
        return 0;
    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\r\n")] = '\0';
        if (!strcmp(line, expected))
            ++count;
    }
    fclose(file);
    return count;
}

static int containsSequence(const char *path, const char *sequence)
{
    char contents[32768];
    FILE *file = fopen(path, "r");
    size_t length;
    if (!file)
        return 0;
    length = fread(contents, 1, sizeof(contents) - 1, file);
    fclose(file);
    contents[length] = '\0';
    return strstr(contents, sequence) != NULL;
}

int main(void)
{
    char baseTemplate[] = "/tmp/tde-iceauth-runner-XXXXXX";
    char *base = mkdtemp(baseTemplate);
    char runtime[4096], runtime2[4096], fake[4096], log[4096];
    char specialRuntime[4096], expected[4096], *writePath;
    char expectedCleanup[8192];
    char *shutdownArgv[] = { "dcopserver_shutdown", "--nokill",
                             "--authority", "-authority path ' ;$()", NULL };
    char *emptyAuthorityArgv[] = { "dcopserver_shutdown", "--authority", "", NULL };
    char *mixedModeArgv[] = { "dcopserver_shutdown", "--nokill", "--wait", NULL };
    char *duplicateModeArgv[] = { "dcopserver_shutdown", "--kill", "--kill", NULL };
    char *duplicateAuthorityArgv[] = {
        "dcopserver_shutdown",
        "--authority", "/tmp/first",
        "--authority", "/tmp/second",
        NULL
    };
    const char *shutdownAuthority = NULL;
    char netidSelector[128];
    int dontKill, waitForExit;
    char *retained;

    if (!base)
    {
        perror("mkdtemp");
        return 1;
    }
    snprintf(runtime, sizeof(runtime), "%s/runtime", base);
    snprintf(runtime2, sizeof(runtime2), "%s/other-runtime", base);
    snprintf(fake, sizeof(fake), "%s/fake-iceauth", base);
    snprintf(log, sizeof(log), "%s/argv.log", base);
    snprintf(specialRuntime, sizeof(specialRuntime), "%s/runtime space ' ;$()", base);
    check(mkdir(runtime, 0700) == 0, "create runtime for writer selection");
    check(mkdir(runtime2, 0700) == 0, "create replacement runtime");
    check(mkdir(specialRuntime, 0700) == 0, "create runtime containing shell characters");
    check(makeScript(fake), "create fake iceauth executable");
    setenv("ICEAUTH_TEST_LOG", log, 1);

    setenv("XDG_RUNTIME_DIR", specialRuntime, 1);
    unsetenv("ICEAUTHORITY");
    writePath = IceAuthFileNameForWrite();
    check(writePath != NULL, "choose writer-safe runtime path");
    retained = writePath ? strdup(writePath) : NULL;
    snprintf(expected, sizeof(expected), "%s/ICEauthority", specialRuntime);
    check(retained && !strcmp(retained, expected),
          "writer retains the selected runtime authority path");
    check(IceAuthFileName() && !strcmp(IceAuthFileName(), expected),
          "READ and WRITE selectors agree before authority is retained");

    setenv("XDG_RUNTIME_DIR", runtime2, 1);
    setenv("ICEAUTHORITY", "/etc/group", 1);
    check(DCOPRunIceAuth(fake, retained, "source", "/tmp/add script ' ;$()") == 0,
          "run fake iceauth add through production argv runner");
    check(DCOPRunIceAuth(fake, retained, "remove", "netid=local/host:0") == 0,
          "run fake iceauth cleanup through production argv runner");
    check(contains(log, "-f\n"), "fake iceauth receives explicit -f option");
    check(contains(log, expected), "fake iceauth receives retained safe authority as one argument");
    check(countLines(log, expected) == 2,
          "live add and cleanup receive the identical retained authority argument");
    check(contains(log, "source\n") && contains(log, "remove\n"),
          "fake iceauth observes both add and cleanup operations");
    check(contains(log, "/tmp/add script ' ;$()"),
          "path containing spaces, quotes, and metacharacters remains one argument");

    check(DCOPRunShutdownCommand(fake, "--nokill", retained) == 0,
          "live shutdown command runner passes the retained authority");
    check(countLines(log, "--nokill") == 1
              && countLines(log, "--authority") == 1
              && countLines(log, expected) == 3,
          "live shutdown argv contains its option and exact retained authority");
    check(DCOPParseShutdownArgs(4, shutdownArgv, &dontKill, &waitForExit,
                                &shutdownAuthority) == 0,
          "shutdown parser accepts authority as the option's literal next argument");
    check(dontKill && !waitForExit
              && shutdownAuthority
              && !strcmp(shutdownAuthority, "-authority path ' ;$()"),
          "shutdown parser preserves paths starting with dash and shell characters");
    check(DCOPParseShutdownArgs(3, emptyAuthorityArgv, &dontKill, &waitForExit,
                                &shutdownAuthority) != 0,
          "shutdown parser rejects an explicitly empty authority");
    check(DCOPParseShutdownArgs(3, mixedModeArgv, &dontKill, &waitForExit,
                                &shutdownAuthority) != 0,
          "shutdown parser rejects conflicting modes");
    check(DCOPParseShutdownArgs(3, duplicateModeArgv, &dontKill, &waitForExit,
                                &shutdownAuthority) != 0,
          "shutdown parser rejects repeated modes");
    check(DCOPParseShutdownArgs(5, duplicateAuthorityArgv,
                                &dontKill, &waitForExit,
                                &shutdownAuthority) != 0,
          "shutdown parser rejects repeated authority options");
    check(DCOPRunShutdownCommand(fake, "--nokill", "") != 0,
          "shutdown runner rejects an explicitly empty authority");
    check(DCOPParseShutdownArgs(4, shutdownArgv, &dontKill, &waitForExit,
                                &shutdownAuthority) == 0,
          "reparse live authority for cleanup invocation test");
    check(DCOPMakeNetidSelector("local/host:0", netidSelector,
                                sizeof(netidSelector)) > 0
              && !strcmp(netidSelector, "netid=local/host:0"),
          "production cleanup formatter prefixes raw network IDs with netid=");
    check(DCOPRunIceAuth(fake, shutdownAuthority, "remove",
                         netidSelector) == 0,
          "parsed live authority reaches the production iceauth argv runner");
    snprintf(expectedCleanup, sizeof(expectedCleanup),
             "--CALL--\n-f\n%s\nremove\nnetid=local/host:0\n",
             shutdownAuthority);
    if (!(countLines(log, "-authority path ' ;$()") == 1
              && countLines(log, "netid=local/host:0") == 2
              && containsSequence(log, expectedCleanup)))
    {
        fprintf(stderr, "expected cleanup argv sequence:\n%s", expectedCleanup);
        check(0, "shutdown cleanup passes -f authority remove netid=raw-network-id in argv order");
    }

    setenv("ICEAUTH_TEST_EXIT", "7", 1);
    check(DCOPRunIceAuth(fake, shutdownAuthority, "remove",
                         netidSelector) == 7,
          "iceauth nonzero exit status is reported to cleanup caller");
    unsetenv("ICEAUTH_TEST_EXIT");

    unsetenv("ICEAUTHORITY");
    setenv("XDG_RUNTIME_DIR", runtime2, 1);
    writePath = IceAuthFileNameForWrite();
    check(writePath != NULL, "standalone cleanup can obtain the current write selector");
    if (writePath)
        check(DCOPRunIceAuth(fake, writePath, "remove", "netid=local/host:1") == 0,
              "standalone cleanup runner uses the current write selector");

    free(retained);
    unlink(fake);
    unlink(log);
    rmdir(specialRuntime);
    rmdir(runtime2);
    rmdir(runtime);
    rmdir(base);
    return failures ? 1 : 0;
}
