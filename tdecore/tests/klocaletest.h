// $Id$

#ifndef KLOCALETEST_H
#define KLOCALETEST_H

#include <tqwidget.h>

class TQLabel;

/** test: a small test program for TDELocale
    */
class Test : public TQWidget
{
  TQ_OBJECT
  
public:
  /**@name methods */
  //@{
  /** Constructor  
	*/
  Test( TQWidget *parent=nullptr, const char *name=nullptr );
  /** Destructor
	*/
  ~Test();

private:
  TQString showLocale(TQString cat);
  void createFields();

  TQLabel *label;
};
#endif // TEST_H
