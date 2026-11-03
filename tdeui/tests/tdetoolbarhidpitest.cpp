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
#include <tqimage.h>
#include <tqstyle.h>
#include <tqwidget.h>
#include <tqevent.h>
#include <tqpoint.h>
#include <tqpaintdevice.h>
#include <X11/Xlib.h>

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

static bool saveStateCapture(const char *directory, const char *name,
                             const TQPixmap &pixmap)
{
    if (!directory || !*directory)
        return true;
    const TQString path = TQString::fromLatin1("%1/%2.png").arg(directory).arg(name);
    return pixmap.save(path, "PNG");
}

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
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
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

    themeButton.setFocusPolicy(TQWidget::StrongFocus);
    window.setActiveWindow();
    themeButton.setFocus();
    XSetInputFocus(TQPaintDevice::x11AppDisplay(), themeButton.winId(),
                   RevertToParent, CurrentTime);
    XSync(TQPaintDevice::x11AppDisplay(), False);
    app.processEvents();
    if (!themeButton.hasFocus()) {
        fprintf(stderr, "private X server did not deliver toolbar button focus\n");
        return 8;
    }
    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normalState = TQPixmap::grabWidget(&themeButton);
    themeButton.setDown(true);
    app.processEvents();
    const TQPixmap pressedState = TQPixmap::grabWidget(&themeButton);
    themeButton.setDown(false);
    TQEvent enterEvent(TQEvent::Enter);
    TQApplication::sendEvent(&themeButton, &enterEvent);
    app.processEvents();
    const TQPixmap hoverState = TQPixmap::grabWidget(&themeButton);
    TQEvent leaveEvent(TQEvent::Leave);
    TQApplication::sendEvent(&themeButton, &leaveEvent);
    themeButton.setEnabled(false);
    app.processEvents();
    const TQPixmap disabledState = TQPixmap::grabWidget(&themeButton);
    themeButton.setEnabled(true);
    window.setActiveWindow();
    themeButton.setFocus();
    XSetInputFocus(TQPaintDevice::x11AppDisplay(), themeButton.winId(),
                   RevertToParent, CurrentTime);
    XSync(TQPaintDevice::x11AppDisplay(), False);
    app.processEvents();
    const TQPixmap focusState = TQPixmap::grabWidget(&themeButton);
    if (normalState.isNull() || pressedState.isNull() || hoverState.isNull() ||
        disabledState.isNull() || focusState.isNull() ||
        changedPixels(normalState, pressedState) <= 0 ||
        changedPixels(normalState, hoverState) <= 0 ||
        changedPixels(normalState, disabledState) <= 0 ||
        !saveStateCapture(captureDirectory, "normal", normalState) ||
        !saveStateCapture(captureDirectory, "pressed", pressedState) ||
        !saveStateCapture(captureDirectory, "hover", hoverState) ||
        !saveStateCapture(captureDirectory, "disabled", disabledState) ||
        !saveStateCapture(captureDirectory, "focus", focusState)) {
        fprintf(stderr, "toolbar button state did not paint distinctly or capture failed\n");
        return 5;
    }

    themeButton.setToggleButton(true);
    const TQPoint clickPoint = themeButton.rect().center();
    TQMouseEvent pressEvent(TQEvent::MouseButtonPress, clickPoint,
                            TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(&themeButton, &pressEvent);
    TQMouseEvent releaseEvent(TQEvent::MouseButtonRelease, clickPoint,
                              TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&themeButton, &releaseEvent);
    app.processEvents();
    if (!themeButton.isOn()) {
        fprintf(stderr, "toolbar button did not toggle after a real mouse click\n");
        return 6;
    }
    const TQPixmap toggledState = TQPixmap::grabWidget(&themeButton);
    if (!saveStateCapture(captureDirectory, "toggled", toggledState)) {
        fprintf(stderr, "could not save toggled toolbar button capture\n");
        return 7;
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
