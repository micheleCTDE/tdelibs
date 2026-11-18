#include <tdeapplication.h>
#include <tdeio/defaultprogress.h>
#include <kurl.h>
#include <kdebug.h>

using namespace TDEIO;

int main(int argc, char **argv)
{
    TDEApplication app(argc, argv, "kdefaultprogresstest",true,true);

    DefaultProgress* dlg = new DefaultProgress();
    KURL src("http://this.host.doesn't.exist/this/dir/neither/andthisfileneither");
    KURL dest("file:/tmp/dest");
    dlg->slotCopying( nullptr, src, dest );
    dlg->slotTotalSize( nullptr, 12000 );
    dlg->slotTotalFiles( nullptr, 12 );
    dlg->slotTotalDirs( nullptr, 1 );

    dlg->slotSpeed( nullptr, 55 );
    dlg->slotInfoMessage( nullptr, TQString::fromLatin1( "Starting..." ) );

    int files = 0;
    for ( int size = 0 ; size < 12000 ; size += 1 )
    {
        dlg->slotProcessedSize( nullptr, size );
        dlg->slotPercent( nullptr, 100 * size / 12000 );
        if ( size % 1000 == 0 )
        {
            dlg->slotProcessedFiles( nullptr, ++files );
        }
        tdeApp->processEvents();
    }
    dlg->slotInfoMessage( nullptr, TQString::fromLatin1( "Done." ) );

    delete dlg;
    return 0;
}

