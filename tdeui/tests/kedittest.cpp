#include <tdeapplication.h>
#include <keditcl.h>
#include <tqpopupmenu.h>

int main( int argc, char **argv )
{
  TDEApplication app( argc, argv, "kedittest" );
  KEdit *edit = new KEdit( nullptr );
  TQPopupMenu *pop = new TQPopupMenu( nullptr );
  pop->insertItem( "Popupmenu item" );
  edit->installRBPopup( pop );
  edit->show();
  return app.exec();
}
