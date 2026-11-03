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
#include <stdio.h>
#include <stdlib.h>

static int expectedScaled(int value, int numerator)
{
    return (value * numerator + 2) / 4;
}

int main(int argc, char **argv)
{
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

    printf("margin=%d spacing=%d messagebox-content=%dx%d\n", margin, spacing,
           contents->width(), contents->height());
    delete dialog;
    return 0;
}
