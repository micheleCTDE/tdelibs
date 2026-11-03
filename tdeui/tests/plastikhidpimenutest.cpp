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
#include <tqcursor.h>
#include <tqevent.h>
#include <tqpixmap.h>
#include <tqimage.h>
#include <tdeinstance.h>

#include <stdio.h>
#include <stdlib.h>

static bool save(const char *directory, const char *name, const TQPixmap &image)
{
    return !directory || !*directory || image.save(
        TQString::fromLatin1("%1/%2.png").arg(directory).arg(name), "PNG");
}

int main(int argc, char **argv)
{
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
    menu.insertSeparator();
    const int checkedId = menu.insertItem("Checked item");
    menu.setItemChecked(checkedId, true);
    TQPopupMenu submenu;
    submenu.insertItem("Submenu child");
    const int submenuId = menu.insertItem("Submenu", &submenu);
    menu.show();
    app.processEvents();

    const int plainIndex = 0;
    const int separatorIndex = 1;
    const int checkedIndex = 2;
    const int submenuIndex = 3;
    const TQRect plain = menu.itemGeometry(plainIndex);
    const TQRect separator = menu.itemGeometry(separatorIndex);
    const TQRect checked = menu.itemGeometry(checkedIndex);
    const TQRect sub = menu.itemGeometry(submenuIndex);
    const int minimumTextHeight = TQApplication::scaleUiDimension(18);
    const int expectedMinimum = TQMAX(minimumTextHeight,
        menu.fontMetrics().height() + TQApplication::scaleUiDimension(4));
    if (plain.height() < expectedMinimum || checked.height() < expectedMinimum ||
        sub.height() < expectedMinimum || separator.height() < TQApplication::scaleUiDimension(2) ||
        plain.bottom() >= separator.top() || separator.bottom() >= checked.top() ||
        checked.bottom() >= sub.top() ||
        menu.idAt(plain.center()) != plainId ||
        menu.idAt(checked.center()) != checkedId ||
        menu.idAt(sub.center()) != submenuId) {
        fprintf(stderr, "Plastik popup item geometry invalid: plain=%dx%d sep=%dx%d checked=%dx%d sub=%dx%d minimum=%d\n",
                plain.width(), plain.height(), separator.width(), separator.height(),
                checked.width(), checked.height(), sub.width(), sub.height(), expectedMinimum);
        return 3;
    }

    const char *capture = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normal = TQPixmap::grabWidget(&menu);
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
    printf("Plastik popup items plain=%dx%d separator=%dx%d checked=%dx%d submenu=%dx%d active=captured rtl=passed click=passed\n",
           plain.width(), plain.height(), separator.width(), separator.height(),
           checked.width(), checked.height(), sub.width(), sub.height());
    return 0;
}
