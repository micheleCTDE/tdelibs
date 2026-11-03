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
    TQApplication app(argc, argv);
    const char *pluginPath = getenv("TDE_HIDPI_STYLE_PLUGIN_PATH");
    if (!pluginPath || !*pluginPath) return 1;
    TQApplication::addLibraryPath(pluginPath);
    TDEInstance instance("plastikhidpicomboboxtest");
    TQStyle *style = TQStyleFactory::create("Plastik");
    if (!style) return 2;
    app.setStyle(style);

    TQWidget window;
    window.resize(360, 120);
    TQComboBox combo(false, &window);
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
        fprintf(stderr, "Plastik combo arrow did not open its list\n");
        return 5;
    }
    dismiss(app, combo);

    TQApplication::setReverseLayout(true);
    TQComboBox rtlCombo(false, &window);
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
    printf("Plastik combo edit=%dx%d arrow=%dx%d rtl=%dx%d click=open LTR/RTL\n",
           edit.width(), edit.height(), arrow.width(), arrow.height(),
           rtlArrow.width(), rtlArrow.height());
    return 0;
}
