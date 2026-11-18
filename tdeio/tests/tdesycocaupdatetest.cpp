#include <kservice.h>

#include <tdeapplication.h>

int main(int argc, char *argv[])
{
   TDEApplication k(argc,argv,"whatever",true,true); // KMessageBox needs TDEApp for makeStdCaption

   KService::rebuildKSycoca(nullptr);
   return 0;
}
