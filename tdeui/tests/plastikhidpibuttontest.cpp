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
#include <tqpushbutton.h>
#include <tqtoolbutton.h>
#include <tqtoolbar.h>
#include <tqmainwindow.h>
#include <tqwidget.h>
#include <tqevent.h>
#include <tqpixmap.h>
#include <tqimage.h>
#include <tdeinstance.h>

#include <stdio.h>
#include <stdlib.h>
#include "hidpi_private_runner_guard.h"

static int changedPixels(const TQPixmap &a, const TQPixmap &b)
{
    if (a.size() != b.size()) return -1;
    const TQImage ia = a.convertToImage();
    const TQImage ib = b.convertToImage();
    int changed = 0;
    for (int y = 0; y < ia.height(); ++y)
        for (int x = 0; x < ia.width(); ++x)
            if (ia.pixel(x, y) != ib.pixel(x, y)) ++changed;
    return changed;
}

static void click(TQApplication &app, TQWidget *widget)
{
    const TQPoint point = widget->rect().center();
    TQMouseEvent press(TQEvent::MouseButtonPress, point,
                       TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(widget, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point,
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(widget, &release);
    app.sendPostedEvents();
    app.processEvents();
}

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
    TDEInstance instance("plastikhidpibuttontest");
    TQStyle *style = TQStyleFactory::create("Plastik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) return 2;
    app.setStyle(style);

    TQMainWindow window;
    window.resize(240, 110);
    TQPushButton button("Plastik push button", &window);
    button.setToggleButton(true);
    button.setGeometry(8, 8, 220, 38);
    TQToolBar toolbar(&window);
    TQToolButton toolButton(&toolbar);
    toolButton.setTextLabel("Tool");
    toolButton.setToggleButton(true);
    toolButton.setGeometry(8, 56, 100, 38);
    window.show();
    app.processEvents();

    const int scale2 = TQApplication::scaleUiDimension(2);
    const int margin = style->pixelMetric(TQStyle::PM_ButtonMargin, &button);
    const TQSize content(80, 20);
    const TQSize pushSize = style->sizeFromContents(
        TQStyle::CT_PushButton, &button, content);
    const TQSize expectedPush(content.width() + 2 * scale2 +
                             TQApplication::scaleUiDimension(25),
                             content.height() + 2 * scale2 +
                             TQApplication::scaleUiDimension(5));
    const TQSize toolSize = style->sizeFromContents(
        TQStyle::CT_ToolButton, &toolButton, content);
    const int toolPadding = TQApplication::scaleUiDimension(4);
    if (margin != scale2 || pushSize != expectedPush ||
        toolSize != TQSize(content.width() + 2 * toolPadding,
                           content.height() + 2 * toolPadding)) {
        fprintf(stderr, "button geometry margin=%d push=%dx%d expected=%dx%d tool=%dx%d\n",
                margin, pushSize.width(), pushSize.height(), expectedPush.width(),
                expectedPush.height(), toolSize.width(), toolSize.height());
        return 3;
    }

    const char *capture = getenv("TDE_HIDPI_CAPTURE_DIR");
    TQPixmap normal = TQPixmap::grabWidget(&button);
    TQMouseEvent hover(TQEvent::MouseMove, button.rect().center(),
                      TQt::NoButton, TQt::NoButton);
    TQApplication::sendEvent(&button, &hover);
    app.processEvents();
    TQPixmap hovered = TQPixmap::grabWidget(&button);
    TQMouseEvent press(TQEvent::MouseButtonPress, button.rect().center(),
                       TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(&button, &press);
    app.processEvents();
    TQPixmap pressed = TQPixmap::grabWidget(&button);
    TQMouseEvent release(TQEvent::MouseButtonRelease, button.rect().center(),
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&button, &release);
    app.processEvents();
    if (!button.isOn()) {
        fprintf(stderr, "push button click did not toggle\n");
        return 4;
    }
    button.setEnabled(false);
    app.processEvents();
    TQPixmap disabled = TQPixmap::grabWidget(&button);
    if (normal.isNull() || hovered.isNull() || pressed.isNull() || disabled.isNull() ||
        changedPixels(normal, pressed) <= 0 || changedPixels(normal, disabled) <= 0) {
        fprintf(stderr, "push button state painting was empty or indistinguishable\n");
        return 5;
    }
    if (capture && *capture) {
        normal.save(TQString::fromLatin1("%1/push-normal.png").arg(capture), "PNG");
        hovered.save(TQString::fromLatin1("%1/push-hover.png").arg(capture), "PNG");
        pressed.save(TQString::fromLatin1("%1/push-pressed.png").arg(capture), "PNG");
        disabled.save(TQString::fromLatin1("%1/push-disabled.png").arg(capture), "PNG");
    }

    TQPixmap toolNormal = TQPixmap::grabWidget(&toolButton);
    click(app, &toolButton);
    if (!toolButton.isOn()) {
        fprintf(stderr, "tool button click did not toggle\n");
        return 6;
    }
    TQPixmap toolPressed = TQPixmap::grabWidget(&toolButton);
    if (toolNormal.isNull() || toolPressed.isNull() ||
        changedPixels(toolNormal, toolPressed) <= 0) {
        fprintf(stderr, "tool button pressed state did not paint distinctly\n");
        return 7;
    }
    if (capture && *capture) {
        toolNormal.save(TQString::fromLatin1("%1/tool-normal.png").arg(capture), "PNG");
        toolPressed.save(TQString::fromLatin1("%1/tool-pressed.png").arg(capture), "PNG");
    }
    printf("Plastik buttons margin=%d push=%dx%d tool=%dx%d click=passed paint=passed\n",
           margin, pushSize.width(), pushSize.height(), toolSize.width(), toolSize.height());
    return 0;
}
