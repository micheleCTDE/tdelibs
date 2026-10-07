#include "iceauthrunner.h"

#include <errno.h>
#include <sys/types.h>
#ifndef _WIN32
#include <sys/wait.h>
#include <unistd.h>
#else
#include <process.h>
#endif

static int runCommand(const char *program, char *const arguments[])
{
    if (!program || !program[0])
        return -1;
#ifdef _WIN32
    return (int) _spawnvp(_P_WAIT, program, (const char * const *) arguments);
#else
    {
        pid_t pid = fork();
        int status;
        if (pid < 0)
            return -1;
        if (pid == 0)
        {
            execvp(program, arguments);
            _exit(127);
        }
        while (waitpid(pid, &status, 0) < 0)
        {
            if (errno != EINTR)
                return -1;
        }
        if (!WIFEXITED(status))
            return -1;
        return WEXITSTATUS(status);
    }
#endif
}

int DCOPRunShutdownCommand(const char *program, const char *option,
                           const char *authority)
{
    char *arguments[5];
    int i = 0;
    if (!program || !program[0] || !option || !option[0])
        return -1;
    arguments[i++] = (char *) program;
    arguments[i++] = (char *) option;
    if (authority && !authority[0])
        return -1;
    if (authority)
    {
        arguments[i++] = "--authority";
        arguments[i++] = (char *) authority;
    }
    arguments[i] = NULL;
    return runCommand(program, arguments);
}

int DCOPRunIceAuth(const char *iceauth, const char *authority,
                   const char *command, const char *argument)
{
    if (!iceauth || !iceauth[0] || !authority || !authority[0]
            || !command || !command[0] || !argument || !argument[0])
        return -1;
    {
        char *arguments[] = {
            (char *) iceauth, "-f", (char *) authority,
            (char *) command, (char *) argument, NULL
        };
        return runCommand(iceauth, arguments);
    }
}
