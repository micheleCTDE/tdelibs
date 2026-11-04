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
#include <tqtoolbutton.h>
#include <tqpopupmenu.h>
#include <tqwidget.h>
#include <tqevent.h>
#include <tqtimer.h>
#include <tqpixmap.h>
#include <tqimage.h>
#include <tdeinstance.h>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#include <string>
#include "hidpi_private_runner_guard.h"

static int changedPixels(const TQPixmap &a, const TQPixmap &b)
{
    if (a.size() != b.size()) return -1;
    const TQImage ai = a.convertToImage();
    const TQImage bi = b.convertToImage();
    int changed = 0;
    for (int y = 0; y < ai.height(); ++y)
        for (int x = 0; x < ai.width(); ++x)
            if (ai.pixel(x, y) != bi.pixel(x, y)) ++changed;
    return changed;
}

static bool save(const char *directory, const char *name, const TQPixmap &image)
{
    return !directory || !*directory || image.save(
        TQString::fromLatin1("%1/%2.png").arg(directory).arg(name), "PNG");
}

static bool loadedModuleContains(const char *path)
{
    std::ifstream maps("/proc/self/maps");
    std::string line;
    while (std::getline(maps, line))
        if (line.find(path) != std::string::npos && line.find("keramik.so") != std::string::npos)
            return true;
    return false;
}

static void click(TQApplication &app, TQWidget *widget, const TQPoint &point)
{
    TQMouseEvent press(TQEvent::MouseButtonPress, point,
                       TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(widget, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point,
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(widget, &release);
    app.sendPostedEvents();
    app.processEvents();
}

class TrackingPopup : public TQPopupMenu
{
public:
    TrackingPopup() : shown(false) {}
    bool shown;
protected:
    void showEvent(TQShowEvent *event)
    {
        shown = true;
        TQPopupMenu::showEvent(event);
    }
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
    TDEInstance instance("keramikhidpitoolbuttontest");
    TQStyle *style = TQStyleFactory::create("Keramik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) return 2;
    if (!loadedModuleContains(pluginPath)) {
        fprintf(stderr, "requested Keramik module path is not loaded: %s\n", pluginPath);
        return 8;
    }
    app.setStyle(style);

    TQWidget window;
    window.resize(TQApplication::scaleUiDimension(260), TQApplication::scaleUiDimension(150));
    TQToolButton button(&window);
    button.setTextLabel("Keramik tool button");
    button.setToggleButton(true);
    button.setAutoRaise(false);
    button.setGeometry(TQApplication::scaleUiDimension(12), TQApplication::scaleUiDimension(12),
                       TQApplication::scaleUiDimension(170), TQApplication::scaleUiDimension(42));
    window.show();
    app.processEvents();

    const TQSize content(48, 24);
    const TQSize hint = style->sizeFromContents(TQStyle::CT_ToolButton, &button, content);
    const TQSize expected(content.width() + TQApplication::scaleUiDimension(12),
                         content.height() + TQApplication::scaleUiDimension(10));
    const int menuIndicator = style->pixelMetric(TQStyle::PM_MenuButtonIndicator, &button);
    const int expectedMenuIndicator = TQApplication::scaleUiDimension(13);
    if (hint != expected || menuIndicator != expectedMenuIndicator) {
        fprintf(stderr, "Keramik toolbutton contents=%dx%d expected=%dx%d menuIndicator=%d expected=%d\n",
                hint.width(), hint.height(), expected.width(), expected.height(),
                menuIndicator, expectedMenuIndicator);
        return 3;
    }

    const char *capture = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normal = TQPixmap::grabWidget(&button);
    TQEvent enter(TQEvent::Enter);
    TQApplication::sendEvent(&button, &enter);
    app.processEvents();
    const TQPixmap hover = TQPixmap::grabWidget(&button);
    button.setDown(true);
    app.processEvents();
    const TQPixmap pressed = TQPixmap::grabWidget(&button);
    button.setDown(false);
    button.setFocus();
    app.processEvents();
    const TQPixmap focused = TQPixmap::grabWidget(&button);
    button.clearFocus();
    button.setEnabled(false);
    app.processEvents();
    const TQPixmap disabled = TQPixmap::grabWidget(&button);
    if (normal.isNull() || hover.isNull() || pressed.isNull() || focused.isNull() || disabled.isNull() ||
        changedPixels(normal, pressed) <= 0 || changedPixels(normal, disabled) <= 0 ||
        !save(capture, "toolbutton-normal", normal) ||
        !save(capture, "toolbutton-hover", hover) ||
        !save(capture, "toolbutton-pressed", pressed) ||
        !save(capture, "toolbutton-focus", focused) ||
        !save(capture, "toolbutton-disabled", disabled)) {
        fprintf(stderr, "Keramik toolbutton state paint/capture failed\n");
        return 4;
    }
    button.setEnabled(true);
    click(app, &button, button.rect().center());
    if (!button.isOn()) {
        fprintf(stderr, "Keramik toolbutton did not toggle from pointer input\n");
        return 5;
    }

    TrackingPopup popup;
    popup.insertItem("Tool popup item");
    button.setPopup(&popup);
    button.setPopupDelay(0);
    app.processEvents();
    const TQRect mainPart = style->querySubControlMetrics(
        TQStyle::CC_ToolButton, &button, TQStyle::SC_ToolButton);
    const TQRect menuPart = style->querySubControlMetrics(
        TQStyle::CC_ToolButton, &button, TQStyle::SC_ToolButtonMenu);
    if (mainPart.isEmpty() || menuPart.isEmpty() ||
        !button.rect().contains(mainPart.topLeft()) || !button.rect().contains(mainPart.bottomRight()) ||
        !button.rect().contains(menuPart.topLeft()) || !button.rect().contains(menuPart.bottomRight()) ||
        mainPart.intersects(menuPart)) {
        fprintf(stderr, "Keramik split toolbutton geometry/hit-test invalid main=%d,%d %dx%d menu=%d,%d %dx%d\n",
                mainPart.x(), mainPart.y(), mainPart.width(), mainPart.height(),
                menuPart.x(), menuPart.y(), menuPart.width(), menuPart.height());
        fprintf(stderr, "button=%dx%d popupDelay=%d\n", button.width(), button.height(), button.popupDelay());
        return 6;
    }
    TQTimer::singleShot(100, &popup, TQ_SLOT(hide()));
    click(app, &button, menuPart.center());
    if (!popup.shown) {
        fprintf(stderr, "Keramik split toolbutton arrow did not open popup\n");
        return 7;
    }
    popup.hide();
    printf("style=Keramik module=%s toolbutton hint=%dx%d main=%dx%d menu=%dx%d states=painted click=toggle popup=opened\n",
           pluginPath,
           hint.width(), hint.height(), mainPart.width(), mainPart.height(), menuPart.width(), menuPart.height());
    return 0;
}
