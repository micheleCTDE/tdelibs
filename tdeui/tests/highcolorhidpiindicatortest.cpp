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
#include <tqcheckbox.h>
#include <tqradiobutton.h>
#include <tqwidget.h>
#include <tqevent.h>
#include <tqpoint.h>
#include <tqpixmap.h>
#include <tqpainter.h>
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
    if (!directory || !*directory)
        return true;
    return pixmap.save(TQString::fromLatin1("%1/%2.png")
                       .arg(directory).arg(name), "PNG");
}

static void clickWidget(TQApplication &app, TQWidget *widget, const TQPoint &point)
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
    TDEInstance instance("highcolorhidpiindicatortest");
    TQStyle *style = TQStyleFactory::create("HighColor");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) {
        fprintf(stderr, "real HighColor style plugin did not load from %s\n", stylePath);
        return 2;
    }
    app.setStyle(style);

    const int expected = TQApplication::scaleUiDimension(13);
    TQWidget window;
    window.resize(420, 130);
    TQCheckBox checkbox("HighColor checkbox", &window);
    checkbox.setGeometry(8, 8, 190, 38);
    TQRadioButton radio("HighColor radio", &window);
    radio.setGeometry(8, 54, 190, 38);
    window.show();
    app.processEvents();

    const TQRect checkIndicator = style->subRect(TQStyle::SR_CheckBoxIndicator, &checkbox);
    const TQRect radioIndicator = style->subRect(TQStyle::SR_RadioButtonIndicator, &radio);
    const int checkWidth = style->pixelMetric(TQStyle::PM_IndicatorWidth, &checkbox);
    const int checkHeight = style->pixelMetric(TQStyle::PM_IndicatorHeight, &checkbox);
    const int radioWidth = style->pixelMetric(TQStyle::PM_ExclusiveIndicatorWidth, &radio);
    const int radioHeight = style->pixelMetric(TQStyle::PM_ExclusiveIndicatorHeight, &radio);
    if (checkWidth != expected || checkHeight != expected ||
        radioWidth != expected || radioHeight != expected ||
        checkIndicator.width() != expected || checkIndicator.height() != expected ||
        radioIndicator.width() != expected || radioIndicator.height() != expected) {
        fprintf(stderr, "HighColor indicators metrics=%dx%d/%dx%d rects=%dx%d/%dx%d expected=%d\n",
                checkWidth, checkHeight, radioWidth, radioHeight,
                checkIndicator.width(), checkIndicator.height(),
                radioIndicator.width(), radioIndicator.height(), expected);
        return 3;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    TQPixmap radioMask(expected + 8, expected + 8);
    radioMask.fill(TQt::white);
    TQPainter maskPainter(&radioMask);
    style->drawPrimitive(TQStyle::PE_ExclusiveIndicatorMask, &maskPainter,
                         TQRect(4, 4, expected, expected), window.colorGroup(),
                         TQStyle::Style_Enabled);
    maskPainter.end();
    int maskLeft = radioMask.width();
    int maskTop = radioMask.height();
    int maskRight = -1;
    int maskBottom = -1;
    const TQImage maskImage = radioMask.convertToImage();
    for (int y = 0; y < maskImage.height(); ++y) {
        for (int x = 0; x < maskImage.width(); ++x) {
            if (maskImage.pixel(x, y) != TQColor(TQt::white).pixel()) {
                maskLeft = TQMIN(maskLeft, x);
                maskTop = TQMIN(maskTop, y);
                maskRight = TQMAX(maskRight, x);
                maskBottom = TQMAX(maskBottom, y);
            }
        }
    }
    if (maskRight < maskLeft || maskBottom < maskTop ||
        maskLeft < 4 || maskTop < 4 ||
        maskRight >= 4 + expected || maskBottom >= 4 + expected ||
        !saveCapture(captureDirectory, "radio-mask", radioMask)) {
        fprintf(stderr, "HighColor radio mask escaped indicator rect %d,%d..%d,%d size=%d\n",
                maskLeft, maskTop, maskRight, maskBottom, expected);
        return 8;
    }
    const TQPixmap checkboxOff = TQPixmap::grabWidget(&checkbox);
    checkbox.setChecked(true);
    app.processEvents();
    const TQPixmap checkboxOn = TQPixmap::grabWidget(&checkbox);
    checkbox.setDown(true);
    app.processEvents();
    const TQPixmap checkboxPressed = TQPixmap::grabWidget(&checkbox);
    checkbox.setDown(false);
    TQEvent checkboxEnter(TQEvent::Enter);
    TQApplication::sendEvent(&checkbox, &checkboxEnter);
    app.processEvents();
    const TQPixmap checkboxHover = TQPixmap::grabWidget(&checkbox);
    TQEvent checkboxLeave(TQEvent::Leave);
    TQApplication::sendEvent(&checkbox, &checkboxLeave);
    checkbox.setEnabled(false);
    app.processEvents();
    const TQPixmap checkboxDisabled = TQPixmap::grabWidget(&checkbox);
    checkbox.setEnabled(true);
    const TQPixmap radioOff = TQPixmap::grabWidget(&radio);
    radio.setChecked(true);
    app.processEvents();
    const TQPixmap radioOn = TQPixmap::grabWidget(&radio);
    radio.setDown(true);
    app.processEvents();
    const TQPixmap radioPressed = TQPixmap::grabWidget(&radio);
    radio.setDown(false);
    TQEvent radioEnter(TQEvent::Enter);
    TQApplication::sendEvent(&radio, &radioEnter);
    app.processEvents();
    const TQPixmap radioHover = TQPixmap::grabWidget(&radio);
    TQEvent radioLeave(TQEvent::Leave);
    TQApplication::sendEvent(&radio, &radioLeave);
    radio.setEnabled(false);
    app.processEvents();
    const TQPixmap radioDisabled = TQPixmap::grabWidget(&radio);
    radio.setEnabled(true);
    if (checkboxOff.isNull() || checkboxOn.isNull() || checkboxPressed.isNull() ||
        checkboxHover.isNull() || checkboxDisabled.isNull() ||
        radioOff.isNull() || radioOn.isNull() || radioPressed.isNull() ||
        radioHover.isNull() || radioDisabled.isNull() ||
        changedPixels(checkboxOff, checkboxOn) <= 0 ||
        changedPixels(checkboxOn, checkboxPressed) <= 0 ||
        changedPixels(checkboxOn, checkboxDisabled) <= 0 ||
        changedPixels(radioOff, radioOn) <= 0 ||
        changedPixels(radioOn, radioPressed) <= 0 ||
        changedPixels(radioOn, radioDisabled) <= 0 ||
        !saveCapture(captureDirectory, "checkbox-off", checkboxOff) ||
        !saveCapture(captureDirectory, "checkbox-on", checkboxOn) ||
        !saveCapture(captureDirectory, "checkbox-pressed", checkboxPressed) ||
        !saveCapture(captureDirectory, "checkbox-hover", checkboxHover) ||
        !saveCapture(captureDirectory, "checkbox-disabled", checkboxDisabled) ||
        !saveCapture(captureDirectory, "radio-off", radioOff) ||
        !saveCapture(captureDirectory, "radio-on", radioOn) ||
        !saveCapture(captureDirectory, "radio-pressed", radioPressed) ||
        !saveCapture(captureDirectory, "radio-hover", radioHover) ||
        !saveCapture(captureDirectory, "radio-disabled", radioDisabled)) {
        fprintf(stderr, "HighColor checkbox/radio states did not paint distinctly or capture failed\n");
        return 4;
    }

    checkbox.setChecked(false);
    clickWidget(app, &checkbox, checkIndicator.center());
    radio.setChecked(false);
    clickWidget(app, &radio, radioIndicator.center());
    if (!checkbox.isChecked() || !radio.isChecked()) {
        fprintf(stderr, "HighColor indicator hit geometry did not toggle on click\n");
        return 5;
    }

    TQApplication::setReverseLayout(true);
    const TQRect rtlCheckIndicator = TQStyle::visualRect(
        style->subRect(TQStyle::SR_CheckBoxIndicator, &checkbox), &checkbox);
    const TQRect rtlRadioIndicator = TQStyle::visualRect(
        style->subRect(TQStyle::SR_RadioButtonIndicator, &radio), &radio);
    if (rtlCheckIndicator.width() != expected || rtlCheckIndicator.height() != expected ||
        rtlRadioIndicator.width() != expected || rtlRadioIndicator.height() != expected ||
        rtlCheckIndicator.left() <= checkbox.width() / 2 ||
        rtlRadioIndicator.left() <= radio.width() / 2) {
        fprintf(stderr, "HighColor RTL indicators have unexpected geometry: check=%d,%d %dx%d radio=%d,%d %dx%d\n",
                rtlCheckIndicator.x(), rtlCheckIndicator.y(), rtlCheckIndicator.width(), rtlCheckIndicator.height(),
                rtlRadioIndicator.x(), rtlRadioIndicator.y(), rtlRadioIndicator.width(), rtlRadioIndicator.height());
        TQApplication::setReverseLayout(false);
        return 6;
    }
    checkbox.setChecked(false);
    clickWidget(app, &checkbox, rtlCheckIndicator.center());
    radio.setChecked(false);
    clickWidget(app, &radio, rtlRadioIndicator.center());
    TQApplication::setReverseLayout(false);
    if (!checkbox.isChecked() || !radio.isChecked()) {
        fprintf(stderr, "HighColor RTL indicator hit geometry did not toggle on click\n");
        return 7;
    }

    printf("style=HighColor indicators=%dx%d checkbox=%dx%d radio=%dx%d clicks=checked\n",
           expected, expected, checkbox.sizeHint().width(), checkbox.sizeHint().height(),
           radio.sizeHint().width(), radio.sizeHint().height());
    return 0;
}
