#ifndef DCOP_ICEAUTHRUNNER_H
#define DCOP_ICEAUTHRUNNER_H

#ifdef __cplusplus
extern "C" {
#endif

int DCOPRunShutdownCommand(const char *program, const char *option,
                           const char *authority);
int DCOPRunIceAuth(const char *iceauth, const char *authority,
                   const char *command, const char *argument);

#ifdef __cplusplus
}
#endif

#endif
