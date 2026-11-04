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
#include <tdeinstance.h>

#include <stdio.h>
#include <stdlib.h>
#include "hidpi_private_runner_guard.h"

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
    TDEInstance instance("plastikhidpitabtest");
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

    TQWidget window;
    window.resize(600, 100);
    TQTabBar bar(&window);
    bar.setGeometry(8, 8, 570, 44);
    const int ids[] = {
        bar.addTab(new TQTab("General")),
        bar.addTab(new TQTab("Appearance")),
        bar.addTab(new TQTab("Details"))
    };
    window.show();
    app.processEvents();

    const int expectedHSpace = TQApplication::scaleUiDimension(24);
    const int expectedVSpace = TQApplication::scaleUiDimension(12);
    const int expectedOverlap = TQApplication::scaleUiDimension(1);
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
    if (hSpace != expectedHSpace || vSpace != expectedVSpace ||
        overlap != expectedOverlap || firstGap != -expectedOverlap ||
        secondGap != -expectedOverlap || firstPadding != expectedHSpace ||
        firstVerticalPadding != expectedVSpace) {
        fprintf(stderr, "Plastik tabs metric=%d/%d/%d expected=%d/%d/%d "
                "gaps=%d/%d padding=%d/%d\n", hSpace, vSpace, overlap,
                expectedHSpace, expectedVSpace, expectedOverlap,
                firstGap, secondGap, firstPadding, firstVerticalPadding);
        return 3;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap unselected = TQPixmap::grabWidget(&bar);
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
    if (unselected.isNull() || selected.isNull() ||
        hovered.isNull() || pressed.isNull() || disabled.isNull() ||
        changedPixels(unselected, selected) <= 0 ||
        changedPixels(selected, hovered) <= 0 ||
        changedPixels(hovered, pressed) <= 0 ||
        changedPixels(pressed, disabled) <= 0 ||
        !saveCapture(captureDirectory, "tabs-unselected", unselected) ||
        !saveCapture(captureDirectory, "tabs-selected", selected) ||
        !saveCapture(captureDirectory, "tabs-hovered", hovered) ||
        !saveCapture(captureDirectory, "tabs-pressed", pressed) ||
        !saveCapture(captureDirectory, "tabs-disabled", disabled)) {
        fprintf(stderr, "Plastik tab states did not paint distinctly or capture failed\n");
        return 4;
    }

    bar.setCurrentTab(ids[0]);
    clickTab(app, &bar, second->rect());
    if (bar.currentTab() != ids[1]) {
        fprintf(stderr, "Plastik tab hit geometry did not select the clicked tab\n");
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
        fprintf(stderr, "Plastik focused tab bar did not select the next tab with Right\n");
        return 8;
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
        fprintf(stderr, "Plastik RTL tab geometry is inconsistent: x=%d/%d/%d gap=%d "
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
        fprintf(stderr, "Plastik RTL tab hit geometry did not select the clicked tab\n");
        return 7;
    }

    printf("style=Plastik tabs hspace=%d vspace=%d overlap=%d "
           "gaps=%d/%d padding=%d/%d ids=%d/%d/%d click=passed rtl=passed\n",
           hSpace, vSpace, overlap, firstGap, secondGap,
           firstPadding, firstVerticalPadding, ids[0], ids[1], ids[2]);
    return 0;
}
