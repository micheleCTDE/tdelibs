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

static bool moduleLoaded(const char *path)
{
    std::ifstream maps("/proc/self/maps");
    std::string line;
    while (std::getline(maps, line))
        if (line.find(path) != std::string::npos && line.find("keramik.so") != std::string::npos)
            return true;
    return false;
}

static bool inside(const TQRect &outer, const TQRect &inner)
{
    return !inner.isEmpty() && outer.contains(inner.topLeft()) && outer.contains(inner.bottomRight());
}

static void click(TQApplication &app, TQScrollBar &bar, const TQRect &rect)
{
    const TQPoint point = rect.center();
    TQMouseEvent press(TQEvent::MouseButtonPress, point, TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&bar, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point, TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&bar, &release);
    app.sendPostedEvents();
    app.processEvents();
}

static bool save(const char *directory, const char *name, const TQPixmap &image)
{
    return !directory || !*directory || image.save(
        TQString::fromLatin1("%1/%2.png").arg(directory).arg(name), "PNG");
}

static int changedPixels(const TQPixmap &left, const TQPixmap &right)
{
    if (left.size() != right.size()) return -1;
    const TQImage a = left.convertToImage();
    const TQImage b = right.convertToImage();
    int changed = 0;
    for (int y = 0; y < a.height(); ++y)
        for (int x = 0; x < a.width(); ++x)
            if (a.pixel(x, y) != b.pixel(x, y)) ++changed;
    return changed;
}

static void renderArrowState(TQStyle *style, const TQColorGroup &colors,
                             bool horizontal, bool pressed, TQPixmap &image)
{
    const int length = TQApplication::scaleUiDimension(32);
    const int extent = TQApplication::scaleUiDimension(16);
    const TQRect target(0, 0, horizontal ? length : extent, horizontal ? extent : length);
    image.resize(target.size());
    image.fill(TQt::white);
    TQPainter painter(&image);
    TQStyle::SFlags flags = TQStyle::Style_Enabled;
    if (horizontal) flags |= TQStyle::Style_Horizontal;
    if (pressed) flags |= TQStyle::Style_Down;
    style->drawPrimitive(TQStyle::PE_ScrollBarAddLine, &painter, target, colors, flags);
    painter.end();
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
    TDEInstance instance("keramikhidpiscrollbartest");
    TQStyle *style = TQStyleFactory::create("Keramik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style || !moduleLoaded(pluginPath)) return 2;
    app.setStyle(style);

    const int extent = style->pixelMetric(TQStyle::PM_ScrollBarExtent);
    const int sliderMinimum = style->pixelMetric(TQStyle::PM_ScrollBarSliderMin);
    if (extent != TQApplication::scaleUiDimension(16) ||
        sliderMinimum != TQApplication::scaleUiDimension(15)) {
        fprintf(stderr, "Keramik scrollbar extent=%d min=%d expected=%d/%d\n", extent, sliderMinimum,
                TQApplication::scaleUiDimension(16), TQApplication::scaleUiDimension(15));
        return 3;
    }

    TQWidget window;
    window.resize(520, 380);
    TQScrollBar horizontal(TQt::Horizontal, &window);
    horizontal.setGeometry(16, 16, 340, extent);
    horizontal.setRange(0, 100);
    horizontal.setPageStep(20);
    horizontal.setLineStep(7);
    horizontal.setValue(40);
    TQScrollBar vertical(TQt::Vertical, &window);
    vertical.setGeometry(400, 16, extent, 300);
    vertical.setRange(0, 100);
    vertical.setPageStep(20);
    vertical.setLineStep(7);
    vertical.setValue(40);
    window.show();
    app.processEvents();

    const TQRect hSub = style->querySubControlMetrics(TQStyle::CC_ScrollBar, &horizontal, TQStyle::SC_ScrollBarSubLine);
    const TQRect hAdd = style->querySubControlMetrics(TQStyle::CC_ScrollBar, &horizontal, TQStyle::SC_ScrollBarAddLine);
    const TQRect vSub = style->querySubControlMetrics(TQStyle::CC_ScrollBar, &vertical, TQStyle::SC_ScrollBarSubLine);
    const TQRect vAdd = style->querySubControlMetrics(TQStyle::CC_ScrollBar, &vertical, TQStyle::SC_ScrollBarAddLine);
    const TQRect hSlider = style->querySubControlMetrics(TQStyle::CC_ScrollBar, &horizontal, TQStyle::SC_ScrollBarSlider);
    const TQRect vSlider = style->querySubControlMetrics(TQStyle::CC_ScrollBar, &vertical, TQStyle::SC_ScrollBarSlider);
    const int arrow = TQApplication::scaleUiDimension(17);
    const int doubleArrow = TQApplication::scaleUiDimension(32);
    if (!inside(horizontal.rect(), hSub) || !inside(horizontal.rect(), hAdd) ||
        !inside(vertical.rect(), vSub) || !inside(vertical.rect(), vAdd) ||
        hSub.width() != arrow || hAdd.width() != doubleArrow ||
        vSub.height() != arrow || vAdd.height() != doubleArrow ||
        !inside(horizontal.rect(), hSlider) || !inside(vertical.rect(), vSlider) ||
        hSlider.width() < sliderMinimum || vSlider.height() < sliderMinimum ||
        hSlider.intersects(hSub) || hSlider.intersects(hAdd) ||
        vSlider.intersects(vSub) || vSlider.intersects(vAdd) ||
        horizontal.height() != extent || vertical.width() != extent ||
        style->querySubControl(TQStyle::CC_ScrollBar, &horizontal, hAdd.center()) != TQStyle::SC_ScrollBarAddLine ||
        style->querySubControl(TQStyle::CC_ScrollBar, &vertical, vAdd.center()) != TQStyle::SC_ScrollBarAddLine) {
        fprintf(stderr, "Keramik scrollbar H sub/add=%dx%d/%dx%d V=%dx%d/%dx%d extent=%d\n",
                hSub.width(), hSub.height(), hAdd.width(), hAdd.height(),
                vSub.width(), vSub.height(), vAdd.width(), vAdd.height(), extent);
        return 4;
    }
    horizontal.setPageStep(1);
    vertical.setPageStep(1);
    app.processEvents();
    const TQRect hMinimumSlider = style->querySubControlMetrics(
        TQStyle::CC_ScrollBar, &horizontal, TQStyle::SC_ScrollBarSlider);
    const TQRect vMinimumSlider = style->querySubControlMetrics(
        TQStyle::CC_ScrollBar, &vertical, TQStyle::SC_ScrollBarSlider);
    if (hMinimumSlider.width() < sliderMinimum || vMinimumSlider.height() < sliderMinimum) {
        fprintf(stderr, "Keramik scrollbar minimum slider geometry H=%d V=%d expected at least %d\n",
                hMinimumSlider.width(), vMinimumSlider.height(), sliderMinimum);
        return 5;
    }
    horizontal.setPageStep(20);
    vertical.setPageStep(20);
    app.processEvents();

    const char *capture = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap hImage = TQPixmap::grabWidget(&horizontal);
    const TQPixmap vImage = TQPixmap::grabWidget(&vertical);
    if (hImage.isNull() || vImage.isNull() || !save(capture, "horizontal", hImage) ||
        !save(capture, "vertical", vImage)) return 6;

    TQPixmap hArrowNormal, hArrowPressed, vArrowNormal, vArrowPressed;
    renderArrowState(style, horizontal.colorGroup(), true, false, hArrowNormal);
    renderArrowState(style, horizontal.colorGroup(), true, true, hArrowPressed);
    renderArrowState(style, vertical.colorGroup(), false, false, vArrowNormal);
    renderArrowState(style, vertical.colorGroup(), false, true, vArrowPressed);
    horizontal.setEnabled(false);
    app.processEvents();
    const TQPixmap hDisabled = TQPixmap::grabWidget(&horizontal);
    horizontal.setEnabled(true);
    const int disabledDiff = changedPixels(hImage, hDisabled);
    const int horizontalPressedDiff = changedPixels(hArrowNormal, hArrowPressed);
    const int verticalPressedDiff = changedPixels(vArrowNormal, vArrowPressed);
    if (horizontalPressedDiff <= 0 || verticalPressedDiff <= 0 || disabledDiff <= 0 ||
        !save(capture, "horizontal-arrow-normal", hArrowNormal) ||
        !save(capture, "horizontal-arrow-pressed", hArrowPressed) ||
        !save(capture, "vertical-arrow-normal", vArrowNormal) ||
        !save(capture, "vertical-arrow-pressed", vArrowPressed) ||
        !save(capture, "horizontal-disabled", hDisabled)) {
        fprintf(stderr, "Keramik scrollbar pressed/disabled paint diff=%d/%d/%d\n",
                horizontalPressedDiff, verticalPressedDiff, disabledDiff);
        return 7;
    }

    const int hBefore = horizontal.value();
    const int vBefore = vertical.value();
    click(app, horizontal, hAdd);
    click(app, vertical, vAdd);
    if (horizontal.value() != hBefore + horizontal.lineStep() ||
        vertical.value() != vBefore + vertical.lineStep()) {
        fprintf(stderr, "Keramik scrollbar click values H=%d V=%d expected=%d/%d\n",
                horizontal.value(), vertical.value(), hBefore + horizontal.lineStep(),
                vBefore + vertical.lineStep());
        return 8;
    }
    printf("style=Keramik module=%s extent=%d sliderMinimum=%d H/V=painted arrow=%d/%d click=incremented\n",
           pluginPath, extent, sliderMinimum, hAdd.width(), vAdd.height());
    return 0;
}
