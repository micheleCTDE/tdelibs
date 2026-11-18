#include "ksqueezedtextlabel.h"
#include <tdeapplication.h>

int main( int argc, char **argv )
{
	TDEApplication app( argc, argv, "KSqueezedTextLabelTest" );

	KSqueezedTextLabel l( "This is a rather long string", nullptr);
	app.setMainWidget( &l );
	l.show();

	return app.exec();
}
