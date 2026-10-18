/*
 * This file is part of the Trinity Desktop Environment.
 *
 * Copyright (C) 2026 The Trinity Desktop Project
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#include <stdio.h>
#include <string.h>

#include <tdeapplication.h>
#include <tdecmdlineargs.h>
#include <tdehtml_part.h>
#include <kcombobox.h>
#include <tqapplication.h>
#include <tqcombobox.h>
#include <tqlistbox.h>
#include <tqvariant.h>
#include <tqwidget.h>
#include <tqwidgetlist.h>

#include <kurl.h>

static bool widgetsHaveExpectedSelection(int comboIndex, const char *comboText,
                                         int comboCount, int listCount,
                                         bool listSelection)
{
    bool foundCombo = false;
    int foundLists = 0;
    bool matches = true;
    TQWidgetList *widgets = TQApplication::allWidgets();
    for (TQWidgetListIt it(*widgets); it.current(); ++it) {
        TQWidget *widget = it.current();
        if (!widget->name() || strcmp(widget->name(), "__tdehtml"))
            continue;

        if (TQComboBox *combo = tqt_cast<TQComboBox *>(widget)) {
            foundCombo = true;
            const TQString currentText = combo->currentText();
            const bool textMatches = comboText[0] ?
                currentText == TQString::fromLatin1(comboText) : currentText.isEmpty();
            if (combo->currentItem() != comboIndex ||
                !textMatches ||
                combo->count() != comboCount)
                fprintf(stderr, "combo state: index=%d text=%s count=%d; expected %d/%s/%d\n",
                        combo->currentItem(),
                        currentText.isEmpty() ? "(empty)" : currentText.latin1(), combo->count(),
                        comboIndex, comboText, comboCount);
            if (combo->currentItem() != comboIndex ||
                !textMatches ||
                combo->count() != comboCount)
                matches = false;
        }
        else if (TQListBox *list = tqt_cast<TQListBox *>(widget)) {
            ++foundLists;
            if (list->count() != listCount || list->isSelected(0) != listSelection ||
                list->isSelected(1))
                fprintf(stderr, "list state: count=%d selected=%d/%d; expected %d/%d/0\n",
                        list->count(), list->isSelected(0), list->isSelected(1),
                        listCount, listSelection);
            if (list->count() != listCount || list->isSelected(0) != listSelection ||
                list->isSelected(1))
                matches = false;
        }
    }
    delete widgets;
    return foundCombo && foundLists == 2 && matches;
}

static bool checkScript(TDEHTMLPart &part, const char *script, const char *expected,
                        const char *description)
{
    const TQVariant result = part.executeScript(script);
    if (result.toString() == expected)
        return true;
    fprintf(stderr, "%s: expected %s, got %s\n", description, expected,
            result.toString().latin1());
    return false;
}

int main(int argc, char **argv)
{
    TDEApplication::disableAutoDcopRegistration();
    TDECmdLineArgs::init(argc, argv, "tdehtmlrenderselectnoselectiontest", 0, 0, 0, 0);
    TDEApplication app;

    KComboBox legacyLookup(false);
    legacyLookup.insertItem("one");
    legacyLookup.insertItem("two");
    legacyLookup.setCurrentItem(1);
    legacyLookup.setCurrentItem(TQString::fromLatin1("missing"), false);
    if (legacyLookup.currentItem() != 1 || legacyLookup.currentText() != "two") {
        fprintf(stderr, "failed KComboBox text lookup changed current selection\n");
        return 1;
    }

    TDEHTMLPart part;
    part.setJScriptEnabled(true);
    part.begin(KURL("about:blank"));
    part.write("<html><body>"
               "<select id='drop'><option>one</option><option>two</option>"
               "<option>three</option></select>"
               "<select id='list' size='2'><option>one</option><option>two</option></select>"
               "<select id='multi' multiple size='2'><option>one</option>"
               "<option>two</option></select></body></html>");
    part.end();

    if (!checkScript(part,
            "var d=document.getElementById('drop');"
            "var l=document.getElementById('list');"
            "var m=document.getElementById('multi');"
            "d.selectedIndex=1; l.selectedIndex=1; m.options[1].selected=true;"
            "d.selectedIndex=-1; l.selectedIndex=-1; m.selectedIndex=-1;"
            "d.selectedIndex+','+l.selectedIndex+','+m.selectedIndex;",
            "-1,-1,-1", "clearing select selections")) {
        return 1;
    }
    app.processEvents(50);
    if (!widgetsHaveExpectedSelection(-1, "", 3, 2, false)) {
        fprintf(stderr, "native widgets did not represent the empty selection\n");
        return 1;
    }

    if (!checkScript(part,
            "d.remove(1); l.remove(1); m.remove(1);"
            "d.selectedIndex+','+l.selectedIndex+','+m.selectedIndex+','+"
            "d.options.length+','+l.options.length+','+m.options.length;",
            "0,-1,-1,2,1,1", "removing options without a selection")) {
        return 1;
    }
    app.processEvents(50);
    if (!widgetsHaveExpectedSelection(0, "one", 2, 1, false)) {
        fprintf(stderr, "option removal did not synchronize the selected fallback\n");
        return 1;
    }

    if (!checkScript(part,
            "var o=document.createElement('option'); o.text='new'; d.add(o);"
            "d.selectedIndex+','+d.options.length;",
            "0,3", "inserting an option after the fallback selection")) {
        return 1;
    }
    app.processEvents(50);
    if (!widgetsHaveExpectedSelection(0, "one", 3, 1, false)) {
        fprintf(stderr, "option insertion lost the selected fallback state\n");
        return 1;
    }

    if (!checkScript(part,
            "d.selectedIndex=0; l.selectedIndex=0; m.options[0].selected=true;"
            "d.selectedIndex+','+l.selectedIndex+','+m.selectedIndex;",
            "0,0,0", "restoring a selection")) {
        return 1;
    }
    app.processEvents(50);
    if (!widgetsHaveExpectedSelection(0, "one", 3, 1, true)) {
        fprintf(stderr, "selection restoration did not update native widgets\n");
        return 1;
    }

    return 0;
}
