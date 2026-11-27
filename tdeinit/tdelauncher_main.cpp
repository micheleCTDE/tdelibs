/*
  This file is part of the KDE libraries
  Copyright (c) 1999 Waldo Bastian <bastian@kde.org>

  This library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Library General Public
  License version 2 as published by the Free Software Foundation.

  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  Library General Public License for more details.

  You should have received a copy of the GNU Library General Public License
  along with this library; see the file COPYING.LIB.  If not, write to
  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
  Boston, MA 02110-1301, USA.
*/

#include "config.h"

#include <unistd.h>
#include <fcntl.h>

#include "tdeapplication.h"
#include "tdelauncher.h"
#include "tdecmdlineargs.h"
#include "tdecrash.h"
#include "kdebug.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <signal.h>
#ifndef Q_OS_WIN
#include <new>
#include <sys/un.h>
#include <string.h>
#endif
#include <tqcstring.h>
#include <tdelocale.h>

#include "tdelauncher_cmds.h"

#ifndef Q_OS_WIN
static int signal_pipe[2] = { -1, -1 };
static TQSocketNotifier *signalNotifier = 0;
static struct sigaction previous_hup_action;
static struct sigaction previous_term_action;
static char emergency_socket_path[sizeof(((struct sockaddr_un *)0)->sun_path)];

static void termination_signal_handler(int sig_num)
{
   int saved_errno = errno;
   const unsigned char event = (unsigned char)sig_num;
   ssize_t result;
   do {
      result = write(signal_pipe[1], &event, sizeof(event));
   } while (result == -1 && errno == EINTR);

   errno = saved_errno;
}

static void fatal_signal_handler(int)
{
   // Initialization can fail before a safe event-loop notifier exists.
   // unlink() is async-signal-safe; preserve the normal cleanup of the
   // launcher's private socket without entering TQt or Xlib.
   if (emergency_socket_path[0])
      unlink(emergency_socket_path);
   _exit(255);
}

static bool createSignalPipe()
{
   if (pipe(signal_pipe) == -1)
      return false;

   for (int i = 0; i < 2; ++i) {
      int flags = fcntl(signal_pipe[i], F_GETFL);
      int descriptorFlags = fcntl(signal_pipe[i], F_GETFD);
      if (flags == -1 || descriptorFlags == -1
          || fcntl(signal_pipe[i], F_SETFL, flags | O_NONBLOCK) == -1
          || fcntl(signal_pipe[i], F_SETFD, descriptorFlags | FD_CLOEXEC) == -1) {
         close(signal_pipe[0]);
         close(signal_pipe[1]);
         signal_pipe[0] = signal_pipe[1] = -1;
         return false;
      }
   }
   return true;
}

static bool installTerminationHandlers()
{
   if (sigaction(SIGHUP, 0, &previous_hup_action) == -1
       || sigaction(SIGTERM, 0, &previous_term_action) == -1)
      return false;

   struct sigaction action = { 0 };
   sigemptyset(&action.sa_mask);
   sigaddset(&action.sa_mask, SIGHUP);
   sigaddset(&action.sa_mask, SIGTERM);
   action.sa_flags = SA_RESTART;
   action.sa_handler = termination_signal_handler;

   if (sigaction(SIGHUP, &action, 0) == -1)
      return false;
   if (sigaction(SIGTERM, &action, 0) == -1) {
      // Keep the pipe open even if restoring this disposition fails: a
      // handler already installed on SIGHUP must never write to a closed FD.
      sigaction(SIGHUP, &previous_hup_action, 0);
      return false;
   }
   return true;
}

static bool installImmediateExitHandlers()
{
   struct sigaction old_hup_action;
   struct sigaction old_term_action;
   if (sigaction(SIGHUP, 0, &old_hup_action) == -1
       || sigaction(SIGTERM, 0, &old_term_action) == -1)
      return false;

   struct sigaction action = { 0 };
   sigemptyset(&action.sa_mask);
   sigaddset(&action.sa_mask, SIGHUP);
   sigaddset(&action.sa_mask, SIGTERM);
   action.sa_handler = fatal_signal_handler;
   if (sigaction(SIGHUP, &action, 0) == -1)
      return false;
   if (sigaction(SIGTERM, &action, 0) == -1) {
      // A failed rollback is still safe: both the fallback handler and any
      // remaining self-pipe handler use only async-signal-safe operations.
      sigaction(SIGHUP, &old_hup_action, 0);
      return false;
   }
   return true;
}

void TDELauncher::slotTerminationSignal()
{
   char events[64];
   ssize_t bytesRead;
   int receivedSignal = 0;
   do {
      bytesRead = read(signal_pipe[0], events, sizeof(events));
      if (bytesRead > 0 && !receivedSignal)
         receivedSignal = (unsigned char)events[0];
   } while (bytesRead > 0 || (bytesRead == -1 && errno == EINTR));

   struct sigaction action = { 0 };
   sigemptyset(&action.sa_mask);
   sigaddset(&action.sa_mask, SIGHUP);
   sigaddset(&action.sa_mask, SIGTERM);
   action.sa_handler = SIG_IGN;
   sigaction(SIGHUP, &action, 0);
   sigaction(SIGTERM, &action, 0);
   fprintf(stderr, "[tdelauncher] Exiting on signal %d\n", receivedSignal);
   destruct(255);
}
#else
static void sig_handler(int sig_num)
{
   // No recursion
   signal( SIGHUP, SIG_IGN);
   signal( SIGTERM, SIG_IGN);
   fprintf(stderr, "[tdelauncher] Exiting on signal %d\n", sig_num);
   TDELauncher::destruct(255);
}
#endif

static TDECmdLineOptions options[] =
{
  { "new-startup", "Internal", nullptr },
  TDECmdLineLastOption
};

extern "C" TDE_EXPORT int kdemain( int argc, char**argv )
{
   // Started via tdeinit.
   if (fcntl(LAUNCHER_FD, F_GETFD) == -1)
   {
      fprintf(stderr, "%s", i18n("[tdelauncher] This program is not supposed to be started manually.\n"
                                 "[tdelauncher] It is started automatically by tdeinit.\n").local8Bit().data());
      return 1;
   }

   TQCString cname = TDEApplication::launcher();
   char *name = cname.data();
   TDECmdLineArgs::init(argc, argv, name, "TDELauncher", "A service launcher.",
                       "v1.0");

   TDELauncher::addCmdLineOptions();
   TDECmdLineArgs::addCmdLineOptions( options );

   // WABA: Make sure not to enable session management.
   putenv(strdup("SESSION_MANAGER="));

   // Allow the locale to initialize properly
   TDELocale::setMainCatalogue("tdelibs");

   TDECmdLineArgs *args = TDECmdLineArgs::parsedArgs();

   int maxTry = 3;
   while(true)
   {
      TQCString dcopName = TDEApplication::dcopClient()->registerAs(name, false);
      if (dcopName.isEmpty())
      {
         kdWarning() << "[tdelauncher] DCOP communication problem!" << endl;
         return 1;
      }
      if (dcopName == cname)
         break; // Good!

      if (--maxTry == 0)
      {
         kdWarning() << "[tdelauncher] Another instance of tdelauncher is already running!" << endl;
         return 1;
      }
      
      // Wait a bit...
      kdWarning() << "[tdelauncher] Waiting for already running tdelauncher to exit." << endl;
      sleep(1);

      // Try again...
   }
   
   TDELauncher *launcher = new TDELauncher(LAUNCHER_FD, args->isSet("new-startup"));
   launcher->dcopClient()->setDefaultObject( name );
   launcher->dcopClient()->setDaemonMode( true );

#ifdef Q_OS_WIN
   TDECrash::setEmergencySaveFunction(sig_handler);
#else
   TQCString encodedPoolSocketName = launcher->encodedPoolSocketName();
   if (!encodedPoolSocketName.isEmpty()
       && encodedPoolSocketName.length() < (int)sizeof(emergency_socket_path))
      memcpy(emergency_socket_path, encodedPoolSocketName.data(), encodedPoolSocketName.length() + 1);
   TDECrash::setEmergencySaveFunction(fatal_signal_handler);
#endif
   signal( SIGPIPE, SIG_IGN);

#ifdef Q_OS_WIN
   signal( SIGHUP, sig_handler);
   signal( SIGTERM, sig_handler);
#else
   if (createSignalPipe()) {
      signalNotifier = new (std::nothrow) TQSocketNotifier(signal_pipe[0], TQSocketNotifier::Read, launcher);
      if (!signalNotifier || !TQObject::connect(signalNotifier, TQ_SIGNAL(activated(int)), launcher, TQ_SLOT(slotTerminationSignal()))) {
         delete signalNotifier;
         signalNotifier = 0;
         close(signal_pipe[0]);
         close(signal_pipe[1]);
         signal_pipe[0] = signal_pipe[1] = -1;
      }
   }
   if (signal_pipe[0] != -1 && !installTerminationHandlers()) {
      fprintf(stderr, "[tdelauncher] Cannot install signal notification handlers; using immediate exit.\n");
      installImmediateExitHandlers();
   }
   else if (signal_pipe[0] == -1) {
      fprintf(stderr, "[tdelauncher] Cannot initialize signal notification; using immediate exit.\n");
      installImmediateExitHandlers();
   }
#endif

   launcher->exec();
   // On POSIX, kdemain() is called in a dedicated tdeinit child, which exits
   // immediately after this function returns. Keep the pipe open until then:
   // changing a handler disposition does not wait for an in-flight handler.
   return 0;
}

