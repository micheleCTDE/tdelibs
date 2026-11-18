#ifndef __KCOLORTEST_H
#define __KCOLORTEST_H

#include <tqwidget.h>
#include <tqimage.h>
#include <kpixmap.h>

class KColorWidget : public TQWidget
{
public:
    KColorWidget(TQWidget *parent=nullptr, const char *name=nullptr);
    void doIntensityLoop();
protected:
    void paintEvent(TQPaintEvent *ev);
private:
    TQImage image, original;
    KPixmap pixmap;

};

#endif
