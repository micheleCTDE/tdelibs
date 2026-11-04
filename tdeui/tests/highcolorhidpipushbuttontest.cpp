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
#include <tqpainter.h>
#include <tqimage.h>
#include <tdeinstance.h>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#include <string>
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

static TQRect inkBounds(const TQPixmap &pixmap)
{
    const TQImage image = pixmap.convertToImage();
    TQRect bounds;
    const TQRgb background = TQColor(TQt::white).rgb();
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
            if (image.pixel(x, y) != background) {
                const TQRect pixel(x, y, 1, 1);
                bounds = bounds.isNull() ? pixel : bounds.unite(pixel);
            }
    return bounds;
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
    TDEInstance instance("highcolorhidpipushbuttontest");
    TQStyle *style = TQStyleFactory::create("HighColor");
    if (!style) return 2;
    app.setStyle(style);
    std::ifstream maps("/proc/self/maps");
    std::string mapLine;
    bool realModule = false;
    while (std::getline(maps, mapLine))
        if (mapLine.find(stylePath) != std::string::npos && mapLine.find("highcolor.so") != std::string::npos)
            realModule = true;
    if (!realModule) {
        fprintf(stderr, "real HighColor plugin did not load from %s\n", stylePath);
        return 6;
    }

    TQWidget window;
    window.resize(TQApplication::scaleUiDimension(420),
                  TQApplication::scaleUiDimension(170));
    TQPushButton button("HighColor default button", &window);
    button.setDefault(true);
    button.setToggleButton(true);
    button.resize(TQApplication::scaleUiDimension(250),
                  TQApplication::scaleUiDimension(44));
    button.move(TQApplication::scaleUiDimension(12),
                TQApplication::scaleUiDimension(12));
    window.show();
    app.processEvents();

    const int expectedMargin = TQApplication::scaleUiDimension(4);
    const int expectedShift = TQApplication::scaleUiDimension(1);
    const int expectedMenu = TQApplication::scaleUiDimension(8);
    const int margin = style->pixelMetric(TQStyle::PM_ButtonMargin, &button);
    const int shiftH = style->pixelMetric(TQStyle::PM_ButtonShiftHorizontal, &button);
    const int shiftV = style->pixelMetric(TQStyle::PM_ButtonShiftVertical, &button);
    const int menuIndicator = style->pixelMetric(TQStyle::PM_MenuButtonIndicator, &button);
    const TQSize hint = button.sizeHint();
    const TQSize minimum = style->sizeFromContents(TQStyle::CT_PushButton, &button,
                                                   TQSize(0, 0), TQStyleOption());
    if (margin != expectedMargin || shiftH != expectedShift || shiftV != expectedShift ||
        menuIndicator != expectedMenu ||
        minimum.width() < TQApplication::scaleUiDimension(80) ||
        minimum.height() != TQApplication::scaleUiDimension(22) ||
        hint.width() < TQApplication::scaleUiDimension(30) ||
        hint.height() < TQApplication::scaleUiDimension(5)) {
        fprintf(stderr, "HighColor metrics margin=%d shift=%d,%d menu=%d min=%dx%d hint=%dx%d\n",
                margin, shiftH, shiftV, menuIndicator, minimum.width(), minimum.height(), hint.width(), hint.height());
        return 3;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    TQPixmap arrow(TQApplication::scaleUiDimension(48),
                   TQApplication::scaleUiDimension(48));
    arrow.fill(TQt::white);
    TQPainter arrowPainter(&arrow);
    const TQRect arrowRect(TQApplication::scaleUiDimension(12),
                          TQApplication::scaleUiDimension(12),
                          TQApplication::scaleUiDimension(24),
                          TQApplication::scaleUiDimension(24));
    style->drawPrimitive(TQStyle::PE_ArrowDown, &arrowPainter, arrowRect,
                         window.colorGroup(), TQStyle::Style_Enabled);
    arrowPainter.end();
    const TQRect arrowBounds = inkBounds(arrow);
    if (TQABS(arrowBounds.width() - TQApplication::scaleUiDimension(8)) > 1 ||
        TQABS(arrowBounds.height() - TQApplication::scaleUiDimension(5)) > 1 ||
        !saveCapture(captureDirectory, "arrow-normal", arrow)) {
        fprintf(stderr, "HighColor arrow bounds=%dx%d expected=%dx%d\n",
                arrowBounds.width(), arrowBounds.height(),
                TQApplication::scaleUiDimension(8), TQApplication::scaleUiDimension(5));
        return 7;
    }
    TQPixmap arrowPressed(TQApplication::scaleUiDimension(48),
                          TQApplication::scaleUiDimension(48));
    arrowPressed.fill(TQt::white);
    TQPainter pressedArrowPainter(&arrowPressed);
    style->drawPrimitive(TQStyle::PE_ArrowDown, &pressedArrowPainter, arrowRect,
                         window.colorGroup(), TQStyle::Style_Enabled | TQStyle::Style_Down);
    pressedArrowPainter.end();
    TQPixmap arrowDisabled(TQApplication::scaleUiDimension(48),
                           TQApplication::scaleUiDimension(48));
    arrowDisabled.fill(TQt::white);
    TQPainter disabledArrowPainter(&arrowDisabled);
    style->drawPrimitive(TQStyle::PE_ArrowDown, &disabledArrowPainter, arrowRect,
                         window.colorGroup(), TQStyle::Style_Default);
    disabledArrowPainter.end();
    if (changedPixels(arrow, arrowPressed) <= 0 ||
        changedPixels(arrow, arrowDisabled) <= 0 ||
        inkBounds(arrowPressed).isNull() || inkBounds(arrowDisabled).isNull() ||
        !saveCapture(captureDirectory, "arrow-pressed", arrowPressed) ||
        !saveCapture(captureDirectory, "arrow-disabled", arrowDisabled)) {
        fprintf(stderr, "HighColor arrow pressed/disabled state was not rendered\n");
        return 8;
    }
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
        fprintf(stderr, "HighColor button states did not paint or capture correctly\n");
        return 4;
    }

    button.setEnabled(true);
    button.setOn(false);
    clickWidget(app, &button);
    if (!button.isOn()) {
        fprintf(stderr, "HighColor push button did not toggle on pointer input\n");
        return 5;
    }
    printf("style=HighColor button margin=%d shift=%d,%d menu=%d minimum=%dx%d hint=%dx%d click=on\n",
           margin, shiftH, shiftV, menuIndicator, minimum.width(), minimum.height(), hint.width(), hint.height());
    return 0;
}
