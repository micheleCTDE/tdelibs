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
#include <tqwidget.h>
#include <tqevent.h>
#include <tqpixmap.h>
#include <tqimage.h>
#include <tdeinstance.h>
#include <stdio.h>
#include <stdlib.h>
#include "hidpi_private_runner_guard.h"

static int changedPixels(const TQPixmap &first, const TQPixmap &second)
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

static bool saveCapture(const char *directory, const char *name,
                        const TQPixmap &pixmap)
{
    return !directory || !*directory ||
        pixmap.save(TQString::fromLatin1("%1/%2.png").arg(directory).arg(name), "PNG");
}

static void clickWidget(TQApplication &app, TQWidget *widget)
{
    const TQPoint point = widget->rect().center();
    TQMouseEvent press(TQEvent::MouseButtonPress, point, TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(widget, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point, TQt::LeftButton, TQt::NoButton);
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
    const char *stylePath = getenv("TDE_HIDPI_STYLE_PLUGIN_PATH");
    if (!stylePath || !*stylePath) return 1;
    TQApplication::addLibraryPath(stylePath);
    TDEInstance instance("keramikhidpipushbuttontest");
    TQStyle *style = TQStyleFactory::create("Keramik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) return 2;
    app.setStyle(style);

    TQWidget window;
    window.resize(TQApplication::scaleUiDimension(420),
                  TQApplication::scaleUiDimension(170));
    TQPushButton button("Keramik default button", &window);
    button.setDefault(true);
    button.setToggleButton(true);
    button.resize(TQApplication::scaleUiDimension(250),
                  TQApplication::scaleUiDimension(44));
    button.move(TQApplication::scaleUiDimension(12),
                TQApplication::scaleUiDimension(12));
    window.show();
    app.processEvents();

    const int expectedMargin = TQApplication::scaleUiDimension(4);
    const int expectedShiftV = TQApplication::scaleUiDimension(1);
    const int expectedFrame = TQApplication::scaleUiDimension(1);
    const int margin = style->pixelMetric(TQStyle::PM_ButtonMargin, &button);
    const int shiftH = style->pixelMetric(TQStyle::PM_ButtonShiftHorizontal, &button);
    const int shiftV = style->pixelMetric(TQStyle::PM_ButtonShiftVertical, &button);
    const int frame = style->pixelMetric(TQStyle::PM_DefaultFrameWidth, &button);
    const TQSize hint = button.sizeHint();
    if (margin != expectedMargin || shiftH != 0 || shiftV != expectedShiftV ||
        frame != expectedFrame ||
        hint.width() < TQApplication::scaleUiDimension(30) ||
        hint.height() < TQApplication::scaleUiDimension(5)) {
        fprintf(stderr, "Keramik button metrics margin=%d shift=%d,%d frame=%d hint=%dx%d\n",
                margin, shiftH, shiftV, frame, hint.width(), hint.height());
        return 3;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normal = TQPixmap::grabWidget(&button);
    button.setDown(true);
    app.processEvents();
    const TQPixmap pressed = TQPixmap::grabWidget(&button);
    button.setDown(false);
    TQEvent enter(TQEvent::Enter);
    TQApplication::sendEvent(&button, &enter);
    app.processEvents();
    const TQPixmap hover = TQPixmap::grabWidget(&button);
    TQEvent leave(TQEvent::Leave);
    TQApplication::sendEvent(&button, &leave);
    button.setFocus();
    app.processEvents();
    const TQPixmap focused = TQPixmap::grabWidget(&button);
    button.clearFocus();
    button.setEnabled(false);
    app.processEvents();
    const TQPixmap disabled = TQPixmap::grabWidget(&button);
    if (normal.isNull() || pressed.isNull() || hover.isNull() ||
        focused.isNull() || disabled.isNull() ||
        changedPixels(normal, pressed) <= 0 ||
        changedPixels(normal, disabled) <= 0 ||
        !saveCapture(captureDirectory, "push-normal", normal) ||
        !saveCapture(captureDirectory, "push-pressed", pressed) ||
        !saveCapture(captureDirectory, "push-hover", hover) ||
        !saveCapture(captureDirectory, "push-focus", focused) ||
        !saveCapture(captureDirectory, "push-disabled", disabled)) {
        fprintf(stderr, "Keramik button states did not paint or capture correctly\n");
        return 4;
    }

    button.setEnabled(true);
    button.setOn(false);
    clickWidget(app, &button);
    if (!button.isOn()) {
        fprintf(stderr, "Keramik push button did not toggle on pointer input\n");
        return 5;
    }
    printf("style=Keramik button margin=%d shift=%d,%d frame=%d hint=%dx%d click=on\n",
           margin, shiftH, shiftV, frame, hint.width(), hint.height());
    return 0;
}
