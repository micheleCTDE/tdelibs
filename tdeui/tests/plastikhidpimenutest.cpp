/*
 * Copyright (c) 2026 Trinity Desktop Project
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <tqapplication.h>
#include <tqstylefactory.h>
#include <tqstyle.h>
#include <tqpopupmenu.h>
#include <tqmenudata.h>
#include <tqiconset.h>
#include <tqcursor.h>
#include <tqevent.h>
#include <tqpixmap.h>
#include <tqpainter.h>
#include <tqimage.h>
#include <tdeinstance.h>

#include <stdio.h>
#include <stdlib.h>
#include "hidpi_private_runner_guard.h"

static bool save(const char *directory, const char *name, const TQPixmap &image)
{
    return !directory || !*directory || image.save(
        TQString::fromLatin1("%1/%2.png").arg(directory).arg(name), "PNG");
}

class DemoCustomMenuItem : public TQCustomMenuItem
{
public:
    void paint(TQPainter *p, const TQColorGroup &, bool, bool, int x, int y, int, int)
    {
        p->fillRect(x + 3, y + 3, 9, 9, TQColor(0, 0, 255));
    }
    TQSize sizeHint() { return TQSize(92, 24); }
};

int main(int argc, char **argv)
{
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
    TQApplication app(argc, argv);
    const char *pluginPath = getenv("TDE_HIDPI_STYLE_PLUGIN_PATH");
    if (!pluginPath || !*pluginPath) return 1;
    TQApplication::addLibraryPath(pluginPath);
    TDEInstance instance("plastikhidpimenutest");
    TQStyle *style = TQStyleFactory::create("Plastik");
    if (!style) return 2;
    app.setStyle(style);

    TQPopupMenu menu;
    menu.setCheckable(true);
    const int plainId = menu.insertItem("Plain item");
    TQPixmap iconPixmap(16, 16);
    iconPixmap.fill(TQColor(255, 0, 0));
    const int iconId = menu.insertItem(TQIconSet(iconPixmap), "Icon item");
    menu.setAccel(TQKeySequence(TQt::CTRL | TQt::Key_I), iconId);
    menu.insertSeparator();
    const int checkedId = menu.insertItem("Checked item");
    menu.setItemChecked(checkedId, true);
    TQPopupMenu submenu;
    submenu.insertItem("Submenu child");
    const int submenuId = menu.insertItem("Submenu", &submenu);
    const int customId = menu.insertItem(new DemoCustomMenuItem);
    menu.show();
    app.processEvents();

    const int plainIndex = 0;
    const int iconIndex = 1;
    const int separatorIndex = 2;
    const int checkedIndex = 3;
    const int submenuIndex = 4;
    const int customIndex = 5;
    const TQRect plain = menu.itemGeometry(plainIndex);
    const TQRect icon = menu.itemGeometry(iconIndex);
    const TQRect separator = menu.itemGeometry(separatorIndex);
    const TQRect checked = menu.itemGeometry(checkedIndex);
    const TQRect sub = menu.itemGeometry(submenuIndex);
    const TQRect custom = menu.itemGeometry(customIndex);
    const int minimumTextHeight = TQApplication::scaleUiDimension(18);
    const int expectedMinimum = TQMAX(minimumTextHeight,
        menu.fontMetrics().height() + TQApplication::scaleUiDimension(4));
    if (plain.height() < expectedMinimum || checked.height() < expectedMinimum ||
        sub.height() < expectedMinimum || icon.height() < 16 ||
        custom.height() < 24 || separator.height() < TQApplication::scaleUiDimension(2) ||
        plain.bottom() >= icon.top() || icon.bottom() >= separator.top() ||
        separator.bottom() >= checked.top() || checked.bottom() >= sub.top() || sub.bottom() >= custom.top() ||
        !menu.rect().contains(icon.topLeft()) || !menu.rect().contains(icon.bottomRight()) ||
        menu.idAt(plain.center()) != plainId || menu.idAt(icon.center()) != iconId ||
        menu.idAt(checked.center()) != checkedId || menu.idAt(sub.center()) != submenuId ||
        menu.idAt(custom.center()) != customId ||
        menu.accel(iconId) != TQKeySequence(TQt::CTRL | TQt::Key_I)) {
        fprintf(stderr, "Plastik popup geometry/hit-test invalid: plain=%dx%d icon=%dx%d sep=%dx%d checked=%dx%d sub=%dx%d custom=%dx%d minimum=%d\n",
                plain.width(), plain.height(), icon.width(), icon.height(), separator.width(), separator.height(),
                checked.width(), checked.height(), sub.width(), sub.height(), custom.width(), custom.height(), expectedMinimum);
        return 3;
    }

    const char *capture = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normal = TQPixmap::grabWidget(&menu);
    const TQImage normalImage = normal.convertToImage();
    int redIconPixels = 0;
    for (int y = icon.top(); y <= icon.bottom(); ++y)
        for (int x = icon.left(); x <= icon.right(); ++x)
            if (normalImage.pixel(x, y) == TQColor(255, 0, 0).rgb()) ++redIconPixels;
    int blueCustomPixels = 0;
    for (int y = custom.top(); y <= custom.bottom(); ++y)
        for (int x = custom.left(); x <= custom.right(); ++x)
            if (normalImage.pixel(x, y) == TQColor(0, 0, 255).rgb()) ++blueCustomPixels;
    if (redIconPixels < 16 || blueCustomPixels < 20) {
        fprintf(stderr, "Plastik icon/custom paint clipped: icon=%d custom=%d\n", redIconPixels, blueCustomPixels);
        return 9;
    }
    TQCursor::setPos(menu.mapToGlobal(plain.center()));
    menu.setActiveItem(plainId);
    app.processEvents();
    const TQPixmap hovered = TQPixmap::grabWidget(&menu);
    if (normal.isNull() || hovered.isNull() ||
        !save(capture, "menu-normal", normal) || !save(capture, "menu-active", hovered)) {
        fprintf(stderr, "Plastik popup paint failed null=%d/%d capture=%s\n",
                normal.isNull(), hovered.isNull(),
                capture ? capture : "(null)");
        return 4;
    }

    TQApplication::setReverseLayout(true);
    menu.hide();
    menu.show();
    app.processEvents();
    const TQRect rtlPlain = menu.itemGeometry(plainIndex);
    if (menu.idAt(rtlPlain.center()) != plainId || rtlPlain.height() != plain.height()) {
        TQApplication::setReverseLayout(false);
        fprintf(stderr, "Plastik RTL popup item geometry/hit-test failed\n");
        return 5;
    }
    TQApplication::setReverseLayout(false);
    menu.hide();
    menu.show();
    app.processEvents();
    const TQPoint clickPoint = menu.itemGeometry(plainIndex).center();
    TQMouseEvent press(TQEvent::MouseButtonPress, clickPoint,
                       TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(&menu, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, clickPoint,
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&menu, &release);
    app.sendPostedEvents();
    app.processEvents();
    if (menu.isVisible()) {
        fprintf(stderr, "Plastik popup click did not activate/close the menu\n");
        return 6;
    }
    TQApplication::setReverseLayout(false);
    printf("Plastik popup items plain=%dx%d icon=%dx%d separator=%dx%d checked=%dx%d submenu=%dx%d custom=%dx%d accel=passed active=captured rtl=passed click=passed\n",
           plain.width(), plain.height(), icon.width(), icon.height(), separator.width(), separator.height(),
           checked.width(), checked.height(), sub.width(), sub.height(), custom.width(), custom.height());
    return 0;
}
