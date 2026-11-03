/****************************************************************************
 * KMessageBox HiDPI layout hints
 *
 * Copyright (C) 2026 Trinity Desktop Project
 ****************************************************************************/

#include <kdialog.h>
#include <kdialogbase.h>
#include <tdemessagebox.h>
#include <tdeinstance.h>
#include <tqapplication.h>
#include <tqlayout.h>
#include <tqvbox.h>
#include <tqpushbutton.h>
#include <tqpixmap.h>
#include <tqimage.h>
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

static int expectedScaled(int value, int numerator)
{
    return (value * numerator + 2) / 4;
}

int main(int argc, char **argv)
{
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
    TQApplication app(argc, argv);
    TDEInstance instance("kmessageboxhidpitest");
    const int numerator = argc > 1 ? (int)(atof(argv[1]) * 4.0 + 0.5) : 4;
    const int margin = KDialog::marginHint();
    const int spacing = KDialog::spacingHint();
    if (margin != expectedScaled(11, numerator) ||
        spacing != expectedScaled(6, numerator)) {
        fprintf(stderr, "dialog hints=%d,%d expected=%d,%d\n", margin, spacing,
                expectedScaled(11, numerator), expectedScaled(6, numerator));
        return 1;
    }

    KDialogBase *dialog = new KDialogBase(0, "messageBox", false,
        "HiDPI dialog", KDialogBase::Ok, KDialogBase::Ok, true);
    TQPixmap icon(16, 16);
    icon.fill(TQt::blue);
    KMessageBox::createKMessageBox(dialog, icon, "A message with a measured layout.",
        TQStringList(), TQString::null, 0, KMessageBox::NoExec);

    TQVBox *contents = static_cast<TQVBox *>(dialog->mainWidget());
    if (!contents || contents->margin() != margin || !contents->layout() ||
        contents->layout()->spacing() != spacing * 2) {
        fprintf(stderr, "messagebox layout margin=%d spacing=%d expected=%d,%d\n",
                contents ? contents->margin() : -1,
                contents && contents->layout() ? contents->layout()->spacing() : -1,
                margin, spacing * 2);
        delete dialog;
        return 2;
    }
    dialog->resize(dialog->sizeHint());
    dialog->show();
    app.processEvents();
    if (!dialog->isVisible() || contents->width() <= 0 || contents->height() <= 0) {
        fprintf(stderr, "messagebox content did not receive visible geometry\n");
        delete dialog;
        return 3;
    }

    TQPushButton *okButton = dialog->actionButton(KDialogBase::Ok);
    if (!okButton || okButton->width() <= 0 || okButton->height() <= 0) {
        fprintf(stderr, "KMessageBox OK button has no visible geometry\n");
        delete dialog;
        return 4;
    }
    const TQRect buttonRect(okButton->mapTo(dialog, TQPoint(0, 0)), okButton->size());
    if (!dialog->rect().contains(buttonRect)) {
        fprintf(stderr, "KMessageBox button lies outside dialog: %d,%d %dx%d in %dx%d\n",
                buttonRect.x(), buttonRect.y(), buttonRect.width(), buttonRect.height(),
                dialog->width(), dialog->height());
        delete dialog;
        return 5;
    }

    const char *captureDirectory = getenv("TDE_HIDPI_CAPTURE_DIR");
    const TQPixmap normalDialog = TQPixmap::grabWidget(dialog);
    const TQPixmap normalButton = TQPixmap::grabWidget(okButton);
    okButton->setDown(true);
    app.processEvents();
    const TQPixmap pressedButton = TQPixmap::grabWidget(okButton);
    okButton->setDown(false);
    TQEvent enterEvent(TQEvent::Enter);
    TQApplication::sendEvent(okButton, &enterEvent);
    app.processEvents();
    const TQPixmap hoverButton = TQPixmap::grabWidget(okButton);
    TQEvent leaveEvent(TQEvent::Leave);
    TQApplication::sendEvent(okButton, &leaveEvent);
    okButton->setEnabled(false);
    app.processEvents();
    const TQPixmap disabledButton = TQPixmap::grabWidget(okButton);
    okButton->setEnabled(true);
    okButton->setFocus();
    XSetInputFocus(TQPaintDevice::x11AppDisplay(), okButton->winId(),
                   RevertToParent, CurrentTime);
    XSync(TQPaintDevice::x11AppDisplay(), False);
    app.processEvents();
    const TQPixmap focusButton = TQPixmap::grabWidget(okButton);
    if (normalDialog.isNull() || normalButton.isNull() || pressedButton.isNull() ||
        hoverButton.isNull() || disabledButton.isNull() || focusButton.isNull() ||
        changedPixels(normalButton, pressedButton) <= 0 ||
        changedPixels(normalButton, disabledButton) <= 0 ||
        !saveStateCapture(captureDirectory, "dialog", normalDialog) ||
        !saveStateCapture(captureDirectory, "button-normal", normalButton) ||
        !saveStateCapture(captureDirectory, "button-pressed", pressedButton) ||
        !saveStateCapture(captureDirectory, "button-hover", hoverButton) ||
        !saveStateCapture(captureDirectory, "button-disabled", disabledButton) ||
        !saveStateCapture(captureDirectory, "button-focus", focusButton)) {
        fprintf(stderr, "KMessageBox button state paint/capture failed; diffs normal-to-pressed=%d normal-to-hover=%d normal-to-disabled=%d capture=%s\n",
                changedPixels(normalButton, pressedButton),
                changedPixels(normalButton, hoverButton),
                changedPixels(normalButton, disabledButton),
                captureDirectory ? captureDirectory : "(none)");
        delete dialog;
        return 6;
    }

    const TQPoint clickPoint = okButton->rect().center();
    TQMouseEvent pressEvent(TQEvent::MouseButtonPress, clickPoint,
                            TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(okButton, &pressEvent);
    TQMouseEvent releaseEvent(TQEvent::MouseButtonRelease, clickPoint,
                              TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(okButton, &releaseEvent);
    app.processEvents();
    if (dialog->isVisible()) {
        fprintf(stderr, "KMessageBox did not close after clicking OK\n");
        delete dialog;
        return 7;
    }

    printf("margin=%d spacing=%d messagebox-content=%dx%d\n", margin, spacing,
           contents->width(), contents->height());
    delete dialog;
    return 0;
}
