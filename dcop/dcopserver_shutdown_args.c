#include "dcopserver_shutdown_args.h"

#include <stdio.h>
#include <string.h>

int DCOPParseShutdownArgs(int argc, char **argv, int *dont_kill_dcop,
                          int *wait_for_exit, const char **authority)
{
   int i;
   int mode_seen = 0;
   int authority_seen = 0;

   *dont_kill_dcop = 0;
   *wait_for_exit = 0;
   *authority = NULL;

   for (i = 1; i < argc; ++i)
   {
      if (!strcmp(argv[i], "--nokill"))
      {
         if (mode_seen)
            return -1;
         mode_seen = 1;
         *dont_kill_dcop = 1;
         *wait_for_exit = 0;
      }
      else if (!strcmp(argv[i], "--wait"))
      {
         if (mode_seen)
            return -1;
         mode_seen = 1;
         *dont_kill_dcop = 0;
         *wait_for_exit = 1;
      }
      else if (!strcmp(argv[i], "--kill"))
      {
         if (mode_seen)
            return -1;
         mode_seen = 1;
         *dont_kill_dcop = 0;
         *wait_for_exit = 0;
      }
      else if (!strcmp(argv[i], "--authority"))
      {
         if (authority_seen || i + 1 >= argc)
            return -1;
         authority_seen = 1;
         *authority = argv[++i];
         if (!(*authority)[0])
            return -1;
      }
      else
         return -1;
   }
   return 0;
}

int DCOPMakeNetidSelector(const char *network_id, char *selector,
                          size_t selector_size)
{
   int length;
   if (!network_id || !network_id[0] || !selector || !selector_size)
      return -1;
   length = snprintf(selector, selector_size, "netid=%s", network_id);
   if (length < 0 || (size_t) length >= selector_size)
      return -1;
   return length;
}
