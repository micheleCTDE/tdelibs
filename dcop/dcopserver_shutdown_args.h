#ifndef DCOPSERVER_SHUTDOWN_ARGS_H
#define DCOPSERVER_SHUTDOWN_ARGS_H

#include <stddef.h>

int DCOPParseShutdownArgs(int argc, char **argv, int *dont_kill_dcop,
                          int *wait_for_exit, const char **authority);
int DCOPMakeNetidSelector(const char *network_id, char *selector,
                          size_t selector_size);

#endif
