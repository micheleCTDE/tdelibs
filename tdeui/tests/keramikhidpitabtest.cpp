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
#include <tqtabbar.h>
#include <tqwidget.h>
#include <tqevent.h>
#include <tqpixmap.h>
#include <tqimage.h>
#include <tqiconset.h>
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

static int changedPixels(const TQPixmap &first, const TQPixmap &second)
{
    if (first.size() != second.size())
        return -1;
    const TQImage a = first.convertToImage();
    const TQImage b = second.convertToImage();
    int changed = 0;
    for (int y = 0; y < a.height(); ++y)
        for (int x = 0; x < a.width(); ++x)
            if (a.pixel(x, y) != b.pixel(x, y))
                ++changed;
    return changed;
}

static bool saveCapture(const char *directory, const char *name,
                        const TQPixmap &pixmap)
{
    return !directory || !*directory || pixmap.save(
        TQString::fromLatin1("%1/%2.png").arg(directory).arg(name), "PNG");
}

static TQRect colorBounds(const TQPixmap &pixmap, const TQColor &color)
{
    const TQImage image = pixmap.convertToImage();
    TQRect bounds;
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
            if (image.pixel(x, y) == color.rgb()) {
                const TQRect pixel(x, y, 1, 1);
                bounds = bounds.isNull() ? pixel : bounds.unite(pixel);
            }
    return bounds;
}

static void clickTab(TQApplication &app, TQTabBar *bar, const TQRect &rect)
{
    const TQPoint point = rect.center();
    TQMouseEvent press(TQEvent::MouseButtonPress, point,
                       TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(bar, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point,
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(bar, &release);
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
    if (!stylePath || !*stylePath) {
        fprintf(stderr, "TDE_HIDPI_STYLE_PLUGIN_PATH is required\n");
        return 1;
    }
    TQApplication::addLibraryPath(stylePath);
    TDEInstance instance("keramikhidpitabtest");
    TQStyle *style = TQStyleFactory::create("Keramik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style || !moduleLoaded(stylePath)) {
        fprintf(stderr, "real Keramik style plugin did not load from %s\n", stylePath);
        return 2;
    }
    app.setStyle(style);

    TQWidget window;
    window.resize(600, 100);
    TQTabBar bar(&window);
    bar.setGeometry(8, 8, 570, 44);
    bar.setShape(TQTabBar::RoundedAbove);
    TQPixmap iconPixmap(12, 12);
    iconPixmap.fill(TQt::red);
    TQIconSet iconSet(iconPixmap);
    const int ids[] = {
        bar.addTab(new TQTab("General")),
        bar.addTab(new TQTab(iconSet, "Appearance")),
        bar.addTab(new TQTab("Details"))
    };
    window.show();
    app.processEvents();

    const int expectedHSpace = TQApplication::scaleUiDimension(24);
    const int expectedVSpace = TQApplication::scaleUiDimension(12);
    const int expectedOverlap = 0;
    const int hSpace = style->pixelMetric(TQStyle::PM_TabBarTabHSpace, &bar);
    const int vSpace = style->pixelMetric(TQStyle::PM_TabBarTabVSpace, &bar);
    const int overlap = style->pixelMetric(TQStyle::PM_TabBarTabOverlap, &bar);
    TQTab *first = bar.tabAt(0);
    TQTab *second = bar.tabAt(1);
    TQTab *third = bar.tabAt(2);
    const int firstGap = second->rect().left() - first->rect().right() - 1;
    const int secondGap = third->rect().left() - second->rect().right() - 1;
    const int firstPadding = first->rect().width() - bar.fontMetrics().width(first->text());
    const int firstVerticalPadding = first->rect().height() - bar.fontMetrics().height();
    const TQSize paintedIconSize = iconSet.pixmap(TQIconSet::Small,
                                                  TQIconSet::Normal).size();
    const int iconWidth = second->rect().width() -
        bar.fontMetrics().width(second->text()) - paintedIconSize.width();
    const int layoutTextWidth = bar.fontMetrics().width(second->text());
    const int layoutIconGap = TQApplication::scaleUiDimension(4);
    const TQSize tabContents(layoutTextWidth + hSpace + paintedIconSize.width() + layoutIconGap,
                             TQMAX(bar.fontMetrics().height(), paintedIconSize.height()) + vSpace);
    const TQSize styleTabSize = style->sizeFromContents(TQStyle::CT_TabBarTab, &bar,
                                                        tabContents, TQStyleOption(second));
    if (hSpace != expectedHSpace || vSpace != expectedVSpace ||
        overlap != expectedOverlap || firstGap != -expectedOverlap ||
        secondGap != -expectedOverlap || firstPadding != expectedHSpace ||
        firstVerticalPadding != expectedVSpace ||
        iconWidth != expectedHSpace + TQApplication::scaleUiDimension(4)) {
        fprintf(stderr, "Keramik tabs metric=%d/%d/%d expected=%d/%d/%d "
                "gaps=%d/%d padding=%d/%d icon=%d expectedIcon=%d tab=%d text=%d pixmap=%d scale4=%d styleSize=%d/%d contents=%d/%d label='%s'\n", hSpace, vSpace, overlap,
                expectedHSpace, expectedVSpace, expectedOverlap,
                firstGap, secondGap, firstPadding, firstVerticalPadding,
                iconWidth, expectedHSpace + TQApplication::scaleUiDimension(4),
                second->rect().width(), bar.fontMetrics().width(second->text()), paintedIconSize.width(),
                TQApplication::scaleUiDimension(4), styleTabSize.width(), styleTabSize.height(),
                tabContents.width(), tabContents.height(), second->text().latin1());
        return 3;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap unselected = TQPixmap::grabWidget(&bar);
    const TQRect iconBounds = colorBounds(unselected, TQt::red);
    if (iconBounds.size() != paintedIconSize ||
        iconBounds.left() < second->rect().left() ||
        iconBounds.right() > second->rect().right()) {
        fprintf(stderr, "Keramik tab icon clipped/mis-sized: bounds=%d,%d %dx%d expected=%dx%d\n",
                iconBounds.x(), iconBounds.y(), iconBounds.width(), iconBounds.height(),
                paintedIconSize.width(), paintedIconSize.height());
        return 8;
    }
    bar.setCurrentTab(ids[1]);
    app.processEvents();
    const TQPixmap selected = TQPixmap::grabWidget(&bar);
    TQMouseEvent hoverMove(TQEvent::MouseMove, third->rect().center(),
                          TQt::NoButton, TQt::NoButton);
    TQApplication::sendEvent(&bar, &hoverMove);
    app.processEvents();
    const TQPixmap hovered = TQPixmap::grabWidget(&bar);
    TQMouseEvent press(TQEvent::MouseButtonPress, third->rect().center(),
                       TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(&bar, &press);
    app.processEvents();
    const TQPixmap pressed = TQPixmap::grabWidget(&bar);
    TQMouseEvent release(TQEvent::MouseButtonRelease, third->rect().center(),
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&bar, &release);
    app.processEvents();
    bar.setTabEnabled(ids[2], false);
    app.processEvents();
    const TQPixmap disabled = TQPixmap::grabWidget(&bar);
    const int selectedDiff = changedPixels(unselected, selected);
    const int hoverDiff = changedPixels(selected, hovered);
    const int pressedDiff = changedPixels(selected, pressed);
    const int disabledDiff = changedPixels(pressed, disabled);
    if (unselected.isNull() || selected.isNull() ||
        hovered.isNull() || pressed.isNull() || disabled.isNull() ||
        selectedDiff <= 0 || pressedDiff <= 0 || disabledDiff <= 0 ||
        !saveCapture(captureDirectory, "tabs-unselected", unselected) ||
        !saveCapture(captureDirectory, "tabs-selected", selected) ||
        !saveCapture(captureDirectory, "tabs-hovered", hovered) ||
        !saveCapture(captureDirectory, "tabs-pressed", pressed) ||
        !saveCapture(captureDirectory, "tabs-disabled", disabled)) {
        fprintf(stderr, "Keramik tab state diffs selected/hover/pressed/disabled=%d/%d/%d/%d\n",
                selectedDiff, hoverDiff, pressedDiff, disabledDiff);
        return 4;
    }

    bar.setCurrentTab(ids[0]);
    clickTab(app, &bar, second->rect());
    if (bar.currentTab() != ids[1]) {
        fprintf(stderr, "Keramik tab hit geometry did not select the clicked tab\n");
        return 5;
    }

    bar.setCurrentTab(ids[0]);
    bar.setFocus();
    TQKeyEvent nextTab(TQEvent::KeyPress, TQt::Key_Right, 0, TQt::NoButton);
    TQApplication::sendEvent(&bar, &nextTab);
    app.sendPostedEvents();
    app.processEvents();
    const TQPixmap keyboardSelected = TQPixmap::grabWidget(&bar);
    if (bar.currentTab() != ids[1] || keyboardSelected.isNull() ||
        !saveCapture(captureDirectory, "tabs-keyboard-selected", keyboardSelected)) {
        fprintf(stderr, "Keramik focused tab bar did not select the next tab with Right\n");
        return 10;
    }

    const TQTabBar::Shape shapes[] = {
        TQTabBar::RoundedAbove, TQTabBar::RoundedBelow,
        TQTabBar::TriangularAbove, TQTabBar::TriangularBelow
    };
    for (unsigned int i = 0; i < sizeof(shapes) / sizeof(shapes[0]); ++i) {
        bar.setShape(shapes[i]);
        bar.setCurrentTab(ids[0]);
        app.processEvents();
        const int shift = style->pixelMetric(TQStyle::PM_TabBarTabShiftVertical, &bar);
        const int expectedShift = (shapes[i] == TQTabBar::RoundedBelow ||
                                   shapes[i] == TQTabBar::TriangularBelow)
                                      ? 0 : TQApplication::scaleUiDimension(2);
        const TQRect rect = bar.tabAt(1)->rect();
        const TQRect icon = colorBounds(TQPixmap::grabWidget(&bar), TQt::red);
        const int expectedY = rect.center().y() - icon.height() / 2 + expectedShift;
        if (shift != expectedShift || icon.isNull() || icon.y() != expectedY) {
            fprintf(stderr, "Keramik tab shape %u shift/icon y=%d/%d expected=%d/%d\n",
                    i, shift, icon.y(), expectedShift, expectedY);
            return 9;
        }
    }

    TQApplication::setReverseLayout(true);
    bar.resize(571, 44);
    bar.resize(570, 44);
    app.processEvents();
    first = bar.tabAt(0);
    third = bar.tabAt(2);
    const int rtlFirstGap = bar.tabAt(0)->rect().left() - bar.tabAt(1)->rect().right() - 1;
    if (first->rect().left() <= third->rect().left() ||
        rtlFirstGap != -expectedOverlap ||
        first->rect().width() - bar.fontMetrics().width(first->text()) != expectedHSpace) {
        fprintf(stderr, "Keramik RTL tab geometry is inconsistent: x=%d/%d/%d gap=%d "
                "padding=%d expected=%d\n", first->rect().left(),
                bar.tabAt(1)->rect().left(), third->rect().left(), rtlFirstGap,
                first->rect().width() - bar.fontMetrics().width(first->text()),
                expectedHSpace);
        TQApplication::setReverseLayout(false);
        return 6;
    }
    clickTab(app, &bar, bar.tabAt(1)->rect());
    TQApplication::setReverseLayout(false);
    if (bar.currentTab() != ids[1]) {
        fprintf(stderr, "Keramik RTL tab hit geometry did not select the clicked tab\n");
        return 7;
    }

    printf("style=Keramik module=%s tabs hspace=%d vspace=%d overlap=%d "
           "gaps=%d/%d padding=%d/%d ids=%d/%d/%d click=passed rtl=passed\n",
           stylePath, hSpace, vSpace, overlap, firstGap, secondGap,
           firstPadding, firstVerticalPadding, ids[0], ids[1], ids[2]);
    return 0;
}
