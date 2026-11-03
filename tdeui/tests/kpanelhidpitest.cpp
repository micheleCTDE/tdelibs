/*
 * Copyright (c) 2026 Trinity Desktop Project
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <tqapplication.h>
#include <tdeapplication.h>
#include <kpanelextension.h>

#include <stdio.h>

class TestPanelExtension : public KPanelExtension
{
public:
    TestPanelExtension()
        : KPanelExtension(TQString::fromLatin1("kpanelhidpitest"), Stretch)
    {
    }

    int pixels(Size size, int customSize)
    {
        setSize(size, customSize);
        return sizeInPixels();
    }
};

int main(int argc, char **argv)
{
    TDEApplication app(argc, argv, "kpanelhidpitest", false);
    TestPanelExtension panel;
    const int presets[] = { 24, 30, 46, 58 };
    const KPanelExtension::Size sizes[] = {
        KPanelExtension::SizeTiny,
        KPanelExtension::SizeSmall,
        KPanelExtension::SizeNormal,
        KPanelExtension::SizeLarge
    };

    for (unsigned int i = 0; i < sizeof(presets) / sizeof(presets[0]); ++i) {
        const int actual = panel.pixels(sizes[i], 37);
        const int expected = TQApplication::scaleUiDimension(presets[i]);
        if (actual != expected) {
            fprintf(stderr, "FAIL preset %d: expected %d, got %d\n",
                    presets[i], expected, actual);
            return 1;
        }
    }

    if (panel.pixels(KPanelExtension::SizeCustom, 37) != 37) {
        fprintf(stderr, "FAIL custom panel thickness was scaled\n");
        return 1;
    }

    puts("PASS: predefined panel sizes scale; custom thickness is preserved");
    return 0;
}
