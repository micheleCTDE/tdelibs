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
#include <tqslider.h>
#include <tqwidget.h>
#include <tqpixmap.h>
#include <tqimage.h>
#include <tqevent.h>
#include <tdeinstance.h>

#include <fstream>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hidpi_private_runner_guard.h"

static bool loadedStyleModule(const char *path, const char *module)
{
    const std::string wanted = std::string(module) + ".so";
    std::ifstream maps("/proc/self/maps");
    std::string line;
    while (std::getline(maps, line))
        if (line.find(path) != std::string::npos && line.find(wanted) != std::string::npos)
            return true;
    return false;
}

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

static int coloredPixels(const TQPixmap &image, const TQRect &rect,
                         const TQColor &background)
{
    const TQImage pixels = image.convertToImage();
    int count = 0;
    const TQRect clipped = rect.intersect(pixels.rect());
    for (int y = clipped.top(); y <= clipped.bottom(); ++y)
        for (int x = clipped.left(); x <= clipped.right(); ++x)
            if (pixels.pixel(x, y) != background.rgb()) ++count;
    return count;
}

static bool contains(const TQRect &outer, const TQRect &inner)
{
    return !inner.isEmpty() && outer.contains(inner.topLeft()) &&
           outer.contains(inner.bottomRight());
}

static bool inspectSlider(TQApplication &app, TQStyle *style,
                          TQSlider &slider, const char *name,
                          bool drag, const char *captureDirectory)
{
    const TQRect widgetRect = slider.rect();
    const TQRect metricHandle = style->querySubControlMetrics(
        TQStyle::CC_Slider, &slider, TQStyle::SC_SliderHandle);
    const TQRect handle = slider.sliderRect();
    const TQRect groove = style->querySubControlMetrics(
        TQStyle::CC_Slider, &slider, TQStyle::SC_SliderGroove);
    if (handle.isEmpty() || handle != metricHandle || !contains(widgetRect, handle) || groove.isEmpty() ||
        !widgetRect.intersects(groove) || !handle.contains(handle.center())) {
        fprintf(stderr, "%s subcontrol/hit geometry invalid: widget=%dx%d handle=%d,%d %dx%d metric=%d,%d %dx%d groove=%d,%d %dx%d\n",
                name, widgetRect.width(), widgetRect.height(), handle.x(), handle.y(),
                handle.width(), handle.height(), metricHandle.x(), metricHandle.y(),
                metricHandle.width(), metricHandle.height(), groove.x(), groove.y(),
                groove.width(), groove.height());
        return false;
    }

    const TQColor background = slider.colorGroup().background();
    TQPixmap normal = TQPixmap::grabWidget(&slider);
    if (normal.isNull() || coloredPixels(normal, handle, background) == 0 ||
        coloredPixels(normal, groove, background) == 0 ||
        !save(captureDirectory, TQString::fromLatin1("%1-normal").arg(name).latin1(), normal)) {
        fprintf(stderr, "%s handle/groove paint capture empty\n", name);
        return false;
    }

    TQMouseEvent press(TQEvent::MouseButtonPress, handle.center(),
                      TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&slider, &press);
    app.sendPostedEvents();
    app.processEvents();
    TQPixmap pressed = TQPixmap::grabWidget(&slider);
    const bool pressedChanged = pixelDifference(normal, pressed) > 0;
    if (!save(captureDirectory, TQString::fromLatin1("%1-pressed").arg(name).latin1(), pressed))
        return false;

    const int startValue = slider.value();
    if (drag) {
        TQPoint target = handle.center();
        if (slider.orientation() == TQt::Horizontal)
            target.setX(widgetRect.right() - 2);
        else
            target.setY(widgetRect.top() + 2);
        TQMouseEvent move(TQEvent::MouseMove, target, TQt::NoButton, TQt::LeftButton);
        TQApplication::sendEvent(&slider, &move);
        app.sendPostedEvents();
        app.processEvents();
    }
    TQMouseEvent release(TQEvent::MouseButtonRelease, slider.rect().center(),
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&slider, &release);
    app.sendPostedEvents();
    app.processEvents();
    const int movedValue = slider.value();

    slider.setEnabled(false);
    app.processEvents();
    TQPixmap disabled = TQPixmap::grabWidget(&slider);
    const bool disabledChanged = pixelDifference(normal, disabled) > 0;
    if (!save(captureDirectory, TQString::fromLatin1("%1-disabled").arg(name).latin1(), disabled))
        return false;
    slider.setEnabled(true);
    app.processEvents();

    printf("%s widget=%dx%d handle=%d,%d %dx%d groove=%d,%d %dx%d tick=%d start=%d moved=%d states=%d/%d\n",
           name, widgetRect.width(), widgetRect.height(), handle.x(), handle.y(),
           handle.width(), handle.height(), groove.x(), groove.y(), groove.width(), groove.height(),
           slider.tickmarks(), startValue, movedValue, pressedChanged, disabledChanged);
    if (drag && movedValue == startValue) {
        fprintf(stderr, "%s drag did not change slider value\n", name);
        return false;
    }
    return pressedChanged && disabledChanged;
}

int main(int argc, char **argv)
{
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
    TQApplication app(argc, argv);
    const char *pluginPath = getenv("TDE_HIDPI_STYLE_PLUGIN_PATH");
    const char *styleName = getenv("TDE_HIDPI_STYLE_NAME");
    if (!styleName || !*styleName) styleName = "Plastik";
    const char *styleModule = getenv("TDE_HIDPI_STYLE_MODULE");
    if (!styleModule || !*styleModule) styleModule = "plastik";
    if (!pluginPath || !*pluginPath) return 1;
    TQApplication::addLibraryPath(pluginPath);
    TDEInstance instance("plastikhidpislidertest");
    TQStyle *style = TQStyleFactory::create(styleName);
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style || !loadedStyleModule(pluginPath, styleModule)) {
        fprintf(stderr, "requested real %s module was not loaded from %s\n", styleName, pluginPath);
        return 2;
    }
    app.setStyle(style);

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    TQWidget window;
    window.resize(620, 430);
    TQSlider horizontal(TQSlider::Horizontal, &window);
    horizontal.setRange(0, 100);
    horizontal.setLineStep(5);
    horizontal.setPageStep(10);
    horizontal.setValue(40);
    horizontal.setTickmarks(TQSlider::Both);
    horizontal.setTickInterval(10);
    horizontal.setGeometry(20, 20, 360, 64);

    TQSlider vertical(TQSlider::Vertical, &window);
    vertical.setRange(0, 100);
    vertical.setLineStep(5);
    vertical.setPageStep(10);
    vertical.setValue(40);
    vertical.setTickmarks(TQSlider::Both);
    vertical.setTickInterval(10);
    vertical.setGeometry(420, 20, 64, 320);

    TQSlider smallHorizontal(TQSlider::Horizontal, &window);
    smallHorizontal.setRange(0, 100);
    smallHorizontal.setValue(30);
    smallHorizontal.setTickmarks(TQSlider::NoMarks);
    smallHorizontal.setGeometry(20, 110, 100, 32);

    TQSlider smallVertical(TQSlider::Vertical, &window);
    smallVertical.setRange(0, 100);
    smallVertical.setValue(30);
    smallVertical.setTickmarks(TQSlider::NoMarks);
    smallVertical.setGeometry(520, 20, 32, 100);

    TQSlider restrictedHorizontal(TQSlider::Horizontal, &window);
    restrictedHorizontal.setRange(0, 100);
    restrictedHorizontal.setValue(50);
    restrictedHorizontal.setTickmarks(TQSlider::Both);
    restrictedHorizontal.setGeometry(20, 165, 35, 12);

    TQSlider restrictedVertical(TQSlider::Vertical, &window);
    restrictedVertical.setRange(0, 100);
    restrictedVertical.setValue(50);
    restrictedVertical.setTickmarks(TQSlider::Both);
    restrictedVertical.setGeometry(570, 20, 12, 35);

    window.show();
    app.processEvents();

    const int sliderLength = style->pixelMetric(TQStyle::PM_SliderLength, &horizontal);
    const int sliderThickness = style->pixelMetric(TQStyle::PM_SliderThickness, &horizontal);
    const int controlThickness = style->pixelMetric(TQStyle::PM_SliderControlThickness, &horizontal);
    const int tickOffset = style->pixelMetric(TQStyle::PM_SliderTickmarkOffset, &horizontal);
    const int expectedLength = TQApplication::scaleUiDimension(11);
    const int expectedThickness = TQApplication::scaleUiDimension(24);
    // Tick offset is derived from the explicitly configured widget extent and
    // PM_SliderControlThickness.  It must not be scaled a second time.
    const int expectedTickOffset = (horizontal.height() - controlThickness) / 2;
    printf("style=%s sliderLength=%d sliderThickness=%d controlThickness=%d tickOffset=%d scale=%0.2f\n",
           styleName, sliderLength, sliderThickness, controlThickness, tickOffset,
           TQApplication::uiScaleFactor());
    int expectedStyleLength = expectedLength;
    int expectedStyleThickness = expectedThickness;
    int expectedStyleControlThickness = controlThickness;
    if (strcmp(styleName, "Keramik") == 0) {
        expectedStyleLength = TQApplication::scaleUiDimension(12);
        expectedStyleThickness = TQApplication::scaleUiDimension(19);
        expectedStyleControlThickness = TQApplication::scaleUiDimension(15);
    }
    if (strcmp(styleName, "Plastik") == 0 || strcmp(styleName, "Keramik") == 0) {
        if (sliderLength != expectedStyleLength || sliderThickness != expectedStyleThickness ||
            controlThickness != expectedStyleControlThickness || tickOffset != expectedTickOffset) {
            fprintf(stderr, "scaled slider metrics mismatch: got %d/%d/%d/%d expected %d/%d/%d/%d\n",
                    sliderLength, sliderThickness, controlThickness, tickOffset,
                    expectedStyleLength, expectedStyleThickness, expectedStyleControlThickness,
                    expectedTickOffset);
            return 4;
        }
    } else if (sliderLength <= 0 || sliderThickness <= 0 || controlThickness <= 0) {
        fprintf(stderr, "%s slider metrics are not positive\n", styleName);
        return 4;
    }

    const bool ok = inspectSlider(app, style, horizontal, "horizontal", true, captureDirectory) &&
        inspectSlider(app, style, vertical, "vertical", true, captureDirectory) &&
        inspectSlider(app, style, smallHorizontal, "small-horizontal", false, captureDirectory) &&
        inspectSlider(app, style, smallVertical, "small-vertical", false, captureDirectory) &&
        inspectSlider(app, style, restrictedHorizontal, "restricted-horizontal", false, captureDirectory) &&
        inspectSlider(app, style, restrictedVertical, "restricted-vertical", false, captureDirectory);
    if (!ok) return 3;
    return 0;
}
