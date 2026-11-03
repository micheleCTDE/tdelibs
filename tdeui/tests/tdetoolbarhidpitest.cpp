/*
 * Copyright (c) 2026 Trinity Desktop Project
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <tqapplication.h>
#include <tdeinstance.h>
#include <tdetoolbar.h>
#include <tdetoolbarbutton.h>
#include <tdeglobal.h>
#include <tdeglobalsettings.h>
#include <tqfontmetrics.h>
#include <tqpixmap.h>
#include <tqstyle.h>
#include <tqwidget.h>

#include <stdio.h>

class TestToolBarButton : public TDEToolBarButton
{
public:
    TestToolBarButton(const TQString &icon, int id, TQWidget *parent,
                      const char *name, const TQString &text, TDEInstance *instance)
        : TDEToolBarButton(icon, id, parent, name, text, instance)
    {
    }

    TestToolBarButton(const TQPixmap &pixmap, int id, TQWidget *parent,
                      const char *name, const TQString &text)
        : TDEToolBarButton(pixmap, id, parent, name, text)
    {
    }

    TQSize measuredSizeHint() const { return sizeHint(); }
};

static TQSize expectedButtonSize(TestToolBarButton &button, const TQSize &contents)
{
    return button.style().sizeFromContents(TQStyle::CT_ToolButton, &button, contents)
        .expandedTo(TQApplication::globalStrut());
}

int main(int argc, char **argv)
{
    TQApplication app(argc, argv);
    TDEInstance instance("tdetoolbarhidpitest");
    TQWidget window;

    TDEToolBar iconToolbar(&window, "mainToolBar", false, false);
    iconToolbar.setIconSize(22);
    iconToolbar.setIconText(TDEToolBar::IconOnly);
    TestToolBarButton themeButton("folder", 1, &iconToolbar, "themeIcon",
                                  "Folder", &instance);
    window.show();
    iconToolbar.show();
    themeButton.show();
    app.processEvents();
    const TQPixmap themePixmap = themeButton.iconSet().pixmap(
        TQIconSet::Small, TQIconSet::Normal);
    if (themePixmap.isNull()) {
        fprintf(stderr, "theme icon could not be loaded\n");
        return 1;
    }
    const TQSize expectedTheme = expectedButtonSize(
        themeButton, TQSize(themePixmap.width(), themePixmap.height()));
    if (themeButton.measuredSizeHint() != expectedTheme) {
        fprintf(stderr, "theme icon %dx%d, button hint %dx%d, expected %dx%d\n",
                themePixmap.width(), themePixmap.height(), themeButton.measuredSizeHint().width(),
                themeButton.measuredSizeHint().height(), expectedTheme.width(), expectedTheme.height());
        return 2;
    }

    TQPixmap customPixmap(16, 10);
    customPixmap.fill(TQt::red);
    TestToolBarButton customButton(customPixmap, 2, &iconToolbar, "customIcon",
                                   "Custom");
    const TQPixmap actualCustomPixmap = customButton.iconSet().pixmap(
        TQIconSet::Small, TQIconSet::Normal);
    const TQSize expectedCustom = expectedButtonSize(customButton, TQSize(22, 22));
    if (actualCustomPixmap.size() != TQSize(16, 10) ||
        customButton.measuredSizeHint() != expectedCustom) {
        fprintf(stderr, "custom icon %dx%d, button hint %dx%d, expected %dx%d\n",
                actualCustomPixmap.width(), actualCustomPixmap.height(),
                customButton.measuredSizeHint().width(), customButton.measuredSizeHint().height(),
                expectedCustom.width(), expectedCustom.height());
        return 4;
    }

    TDEToolBar textToolbar(&window, "textToolBar", false, false);
    textToolbar.setIconSize(22);
    textToolbar.setIconText(TDEToolBar::IconTextRight);
    TestToolBarButton textButton("folder", 2, &textToolbar, "textIcon",
                                 "Open", &instance);
    textToolbar.show();
    textButton.show();
    app.processEvents();
    const TQPixmap textPixmap = textButton.iconSet().pixmap(
        TQIconSet::Small, TQIconSet::Normal);
    const TQFontMetrics fm(TDEGlobalSettings::toolBarFont());
    const int gap = TQApplication::scaleUiDimension(4);
    const TQSize expectedText = expectedButtonSize(textButton,
        TQSize(textPixmap.width() + fm.width(textButton.textLabel()) + gap,
              textPixmap.height()));
    if (textButton.measuredSizeHint() != expectedText) {
        fprintf(stderr, "text button hint %dx%d, expected %dx%d\n",
                textButton.measuredSizeHint().width(), textButton.measuredSizeHint().height(),
                expectedText.width(), expectedText.height());
        return 3;
    }

    printf("theme=%dx%d button=%dx%d custom=%dx%d text-button=%dx%d gap=%d\n",
           themePixmap.width(), themePixmap.height(), themeButton.measuredSizeHint().width(),
           themeButton.measuredSizeHint().height(), customButton.measuredSizeHint().width(),
           customButton.measuredSizeHint().height(), textButton.measuredSizeHint().width(),
           textButton.measuredSizeHint().height(), gap);
    return 0;
}
