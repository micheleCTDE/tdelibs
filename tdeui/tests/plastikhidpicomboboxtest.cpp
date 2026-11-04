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
#include <tqcombobox.h>
#include <tqlistbox.h>
#include <tqwidget.h>
#include <tqevent.h>
#include <tqpixmap.h>
#include <tdeinstance.h>

#include <stdio.h>
#include <stdlib.h>
#include "hidpi_private_runner_guard.h"

static void click(TQApplication &app, TQComboBox &combo, const TQRect &rect)
{
    const TQPoint point = rect.center();
    TQMouseEvent press(TQEvent::MouseButtonPress, point,
                       TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(&combo, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point,
                         TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&combo, &release);
    app.sendPostedEvents();
    app.processEvents();
}

static void dismiss(TQApplication &app, TQComboBox &combo)
{
    combo.setEnabled(false);
    combo.setEnabled(true);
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
    TDEInstance instance("plastikhidpicomboboxtest");
    TQStyle *style = TQStyleFactory::create("Plastik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style) return 2;
    app.setStyle(style);

    TQWidget window;
    window.resize(360, 120);
    TQComboBox combo(true, &window);
    combo.setGeometry(20, 24, 280, 32);
    combo.insertItem("First choice");
    combo.insertItem("Second choice");
    combo.insertItem("Third choice");
    window.show();
    app.processEvents();

    const int scale2 = TQApplication::scaleUiDimension(2);
    const int scale20 = TQApplication::scaleUiDimension(20);
    const TQRect widgetRect = combo.rect();
    TQRect edit = style->querySubControlMetrics(
        TQStyle::CC_ComboBox, &combo, TQStyle::SC_ComboBoxEditField);
    TQRect arrow = style->querySubControlMetrics(
        TQStyle::CC_ComboBox, &combo, TQStyle::SC_ComboBoxArrow);
    if (edit.x() != scale2 || edit.y() != scale2 ||
        edit.width() != widgetRect.width() - scale20 ||
        edit.height() != widgetRect.height() - TQApplication::scaleUiDimension(4) ||
        !widgetRect.contains(edit.topLeft()) || !widgetRect.contains(edit.bottomRight()) ||
        arrow.isEmpty() || !widgetRect.contains(arrow.topLeft()) ||
        !widgetRect.contains(arrow.bottomRight())) {
        fprintf(stderr, "Plastik combo geometry edit=%d,%d %dx%d arrow=%d,%d %dx%d widget=%dx%d\n",
                edit.x(), edit.y(), edit.width(), edit.height(), arrow.x(), arrow.y(),
                arrow.width(), arrow.height(),
                widgetRect.width(), widgetRect.height());
        return 3;
    }

    const char *capture = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normal = TQPixmap::grabWidget(&combo);
    if (normal.isNull() || (capture && *capture &&
        !normal.save(TQString::fromLatin1("%1/combo.png").arg(capture), "PNG"))) {
        fprintf(stderr, "Plastik combo capture failed\n");
        return 4;
    }
    click(app, combo, arrow);
    if (!combo.listBox() || !combo.listBox()->isVisible()) {
        fprintf(stderr, "Plastik editable combo arrow did not open its list\n");
        return 5;
    }
    TQListBox *list = combo.listBox();
    TQRect firstItem = list->itemRect(list->item(0));
    TQRect secondItem = list->itemRect(list->item(1));
    TQRect thirdItem = list->itemRect(list->item(2));
    if (firstItem.isEmpty() || secondItem.isEmpty() || thirdItem.isEmpty() ||
        firstItem.bottom() >= secondItem.top() || secondItem.bottom() >= thirdItem.top() ||
        !list->rect().contains(firstItem.topLeft()) || !list->rect().contains(thirdItem.bottomRight()) ||
        list->itemAt(secondItem.center()) != list->item(1)) {
        fprintf(stderr, "Plastik combo popup rows overlap, clip or miss hit-test\n");
        return 8;
    }
    const TQPixmap popup = TQPixmap::grabWidget(list);
    if (popup.isNull() || (capture && *capture &&
        !popup.save(TQString::fromLatin1("%1/combo-popup.png").arg(capture), "PNG"))) {
        fprintf(stderr, "Plastik combo popup capture failed\n");
        return 9;
    }
    const TQPoint itemPoint = secondItem.center();
    TQMouseEvent itemPress(TQEvent::MouseButtonPress, itemPoint,
                          TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(list, &itemPress);
    TQMouseEvent itemRelease(TQEvent::MouseButtonRelease, itemPoint,
                            TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(list, &itemRelease);
    app.sendPostedEvents();
    app.processEvents();
    if (combo.currentItem() != 1 || combo.currentText() != "Second choice") {
        fprintf(stderr, "Plastik editable combo did not select second popup row\n");
        return 10;
    }

    TQApplication::setReverseLayout(true);
    TQComboBox rtlCombo(true, &window);
    rtlCombo.setGeometry(20, 68, 280, 32);
    rtlCombo.insertItem("First choice");
    rtlCombo.insertItem("Second choice");
    rtlCombo.insertItem("Third choice");
    rtlCombo.show();
    app.processEvents();
    TQRect rtlArrow = TQStyle::visualRect(style->querySubControlMetrics(
        TQStyle::CC_ComboBox, &rtlCombo, TQStyle::SC_ComboBoxArrow), &rtlCombo);
    if (rtlArrow.isEmpty() || rtlArrow.left() >= arrow.left() ||
        !rtlCombo.rect().contains(rtlArrow.topLeft()) ||
        !rtlCombo.rect().contains(rtlArrow.bottomRight())) {
        TQApplication::setReverseLayout(false);
        fprintf(stderr, "Plastik RTL combo arrow geometry/hit-test invalid: LTR=%d RTL=%d\n",
                arrow.left(), rtlArrow.left());
        return 6;
    }
    click(app, rtlCombo, rtlArrow);
    if (!rtlCombo.listBox() || !rtlCombo.listBox()->isVisible()) {
        TQApplication::setReverseLayout(false);
        fprintf(stderr, "Plastik RTL combo arrow did not open its list\n");
        return 7;
    }
    dismiss(app, rtlCombo);
    TQApplication::setReverseLayout(false);
    printf("Plastik combo edit=%dx%d arrow=%dx%d rtl=%dx%d editable=1 selection=1 popup-rows=nonoverlap click=open LTR/RTL\n",
           edit.width(), edit.height(), arrow.width(), arrow.height(),
           rtlArrow.width(), rtlArrow.height());
    return 0;
}
