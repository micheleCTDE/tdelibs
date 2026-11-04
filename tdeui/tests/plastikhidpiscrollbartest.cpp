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
#include <tqscrollbar.h>
#include <tqwidget.h>
#include <tqpixmap.h>
#include <tqpainter.h>
#include <tqimage.h>
#include <tqevent.h>
#include <tdeinstance.h>

#include <stdio.h>
#include <stdlib.h>
#include "hidpi_private_runner_guard.h"

static void click(TQApplication &app, TQScrollBar &bar, const TQRect &rect)
{
    const TQPoint point = rect.center();
    TQMouseEvent press(TQEvent::MouseButtonPress, point,
                       TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&bar, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point,
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&bar, &release);
    app.sendPostedEvents();
    app.processEvents();
}

static bool saveCapture(const char *directory, const char *name,
                        const TQPixmap &pixmap)
{
    if (!directory || !*directory)
        return true;
    return pixmap.save(TQString::fromLatin1("%1/%2.png")
                       .arg(directory).arg(name), "PNG");
}

static bool inside(const TQRect &outer, const TQRect &inner)
{
    return !inner.isEmpty() && outer.contains(inner.topLeft()) &&
           outer.contains(inner.bottomRight());
}

static bool arrowIsPaintedAtExpectedSize(TQStyle *style,
                                         TQStyle::PrimitiveElement element,
                                         const TQColorGroup &colors,
                                         int extent, bool horizontal)
{
    TQPixmap canvas(64, 64);
    canvas.fill(TQt::white);
    const TQRect target(20, 20, extent, extent);
    TQPainter painter(&canvas);
    style->drawPrimitive(element, &painter, target, colors, TQStyle::Style_Enabled);
    painter.end();

    const TQImage image = canvas.convertToImage();
    int left = image.width(), top = image.height(), right = -1, bottom = -1;
    for (int y = target.top(); y <= target.bottom(); ++y)
        for (int x = target.left(); x <= target.right(); ++x)
            if (image.pixel(x, y) != TQColor(TQt::white).rgb()) {
                left = TQMIN(left, x);
                top = TQMIN(top, y);
                right = TQMAX(right, x);
                bottom = TQMAX(bottom, y);
            }

    const int width = right - left + 1;
    const int height = bottom - top + 1;
    const int centerX = (left + right) / 2;
    const int centerY = (top + bottom) / 2;
    const int expectedCenter = target.x() + extent/2;
    const int minimumAxis = TQApplication::scaleUiDimension(5);
    const bool valid = right >= left && bottom >= top && width < extent && height < extent &&
           (horizontal ? height >= minimumAxis : width >= minimumAxis) &&
           abs(centerX - expectedCenter) <= TQApplication::scaleUiDimension(3) &&
           abs(centerY - expectedCenter) <= TQApplication::scaleUiDimension(3);
    if (!valid)
        fprintf(stderr, "arrow %d raster=%d,%d %dx%d center=%d,%d target=%d,%d extent=%d min=%d\n",
                element, left, top, width, height, centerX, centerY,
                expectedCenter, expectedCenter, extent, minimumAxis);
    return valid;
}

int main(int argc, char **argv)
{
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
    TQApplication app(argc, argv);
    const char *stylePath = getenv("TDE_HIDPI_STYLE_PLUGIN_PATH");
    if (!stylePath || !*stylePath) {
        fprintf(stderr, "TDE_HIDPI_STYLE_PLUGIN_PATH is required\n");
        return 1;
    }
    TQApplication::addLibraryPath(stylePath);
    TDEInstance instance("plastikhidpiscrollbartest");
    TQStyle *style = TQStyleFactory::create("Plastik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) {
        fprintf(stderr, "real Plastik style plugin did not load from %s\n", stylePath);
        return 2;
    }
    app.setStyle(style);

    const int extent = style->pixelMetric(TQStyle::PM_ScrollBarExtent);
    const int minimumSlider = style->pixelMetric(TQStyle::PM_ScrollBarSliderMin);
    const int expectedExtent = TQApplication::scaleUiDimension(16);
    const int expectedMinimum = TQApplication::scaleUiDimension(21);
    if (extent != expectedExtent || minimumSlider != expectedMinimum) {
        fprintf(stderr, "Plastik scrollbar metrics extent=%d minimum=%d expected=%d/%d\n",
                extent, minimumSlider, expectedExtent, expectedMinimum);
        return 3;
    }

    TQWidget window;
    window.resize(620, 420);
    TQScrollBar horizontal(TQt::Horizontal, &window);
    horizontal.setGeometry(20, 20, 360, extent);
    horizontal.setRange(0, 100);
    horizontal.setLineStep(7);
    horizontal.setValue(40);
    TQScrollBar vertical(TQt::Vertical, &window);
    vertical.setGeometry(420, 20, extent, 320);
    vertical.setRange(0, 100);
    vertical.setLineStep(7);
    vertical.setValue(40);
    window.show();
    app.processEvents();

    const TQRect horizontalArrow = style->querySubControlMetrics(
        TQStyle::CC_ScrollBar, &horizontal, TQStyle::SC_ScrollBarAddLine);
    const TQRect verticalArrow = style->querySubControlMetrics(
        TQStyle::CC_ScrollBar, &vertical, TQStyle::SC_ScrollBarAddLine);
    if (!inside(horizontal.rect(), horizontalArrow) ||
        !inside(vertical.rect(), verticalArrow) ||
        horizontal.height() != extent || vertical.width() != extent ||
        style->querySubControl(TQStyle::CC_ScrollBar, &horizontal,
                               horizontalArrow.center()) != TQStyle::SC_ScrollBarAddLine ||
        style->querySubControl(TQStyle::CC_ScrollBar, &vertical,
                               verticalArrow.center()) != TQStyle::SC_ScrollBarAddLine) {
        fprintf(stderr, "Plastik scrollbar subcontrol geometry/hit-test invalid: H %d,%d %dx%d V %d,%d %dx%d extent=%d\n",
                horizontalArrow.x(), horizontalArrow.y(), horizontalArrow.width(), horizontalArrow.height(),
                verticalArrow.x(), verticalArrow.y(), verticalArrow.width(), verticalArrow.height(), extent);
        return 4;
    }

    if (!arrowIsPaintedAtExpectedSize(style, TQStyle::PE_ArrowUp,
                                      horizontal.colorGroup(), extent, false) ||
        !arrowIsPaintedAtExpectedSize(style, TQStyle::PE_ArrowDown,
                                      horizontal.colorGroup(), extent, false) ||
        !arrowIsPaintedAtExpectedSize(style, TQStyle::PE_ArrowLeft,
                                      horizontal.colorGroup(), extent, true) ||
        !arrowIsPaintedAtExpectedSize(style, TQStyle::PE_ArrowRight,
                                      horizontal.colorGroup(), extent, true)) {
        fprintf(stderr, "Plastik scrollbar arrow bitmap was empty, clipped, or outside its scaled box\n");
        return 5;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap horizontalImage = TQPixmap::grabWidget(&horizontal);
    const TQPixmap verticalImage = TQPixmap::grabWidget(&vertical);
    if (horizontalImage.isNull() || verticalImage.isNull() ||
        !saveCapture(captureDirectory, "horizontal", horizontalImage) ||
        !saveCapture(captureDirectory, "vertical", verticalImage)) {
        fprintf(stderr, "Plastik scrollbar paint capture failed\n");
        return 6;
    }

    const int horizontalBefore = horizontal.value();
    const int verticalBefore = vertical.value();
    click(app, horizontal, horizontalArrow);
    click(app, vertical, verticalArrow);
    if (horizontal.value() != horizontalBefore + horizontal.lineStep() ||
        vertical.value() != verticalBefore + vertical.lineStep()) {
        fprintf(stderr, "Plastik scrollbar arrow click values H=%d V=%d expected=%d/%d\n",
                horizontal.value(), vertical.value(),
                horizontalBefore + horizontal.lineStep(), verticalBefore + vertical.lineStep());
        return 7;
    }

    printf("style=Plastik extent=%d sliderMin=%d horizontalArrow=%dx%d verticalArrow=%dx%d clicks=incremented\n",
           extent, minimumSlider, horizontalArrow.width(), horizontalArrow.height(),
           verticalArrow.width(), verticalArrow.height());
    return 0;
}
