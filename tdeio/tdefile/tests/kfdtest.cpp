#include "kfdtest.h"

#include <tqstringlist.h>
#include <tdefiledialog.h>
#include <tdeapplication.h>
#include <tdemessagebox.h>
#include <tqtimer.h>

KFDTest::KFDTest( const TQString& startDir, TQObject *parent, const char *name )
    : TQObject( parent, name ),
      m_startDir( startDir )
{
    TQTimer::singleShot( 1000, this, TQ_SLOT( doit() ));
}

void KFDTest::doit()
{
    KFileDialog *dlg = new KFileDialog( m_startDir, TQString::null, nullptr,
                                        "file dialog", true );
    dlg->setMode( KFile::File);
    dlg->setOperationMode( KFileDialog::Saving );
    TQStringList filter;
    filter << "all/allfiles" << "text/plain";
    dlg->setMimeFilter( filter, "all/allfiles" );

    if ( dlg->exec() == KDialog::Accepted )
    {
        KMessageBox::information(nullptr, TQString::fromLatin1("You selected the file: %1").arg( dlg->selectedURL().prettyURL() ));
    }
    
//     tqApp->quit();
}

#include "kfdtest.moc"
