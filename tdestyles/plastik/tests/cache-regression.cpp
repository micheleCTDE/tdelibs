/*
 *  Copyright (c) 2026 Trinity Desktop Project
 *
 *  This file is released under the GNU General Public License version 2.
 */

#include "../plastik.h"

#include <tqapplication.h>
#include <tqimage.h>
#include <tqpainter.h>
#include <tqpushbutton.h>
#include <tqpixmap.h>
#include <tqscrollbar.h>
#include <tqstylefactory.h>
#include <tqstringlist.h>

#include <cstdlib>
#include <cstring>
#include <iostream>

class PlastikCacheTestAccess
{
public:
    static void setCacheCost(PlastikStyle &style, int cost)
    {
        style.pixmapCache->setMaxCost(cost);
    }

    static bool gradientKeysCollide(const TQColor &c1, const TQColor &c2a,
                                    const TQColor &c2b)
    {
        PlastikStyle::CacheEntry a(PlastikStyle::cGradientTile, 0, 8,
                                   c1.rgb(), c2a.rgb(), true);
        PlastikStyle::CacheEntry b(PlastikStyle::cGradientTile, 0, 8,
                                   c1.rgb(), c2b.rgb(), true);
        return a.key() == b.key();
    }

    static void renderGradient(PlastikStyle &style, TQPainter *painter,
                               const TQRect &rect, const TQColor &c1,
                               const TQColor &c2, bool horizontal)
    {
        style.renderGradient(painter, rect, c1, c2, horizontal);
    }

    static void renderContour(PlastikStyle &style, TQPainter *painter,
                              const TQRect &rect, int variant = 0)
    {
        const TQColor background((variant * 47) % 256,
                                (variant * 83) % 256,
                                (variant * 131) % 256);
        style.renderContour(painter, rect, background, background.light(150),
            PlastikStyle::Draw_Left | PlastikStyle::Draw_Right |
            PlastikStyle::Draw_Top | PlastikStyle::Draw_Bottom |
            PlastikStyle::Draw_AlphaBlend |
            PlastikStyle::Round_UpperLeft | PlastikStyle::Round_UpperRight |
            PlastikStyle::Round_BottomLeft | PlastikStyle::Round_BottomRight);
    }
};

static TQImage gradientImage(PlastikStyle &style, const TQColor &c1,
                             const TQColor &c2)
{
    TQPixmap pixmap(10, 8);
    pixmap.fill(TQt::white);
    TQPainter painter(&pixmap);
    PlastikCacheTestAccess::renderGradient(style, &painter,
        TQRect(0, 0, 10, 8), c1, c2, true);
    painter.end();
    return pixmap.convertToImage();
}

static int runCollision()
{
    const TQColor firstEnd("#112233");
    const TQColor secondEnd("#112633");
    const TQColor start("#203040");
    if (!PlastikCacheTestAccess::gradientKeysCollide(start, firstEnd, secondEnd)) {
        std::cerr << "test setup error: gradient keys do not collide\n";
        return 2;
    }

    PlastikStyle reusedStyle;
    const TQImage first = gradientImage(reusedStyle, start, firstEnd);
    const TQImage afterCollision = gradientImage(reusedStyle, start, secondEnd);

    PlastikStyle freshStyle;
    const TQImage expected = gradientImage(freshStyle, start, secondEnd);
    if (afterCollision.pixel(0, 7) != expected.pixel(0, 7) ||
        afterCollision.pixel(0, 7) == first.pixel(0, 7)) {
        std::cerr << "cache collision reused the wrong gradient endpoint\n";
        return 1;
    }
    return 0;
}

static int runRejectedGradient()
{
    PlastikStyle style;
    TQPixmap pixmap(6000, 10);
    pixmap.fill(TQt::white);
    TQPainter painter(&pixmap);
    PlastikCacheTestAccess::renderGradient(style, &painter, TQRect(0, 0, 6000, 10),
                         TQColor("#203040"), TQColor("#112233"), false);
    painter.end();
    return 0;
}

static int runRejectedPixel()
{
    PlastikStyle style;
    PlastikCacheTestAccess::setCacheCost(style, 0);
    TQPixmap pixmap(4, 4);
    pixmap.fill(TQt::white);
    TQPainter painter(&pixmap);
    PlastikCacheTestAccess::renderContour(style, &painter, TQRect(0, 0, 4, 4));
    painter.end();
    return 0;
}

static int runEviction()
{
    PlastikStyle style;
    PlastikCacheTestAccess::setCacheCost(style, 8);
    TQPixmap pixmap(8, 8);
    pixmap.fill(TQt::white);
    TQPainter painter(&pixmap);
    for (int i = 0; i < 32; ++i) {
        PlastikCacheTestAccess::renderContour(style, &painter,
            TQRect(i % 8, (i / 8) % 8, 4, 4), i);
    }
    painter.end();
    PlastikCacheTestAccess::setCacheCost(style, 0);
    return 0;
}

static int runPluginIntegration(TQApplication &application, const TQString &pluginRoot)
{
    TQStringList paths;
    paths << pluginRoot;
    TQApplication::setLibraryPaths(paths);
    TQStyle *style = TQStyleFactory::create("Plastik");
    if (!style) {
        std::cerr << "TQStyleFactory did not load the built Plastik plugin\n";
        return 1;
    }
    application.setStyle(style);
    TQPushButton button(TQString::fromLatin1("Plastik cache integration"), nullptr);
    TQScrollBar scrollbar(TQt::Vertical, nullptr);
    scrollbar.setRange(0, 1000);
    scrollbar.setValue(500);
    button.resize(180, 42);
    scrollbar.resize(20, 220);
    button.show();
    scrollbar.show();
    application.processEvents();
    scrollbar.setValue(900);
    application.processEvents();
    button.hide();
    scrollbar.hide();
    application.processEvents();
    return 0;
}

int main(int argc, char **argv)
{
    TQApplication application(argc, argv);
    if (argc == 3 && !std::strcmp(argv[1], "plugin-integration"))
        return runPluginIntegration(application, argv[2]);
    if (argc != 2) {
        std::cerr << "usage: plastik-cache-regression CASE\n";
        return 2;
    }
    if (!std::strcmp(argv[1], "collision")) return runCollision();
    if (!std::strcmp(argv[1], "reject-gradient")) return runRejectedGradient();
    if (!std::strcmp(argv[1], "reject-pixel")) return runRejectedPixel();
    if (!std::strcmp(argv[1], "eviction")) return runEviction();
    std::cerr << "unknown test case: " << argv[1] << '\n';
    return 2;
}
