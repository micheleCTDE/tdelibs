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
#include <tqwidget.h>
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

static int pixelDifference(const TQPixmap &first, const TQPixmap &second)
{
    if (first.size() != second.size()) return -1;
    const TQImage a = first.convertToImage();
    const TQImage b = second.convertToImage();
    int changed = 0;
    for (int y = 0; y < a.height(); ++y)
        for (int x = 0; x < a.width(); ++x)
            if (a.pixel(x, y) != b.pixel(x, y)) ++changed;
    return changed;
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

class TestPopupMenu : public TQPopupMenu
{
public:
    TestPopupMenu(TQWidget *parent) : TQPopupMenu(parent) {}
    void sendKeyPress(TQKeyEvent *event) { keyPressEvent(event); }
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
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) return 2;
    app.setStyle(style);

    TQWidget owner;
    owner.resize(200, 100);
    owner.show();
    TestPopupMenu menu(&owner);
    TQWidget activationMarker;
    TQWidget plainActivationMarker;
    activationMarker.resize(10, 10);
    plainActivationMarker.resize(10, 10);
    menu.setCheckable(true);
    const int plainId = menu.insertItem("&Plain item");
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
    menu.connectItem(iconId, &activationMarker, TQ_SLOT(show()));
    menu.connectItem(plainId, &plainActivationMarker, TQ_SLOT(show()));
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

    // Keyboard navigation is exercised through TQPopupMenu's key handler;
    // the configured accelerator is verified as menu data and painted text.
    menu.hide();
    activationMarker.hide();
    plainActivationMarker.hide();
    menu.show();
    menu.setActiveItem(0);
    TQKeyEvent down(TQEvent::KeyPress, TQt::Key_Down, 0, TQt::NoButton);
    menu.sendKeyPress(&down);
    app.sendPostedEvents();
    app.processEvents();
    const TQPixmap keyboardActive = TQPixmap::grabWidget(&menu);
    if (keyboardActive.isNull() || pixelDifference(normal, keyboardActive) == 0 ||
        !save(capture, "menu-keyboard-active", keyboardActive)) {
        fprintf(stderr, "Plastik keyboard navigation did not paint an active row\n");
        return 11;
    }
    TQKeyEvent enter(TQEvent::KeyPress, TQt::Key_Return, '\r', TQt::NoButton, "\r");
    menu.sendKeyPress(&enter);
    app.sendPostedEvents();
    app.processEvents();
    if (!activationMarker.isVisible() || menu.isVisible()) {
        fprintf(stderr, "Plastik Down/Enter activation markers icon/plain=%d/%d visible=%d\n",
                activationMarker.isVisible(), plainActivationMarker.isVisible(), menu.isVisible());
        return 12;
    }

    plainActivationMarker.hide();
    menu.show();
    menu.setActiveItem(plainId);
    TQKeyEvent mnemonic(TQEvent::KeyPress, TQt::Key_P, 'p', TQt::NoButton, "p");
    menu.sendKeyPress(&mnemonic);
    app.sendPostedEvents();
    app.processEvents();
    if (!plainActivationMarker.isVisible() || menu.isVisible()) {
        fprintf(stderr, "Plastik P mnemonic did not activate its item\n");
        return 13;
    }

    menu.show();
    app.processEvents();
    const TQPixmap withAccelerator = TQPixmap::grabWidget(&menu);
    const TQSize withAcceleratorSize = menu.size();
    menu.setAccel(TQKeySequence(), iconId);
    app.sendPostedEvents();
    app.processEvents();
    const TQPixmap withoutAccelerator = TQPixmap::grabWidget(&menu);
    const TQSize withoutAcceleratorSize = menu.size();
    const bool acceleratorVisible = withAcceleratorSize != withoutAcceleratorSize ||
        (withAccelerator.size() == withoutAccelerator.size() &&
         pixelDifference(withAccelerator, withoutAccelerator) > 0);
    menu.setAccel(TQKeySequence(TQt::CTRL | TQt::Key_I), iconId);
    app.sendPostedEvents();
    app.processEvents();
    if (!acceleratorVisible || !save(capture, "menu-without-accelerator", withoutAccelerator)) {
        fprintf(stderr, "Plastik Ctrl+I label was not painted distinctly: with=%dx%d without=%dx%d\n",
                withAcceleratorSize.width(), withAcceleratorSize.height(),
                withoutAcceleratorSize.width(), withoutAcceleratorSize.height());
        return 14;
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
    printf("Plastik popup items plain=%dx%d icon=%dx%d separator=%dx%d checked=%dx%d submenu=%dx%d custom=%dx%d accel=label-rendered mnemonic=P keyboard=Down/Enter active=captured rtl=passed click=passed\n",
           plain.width(), plain.height(), icon.width(), icon.height(), separator.width(), separator.height(),
           checked.width(), checked.height(), sub.width(), sub.height(), custom.width(), custom.height());
    return 0;
}
