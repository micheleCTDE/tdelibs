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
#include <tqfontmetrics.h>
#include <tqpushbutton.h>
#include <tqtoolbutton.h>
#include <tqcombobox.h>
#include <tqlistbox.h>
#include <tqsettings.h>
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
#include <string.h>
#include "hidpi_private_runner_guard.h"

static bool saveCapture(const char *directory, const char *name,
                        const TQPixmap &pixmap)
{
    return !directory || !*directory ||
        pixmap.save(TQString::fromLatin1("%1/%2.png").arg(directory).arg(name), "PNG");
}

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
    const char *wideEnv = getenv("TDE_HIDPI_HIGHCONTRAST_WIDE_LINES");
    if (!wideEnv || (strcmp(wideEnv, "0") != 0 && strcmp(wideEnv, "1") != 0)) {
        fprintf(stderr, "TDE_HIDPI_HIGHCONTRAST_WIDE_LINES must be 0 or 1\n");
        return 1;
    }
    const bool wideLines = strcmp(wideEnv, "1") == 0;
    TQApplication app(argc, argv);

    // HighContrast reads this TQSettings key in its constructor. The runner
    // supplies an isolated QT_HOME_DIR so the only modified config is private.
    {
        TQSettings settings;
        settings.writeEntry("/highcontraststyle/Settings/wideLines", wideLines);
    }

    const char *stylePath = getenv("TDE_HIDPI_STYLE_PLUGIN_PATH");
    if (!stylePath || !*stylePath) return 2;
    TQApplication::addLibraryPath(stylePath);
    TDEInstance instance("highcontrasthidpibuttontest");
    TQStyle *style = TQStyleFactory::create("HighContrast");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) return 3;
    app.setStyle(style);

    std::ifstream maps("/proc/self/maps");
    std::string mapLine;
    bool realModule = false;
    while (std::getline(maps, mapLine))
        if (mapLine.find(stylePath) != std::string::npos && mapLine.find("highcontrast.so") != std::string::npos)
            realModule = true;
    if (!realModule) {
        fprintf(stderr, "real HighContrast plugin did not load from %s\n", stylePath);
        return 4;
    }

    const int lineWidth = wideLines ? 4 : 2;
    TQWidget window;
    window.resize(TQApplication::scaleUiDimension(440),
                  TQApplication::scaleUiDimension(230));
    TQPushButton push("HighContrast push", &window);
    push.setGeometry(TQApplication::scaleUiDimension(12), TQApplication::scaleUiDimension(12),
                     TQApplication::scaleUiDimension(190), TQApplication::scaleUiDimension(44));
    TQToolButton tool(&window);
    tool.setTextLabel("HighContrast tool");
    tool.setUsesTextLabel(true);
    tool.setToggleButton(true);
    tool.setGeometry(TQApplication::scaleUiDimension(12), TQApplication::scaleUiDimension(70),
                     TQApplication::scaleUiDimension(150), TQApplication::scaleUiDimension(44));
    TQComboBox combo(false, &window);
    combo.insertItem("First entry");
    combo.insertItem("Second entry");
    combo.setGeometry(TQApplication::scaleUiDimension(12), TQApplication::scaleUiDimension(130),
                      TQApplication::scaleUiDimension(220), TQApplication::scaleUiDimension(40));
    window.show();
    app.processEvents();

    const int margin = style->pixelMetric(TQStyle::PM_ButtonMargin, &push);
    const int frame = style->pixelMetric(TQStyle::PM_DefaultFrameWidth, &push);
    const int arrow = style->pixelMetric(TQStyle::PM_ScrollBarExtent, &combo);
    if (margin != 2*lineWidth || frame != lineWidth) {
        fprintf(stderr, "wideLines=%d did not configure line width: margin=%d frame=%d\n",
                wideLines, margin, frame);
        return 5;
    }

    const TQSize pushContent(50, 20);
    const TQSize pushHint = style->sizeFromContents(TQStyle::CT_PushButton, &push,
                                                    pushContent, TQStyleOption());
    const TQSize expectedPush(pushContent.width() + 6*lineWidth + TQApplication::scaleUiDimension(6),
                              TQMAX(pushContent.height() + 4*lineWidth,
                                    TQApplication::scaleUiDimension(22)) + 2*lineWidth);
    const TQFontMetrics pushFontMetrics(push.font());
    const TQSize fontContent = pushFontMetrics.size(TQt::ShowPrefix, push.text());
    const TQSize fontHint = style->sizeFromContents(TQStyle::CT_PushButton, &push,
                                                     fontContent, TQStyleOption());
    const TQSize expectedFontHint(fontContent.width() + 6*lineWidth + TQApplication::scaleUiDimension(6),
                                  TQMAX(fontContent.height() + 4*lineWidth,
                                        TQApplication::scaleUiDimension(22)) + 2*lineWidth);
    const TQSize pushTiny = style->sizeFromContents(TQStyle::CT_PushButton, &push,
                                                    TQSize(30, 4), TQStyleOption());
    const int expectedTinyHeight = TQMAX(4 + 4*lineWidth,
                                          TQApplication::scaleUiDimension(22)) + 2*lineWidth;
    const TQSize toolContent(30, 22);
    const TQSize toolHint = style->sizeFromContents(TQStyle::CT_ToolButton, &tool,
                                                    toolContent, TQStyleOption());
    const TQSize expectedTool(toolContent.width() + 2*lineWidth + TQApplication::scaleUiDimension(6),
                              toolContent.height() + 2*lineWidth + TQApplication::scaleUiDimension(5));
    const TQSize comboContent(84, 22);
    const TQSize comboHint = style->sizeFromContents(TQStyle::CT_ComboBox, &combo,
                                                      comboContent, TQStyleOption());
    const TQSize expectedCombo(comboContent.width() + 3*lineWidth + arrow,
                               comboContent.height() + 2*lineWidth);
    if (pushHint != expectedPush || fontHint != expectedFontHint ||
        pushTiny.height() != expectedTinyHeight ||
        toolHint != expectedTool || comboHint != expectedCombo) {
        fprintf(stderr, "size mismatch line=%d push=%dx%d/%dx%d tinyH=%d/%d tool=%dx%d/%dx%d combo=%dx%d/%dx%d arrow=%d\n",
                lineWidth, pushHint.width(), pushHint.height(), expectedPush.width(), expectedPush.height(),
                pushTiny.height(), expectedTinyHeight,
                toolHint.width(), toolHint.height(), expectedTool.width(), expectedTool.height(),
                comboHint.width(), comboHint.height(), expectedCombo.width(), expectedCombo.height(), arrow);
        return 6;
    }

    const TQRect arrowRect = style->querySubControlMetrics(TQStyle::CC_ComboBox, &combo,
                                                            TQStyle::SC_ComboBoxArrow);
    const TQRect editRect = style->querySubControlMetrics(TQStyle::CC_ComboBox, &combo,
                                                           TQStyle::SC_ComboBoxEditField);
    if (arrowRect.width() != arrow || arrowRect.right() >= combo.width() ||
        editRect.left() != 2*lineWidth || editRect.right() >= arrowRect.left()) {
        fprintf(stderr, "combo geometry invalid line=%d arrow=%d,%d %dx%d edit=%d,%d %dx%d\n",
                lineWidth, arrowRect.x(), arrowRect.y(), arrowRect.width(), arrowRect.height(),
                editRect.x(), editRect.y(), editRect.width(), editRect.height());
        return 7;
    }

    TQPixmap focusPrimitive(TQApplication::scaleUiDimension(140),
                            TQApplication::scaleUiDimension(64));
    focusPrimitive.fill(TQt::white);
    TQPainter focusPainter(&focusPrimitive);
    style->drawPrimitive(TQStyle::PE_FocusRect, &focusPainter,
                         TQRect(TQApplication::scaleUiDimension(12), TQApplication::scaleUiDimension(12),
                                TQApplication::scaleUiDimension(116), TQApplication::scaleUiDimension(40)),
                         window.colorGroup(), TQStyle::Style_Enabled | TQStyle::Style_HasFocus);
    focusPainter.end();
    TQPixmap focusBlank(focusPrimitive.size());
    focusBlank.fill(TQt::white);
    if (changedPixels(focusPrimitive, focusBlank) <= 0 ||
        !saveCapture(getenv("TDE_HIDPI_CAPTURE_DIR"), "focus-primitive", focusPrimitive)) {
        fprintf(stderr, "HighContrast focus primitive did not paint\n");
        return 8;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap pushNormal = TQPixmap::grabWidget(&push);
    push.setDown(true);
    app.processEvents();
    const TQPixmap pushPressed = TQPixmap::grabWidget(&push);
    push.setDown(false);
    TQEvent pushEnter(TQEvent::Enter);
    TQApplication::sendEvent(&push, &pushEnter);
    app.processEvents();
    const TQPixmap pushHover = TQPixmap::grabWidget(&push);
    TQEvent pushLeave(TQEvent::Leave);
    TQApplication::sendEvent(&push, &pushLeave);
    window.setActiveWindow();
    push.setFocus();
    app.processEvents();
    const TQPixmap pushFocus = TQPixmap::grabWidget(&push);
    push.clearFocus();
    push.setEnabled(false);
    app.processEvents();
    const TQPixmap pushDisabled = TQPixmap::grabWidget(&push);

    const TQPixmap toolNormal = TQPixmap::grabWidget(&tool);
    tool.setDown(true);
    app.processEvents();
    const TQPixmap toolPressed = TQPixmap::grabWidget(&tool);
    tool.setDown(false);
    const TQPixmap comboNormal = TQPixmap::grabWidget(&combo);
    window.setActiveWindow();
    combo.setFocus();
    app.processEvents();
    const TQPixmap comboFocus = TQPixmap::grabWidget(&combo);
    if (pushNormal.isNull() || pushPressed.isNull() || pushHover.isNull() || pushFocus.isNull() || pushDisabled.isNull() ||
        toolNormal.isNull() || toolPressed.isNull() || comboNormal.isNull() || comboFocus.isNull() ||
        changedPixels(pushNormal, pushPressed) <= 0 || changedPixels(pushNormal, pushDisabled) <= 0 ||
        changedPixels(toolNormal, toolPressed) <= 0 ||
        !saveCapture(captureDirectory, "push-normal", pushNormal) ||
        !saveCapture(captureDirectory, "push-pressed", pushPressed) ||
        !saveCapture(captureDirectory, "push-hover", pushHover) ||
        !saveCapture(captureDirectory, "push-focus", pushFocus) ||
        !saveCapture(captureDirectory, "push-disabled", pushDisabled) ||
        !saveCapture(captureDirectory, "tool-normal", toolNormal) ||
        !saveCapture(captureDirectory, "tool-pressed", toolPressed) ||
        !saveCapture(captureDirectory, "combo-normal", comboNormal) ||
        !saveCapture(captureDirectory, "combo-focus", comboFocus)) {
        fprintf(stderr, "HighContrast button/combo state painting or capture failed: push down/disabled/focus=%d/%d/%d tool down=%d combo focus=%d widgetFocus=%d/%d active=%d\n",
                changedPixels(pushNormal, pushPressed), changedPixels(pushNormal, pushDisabled),
                changedPixels(pushNormal, pushFocus), changedPixels(toolNormal, toolPressed),
                changedPixels(comboNormal, comboFocus), push.hasFocus(), combo.hasFocus(), window.isActiveWindow());
        return 8;
    }

    tool.setOn(false);
    clickWidget(app, &tool, tool.rect().center());
    clickWidget(app, &combo, arrowRect.center());
    TQListBox *popup = combo.listBox();
    if (!popup || !popup->isVisible()) {
        fprintf(stderr, "HighContrast combo arrow hit area did not open its popup\n");
        return 9;
    }
    TQKeyEvent down(TQEvent::KeyPress, TQt::Key_Down, 0, 0);
    TQApplication::sendEvent(popup, &down);
    TQKeyEvent enter(TQEvent::KeyPress, TQt::Key_Return, 0, 0);
    TQApplication::sendEvent(popup, &enter);
    app.processEvents();
    if (!tool.isOn() || combo.currentItem() != 1) {
        fprintf(stderr, "HighContrast interaction failed: toolOn=%d comboItem=%d\n", tool.isOn(), combo.currentItem());
        return 9;
    }

    printf("style=HighContrast wideLines=%d lineWidth=%d scale=%d margin=%d frame=%d arrow=%d push=%dx%d font=%dx%d->%dx%d tool=%dx%d combo=%dx%d click=on selection=%d\n",
           wideLines, lineWidth, TQApplication::scaleUiDimension(100), margin, frame, arrow,
           pushHint.width(), pushHint.height(), fontContent.width(), fontContent.height(),
           fontHint.width(), fontHint.height(), toolHint.width(), toolHint.height(),
           comboHint.width(), comboHint.height(), combo.currentItem());
    return 0;
}
