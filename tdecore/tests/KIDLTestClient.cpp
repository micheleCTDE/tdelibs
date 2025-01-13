#include <tdeapplication.h>
#include <dcopclient.h>

#include "KIDLTest_stub.h"

int main( int argc, char** argv )
{
    TDEApplication app( argc, argv, "KIDLTestClient", false /* No GUI */ );

    tdeApp->dcopClient()->attach();
    // tdeApp->dcopClient()->registerAs( "kidlclienttest" );

    KIDLTest_stub* t = new KIDLTest_stub( "kidlservertest", "Hello" );

    TQString ret = t->hello("Torben");
    tqDebug("Server says: %s", ret.latin1() );
}
