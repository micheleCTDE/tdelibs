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

static void click(TQApplication &app, TQWidget &widget, const TQRect &rect)
{
    const TQPoint point = rect.center();
    TQMouseEvent press(TQEvent::MouseButtonPress, point, TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(&widget, &press);
    TQMouseEvent release(TQEvent::MouseButtonRelease, point, TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&widget, &release);
    app.sendPostedEvents();
    app.processEvents();
}

static TQRect subcontrol(TQStyle *style, TQComboBox *combo, TQStyle::SubControl which)
{
    return style->querySubControlMetrics(TQStyle::CC_ComboBox, combo, which);
}

static bool validGeometry(TQComboBox *combo, TQStyle *style, const char *label)
{
    const TQRect widget = combo->rect();
    const TQRect arrow = subcontrol(style, combo, TQStyle::SC_ComboBoxArrow);
    const TQRect edit = subcontrol(style, combo, TQStyle::SC_ComboBoxEditField);
    const bool compact = widget.width() < TQApplication::scaleUiDimension(80);
    const bool small = !compact &&
        (widget.width() < TQApplication::scaleUiDimension(36) ||
         widget.height() < TQApplication::scaleUiDimension(22));
    const int expectedArrowX = compact ? widget.width() - TQApplication::scaleUiDimension(11) -
        TQApplication::scaleUiDimension(7) : widget.width() - TQApplication::scaleUiDimension(16) -
        TQApplication::scaleUiDimension(14);
    const int expectedArrowWidth = compact ? TQApplication::scaleUiDimension(11) +
        TQApplication::scaleUiDimension(6) : TQApplication::scaleUiDimension(16) +
        TQApplication::scaleUiDimension(13);
    const int editLeft = TQApplication::scaleUiDimension(compact ? 2 : (small ? 4 : (combo->editable() ? 8 : 6)));
    const int editTop = TQApplication::scaleUiDimension(compact ? 4 : (small ? 3 : 4));
    const int editVertical = TQApplication::scaleUiDimension(compact ? 8 : (small ? 6 : (combo->editable() ? 11 : 9)));
    const int editLogicalWidth = widget.width() -
        (compact ? TQApplication::scaleUiDimension(11) : TQApplication::scaleUiDimension(16)) -
        TQApplication::scaleUiDimension(compact ? 9 : (small ? 20 : (combo->editable() ? 26 : 22)));
    const int editWidth = TQMAX(0, TQMIN(editLogicalWidth, expectedArrowX - editLeft));
    if (arrow.isEmpty() || edit.isEmpty() || !widget.contains(arrow.topLeft()) ||
        !widget.contains(arrow.bottomRight()) || !widget.contains(edit.topLeft()) ||
        !widget.contains(edit.bottomRight()) || arrow.intersects(edit) ||
        arrow.x() != expectedArrowX || arrow.width() != expectedArrowWidth ||
        edit.x() != editLeft || edit.y() != editTop ||
        edit.width() != editWidth ||
        edit.height() != widget.height() - editVertical) {
        fprintf(stderr, "%s geometry invalid arrow=%d,%d %dx%d edit=%d,%d %dx%d widget=%dx%d\n",
                label, arrow.x(), arrow.y(), arrow.width(), arrow.height(),
                edit.x(), edit.y(), edit.width(), edit.height(), widget.width(), widget.height());
        fprintf(stderr, "expected arrow=%d,%d height=%d edit=%d,%d %dx%d overlap=%d bounds=%d\n",
                expectedArrowX, 0, widget.height(), editLeft, editTop, editWidth,
                widget.height() - editVertical, arrow.intersects(edit),
                widget.contains(edit.bottomRight()) && widget.contains(arrow.bottomRight()));
        return false;
    }
    printf("%s arrow=%d,%d %dx%d edit=%d,%d %dx%d\n", label,
           arrow.x(), arrow.y(), arrow.width(), arrow.height(),
           edit.x(), edit.y(), edit.width(), edit.height());
    return true;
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
    TDEInstance instance("keramikhidpicomboboxtest");
    TQStyle *style = TQStyleFactory::create("Keramik");
    if (!tdeHidpiPrivateExpectedStylePluginIsMapped()) {
        fprintf(stderr, "requested style plugin is not mapped at its canonical path\n");
        return 2;
    }
    if (!style || !moduleLoaded(pluginPath)) return 2;
    app.setStyle(style);

    TQWidget window;
    window.resize(360, 190);
    TQComboBox editable(true, &window);
    editable.setGeometry(16, 16, 280, 32);
    editable.insertItem("First choice");
    editable.insertItem("Second choice");
    editable.insertItem("Third choice");
    TQComboBox fixed(false, &window);
    fixed.setGeometry(16, 60, 280, 32);
    fixed.insertItem("First choice");
    fixed.insertItem("Second choice");
    TQComboBox compact(true, &window);
    compact.setGeometry(16, 104, 70, 32);
    compact.insertItem("Short");
    compact.insertItem("Second");
    window.show();
    app.processEvents();

    if (!validGeometry(&editable, style, "editable") ||
        !validGeometry(&fixed, style, "fixed") ||
        !validGeometry(&compact, style, "compact")) return 3;
    const TQSize content(80, 20);
    const TQSize recommended = style->sizeFromContents(TQStyle::CT_ComboBox, &editable, content);
    const TQSize expectedEditable(TQApplication::scaleUiDimension(42) + content.width(),
                                 TQApplication::scaleUiDimension(10) + content.height());
    const TQSize fixedRecommended = style->sizeFromContents(TQStyle::CT_ComboBox, &fixed, content);
    const TQSize expectedFixed(TQApplication::scaleUiDimension(38) + content.width(),
                              TQApplication::scaleUiDimension(10) + content.height());
    if (recommended != expectedEditable || fixedRecommended != expectedFixed) {
        fprintf(stderr, "Keramik combo sizeFromContents editable=%dx%d fixed=%dx%d\n",
                recommended.width(), recommended.height(),
                fixedRecommended.width(), fixedRecommended.height());
        return 4;
    }

    const char *capture = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normal = TQPixmap::grabWidget(&editable);
    editable.setEnabled(false);
    app.processEvents();
    const TQPixmap disabled = TQPixmap::grabWidget(&editable);
    editable.setEnabled(true);
    if (normal.isNull() || disabled.isNull()) return 5;
    if (capture && *capture &&
        (!normal.save(TQString::fromLatin1("%1/combo-normal.png").arg(capture), "PNG") ||
         !disabled.save(TQString::fromLatin1("%1/combo-disabled.png").arg(capture), "PNG"))) return 6;

    TQRect arrow = subcontrol(style, &editable, TQStyle::SC_ComboBoxArrow);
    click(app, editable, arrow);
    TQListBox *list = editable.listBox();
    if (!list || !list->isVisible()) return 7;
    TQRect first = list->itemRect(list->item(0));
    TQRect second = list->itemRect(list->item(1));
    TQRect third = list->itemRect(list->item(2));
    if (first.isEmpty() || second.isEmpty() || third.isEmpty() ||
        first.bottom() >= second.top() || second.bottom() >= third.top() ||
        !list->rect().contains(first.topLeft()) || !list->rect().contains(third.bottomRight()) ||
        list->itemAt(second.center()) != list->item(1)) return 8;
    const TQPixmap popup = TQPixmap::grabWidget(list);
    if (popup.isNull() || (capture && *capture &&
        !popup.save(TQString::fromLatin1("%1/combo-popup.png").arg(capture), "PNG"))) return 9;
    click(app, *list, second);
    if (editable.currentItem() != 1 || editable.currentText() != "Second choice") return 10;

    fixed.setCurrentItem(0);
    TQKeyEvent comboDown(TQEvent::KeyPress, TQt::Key_Down, 0, TQt::NoButton);
    TQApplication::sendEvent(&fixed, &comboDown);
    app.sendPostedEvents();
    app.processEvents();
    if (fixed.currentItem() != 1 || fixed.currentText() != "Second choice") {
        fprintf(stderr, "Keramik combo keyboard navigation did not select the next item: index=%d text=%s\n",
                fixed.currentItem(), fixed.currentText().latin1());
        return 14;
    }

    TQApplication::setReverseLayout(true);
    TQComboBox rtl(true, &window);
    rtl.setGeometry(16, 148, 280, 32);
    rtl.insertItem("First choice");
    rtl.insertItem("Second choice");
    rtl.show();
    app.processEvents();
    if (!validGeometry(&rtl, style, "rtl-logical")) return 11;
    TQRect rtlArrow = TQStyle::visualRect(subcontrol(style, &rtl, TQStyle::SC_ComboBoxArrow), &rtl);
    if (!rtl.rect().contains(rtlArrow.topLeft()) || !rtl.rect().contains(rtlArrow.bottomRight())) return 12;
    click(app, rtl, rtlArrow);
    if (!rtl.listBox() || !rtl.listBox()->isVisible()) return 13;

    printf("style=Keramik module=%s sizeHint=%dx%d editable-selection=1 fixed-keyboard=Down popup-rows=valid rtl-click=open\n",
           pluginPath, recommended.width(), recommended.height());
    return 0;
}
