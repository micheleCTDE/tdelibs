#include <kiconloader.h>
#include <tqdatetime.h>
#include <stdio.h>
#include <tdeapplication.h>
#include <tdeinstance.h>
#include <tqapplication.h>
#include <tqimage.h>
#include <tqwidget.h>
#include <stdlib.h>
#include <kdebug.h>
#include <tdeconfig.h>
#include <tdestandarddirs.h>
#include <sys/stat.h>
#include <twin.h>
#include <config.h>
#include "hidpi_private_runner_guard.h"

static bool createHiDPIIconTheme(TDEInstance *instance, char *icon16Path,
                                char *icon32Path, size_t pathSize)
{
  const char *tmpdir = getenv("TMPDIR");
  if (!tmpdir || !tmpdir[0]) tmpdir = "/tmp";
  char iconRoot[4096];
  char themeRoot[4096];
  char apps16[4096];
  char apps32[4096];
  char scalableApps[4096];
  char indexPath[4096];
  snprintf(iconRoot, sizeof(iconRoot), "%s/icons", tmpdir);
  snprintf(themeRoot, sizeof(themeRoot), "%s/tde-hidpi-test", iconRoot);
  snprintf(apps16, sizeof(apps16), "%s/16x16/apps", themeRoot);
  snprintf(apps32, sizeof(apps32), "%s/32x32/apps", themeRoot);
  snprintf(scalableApps, sizeof(scalableApps), "%s/scalable/apps", themeRoot);
  snprintf(indexPath, sizeof(indexPath), "%s/index.theme", themeRoot);
  snprintf(icon16Path, pathSize, "%s/scale-source.png", apps16);
  snprintf(icon32Path, pathSize, "%s/scale-source.png", apps32);

  if (mkdir(iconRoot, 0700) || mkdir(themeRoot, 0700) ||
      mkdir((TQString(themeRoot) + "/16x16").latin1(), 0700) ||
      mkdir((TQString(themeRoot) + "/32x32").latin1(), 0700) ||
      mkdir((TQString(themeRoot) + "/scalable").latin1(), 0700) ||
      mkdir(apps16, 0700) || mkdir(apps32, 0700) ||
      mkdir(scalableApps, 0700)) {
    fprintf(stderr, "could not create temporary icon theme directories\n");
    return false;
  }

  FILE *index = fopen(indexPath, "w");
  if (!index) return false;
  fprintf(index,
          "[Icon Theme]\nName=TDE HiDPI Test\nComment=Temporary test theme\n"
          "Directories=16x16/apps,32x32/apps,scalable/apps\n"
          "DesktopDefault=16\nToolbarDefault=16\nMainToolbarDefault=16\n"
          "SmallDefault=16\nPanelDefault=16\n\n"
          "[16x16/apps]\nSize=16\nContext=Applications\nType=Fixed\n\n"
          "[32x32/apps]\nSize=32\nContext=Applications\nType=Fixed\n\n"
          "[scalable/apps]\nSize=16\nMinSize=16\nMaxSize=64\n"
          "Context=Applications\nType=Scalable\n");
  fclose(index);

  TQImage image16(16, 16, 32);
  TQImage image32(32, 32, 32);
  image16.fill(0xffff0000);
  image32.fill(0xff0000ff);
  const TQString xapp16Path = TQString(apps16) + "/xapp.png";
  const TQString xapp32Path = TQString(apps32) + "/xapp.png";
  if (!image16.save(icon16Path, "PNG") || !image32.save(icon32Path, "PNG") ||
      !image16.save(xapp16Path, "PNG") || !image32.save(xapp32Path, "PNG"))
    return false;

  const TQString animationDir16 = TQString(apps16) + "/scale-animation";
  const TQString animationDir32 = TQString(apps32) + "/scale-animation";
  if (mkdir(animationDir16.latin1(), 0700) || mkdir(animationDir32.latin1(), 0700))
    return false;
  for (int i = 1; i <= 2; ++i) {
    const TQString frame = TQString("/000%1.png").arg(i);
    if (!(i == 1 ? image32 : image16).save(animationDir16 + frame, "PNG") ||
        !(i == 1 ? image32 : image16).save(animationDir32 + frame, "PNG"))
      return false;
  }

  FILE *movie = fopen((TQString(apps16) + "/scale-movie.mng").latin1(), "w");
  if (!movie) return false;
  fclose(movie);
  movie = fopen((TQString(apps32) + "/scale-movie.mng").latin1(), "w");
  if (!movie) return false;
  fclose(movie);

#ifdef HAVE_LIBART
  FILE *svg = fopen((TQString(scalableApps) + "/scale-vector.svg").latin1(), "w");
  if (!svg) return false;
  fputs("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"64\">"
        "<rect width=\"64\" height=\"64\" fill=\"#00ff00\"/></svg>", svg);
  fclose(svg);
#endif

  instance->dirs()->addResourceDir("icon", iconRoot);
  TDEConfig *config = instance->config();
  config->setGroup("Icons");
  config->writeEntry("Theme", "tde-hidpi-test");
  config->setGroup("DesktopIcons");
  config->writeEntry("Size", 16);
  config->writeEntry("DoublePixels", true);
  config->sync();
  TDEIconTheme::reconfigure();
  return true;
}

static int checkHiDPIIconSizes(TDEIconLoader *loader,
                              const char *icon16Path, const char *icon32Path,
                              WId testWindow)
{
  const bool use32PixelSource = TQApplication::uiScaleFactor() != 1.0;
  const int expectedSize = TQApplication::scaleUiDimension(16);
  const TQString selectedPath = loader->iconPath("scale-source", -16, true);
  const char *expectedSource = use32PixelSource ? icon32Path : icon16Path;
  if (selectedPath != TQString::fromLatin1(expectedSource)) {
    fprintf(stderr, "icon resolution selection mismatch: got %s, expected %s\n",
            selectedPath.latin1(), expectedSource);
    return 1;
  }

  TQPixmap themeLoad = loader->loadIcon("scale-source", TDEIcon::NoGroup, 16,
                                        TDEIcon::DefaultState, 0, true);
  TQPixmap repeatedLoad = loader->loadIcon("scale-source", TDEIcon::NoGroup, 16,
                                           TDEIcon::DefaultState, 0, true);
  TQPixmap userLoad = loader->loadIcon(icon16Path, TDEIcon::User, 16,
                                       TDEIcon::DefaultState, 0, true);
  TQPixmap nativeLoad = loader->loadIcon(icon16Path, TDEIcon::User, 0,
                                         TDEIcon::DefaultState, 0, true);
  TQPixmap doublePixelsLoad = loader->loadIcon("scale-source", TDEIcon::Desktop, 0,
                                               TDEIcon::DefaultState, 0, true);
  TQPixmap kwinFallback = KWin::icon(testWindow, 16, 16, true, KWin::XApp);
  const TQStringList animatedFrames = loader->loadAnimated("scale-animation",
                                                            TDEIcon::NoGroup, 16);
  const TQString moviePath = loader->moviePath("scale-movie", TDEIcon::NoGroup, 16);
  const TQString expectedDirectory = TQString::fromLatin1(use32PixelSource
      ? icon32Path : icon16Path).section('/', 0, -2);
  const TQImage sourcePixels = themeLoad.convertToImage();
  const bool sourceColorMatches = !themeLoad.isNull() && (use32PixelSource
      ? (tqBlue(sourcePixels.pixel(0, 0)) > tqRed(sourcePixels.pixel(0, 0)))
      : (tqRed(sourcePixels.pixel(0, 0)) > tqBlue(sourcePixels.pixel(0, 0))));

  if (themeLoad.width() != expectedSize || themeLoad.height() != expectedSize ||
      repeatedLoad.width() != expectedSize || repeatedLoad.height() != expectedSize ||
      userLoad.width() != expectedSize || userLoad.height() != expectedSize ||
      nativeLoad.width() != 16 || nativeLoad.height() != 16 ||
      loader->currentSize(TDEIcon::Desktop) != 16 ||
      doublePixelsLoad.width() != expectedSize * 2 ||
      doublePixelsLoad.height() != expectedSize * 2 ||
      kwinFallback.width() != expectedSize || kwinFallback.height() != expectedSize ||
      animatedFrames.count() != 2 ||
      !animatedFrames[0].startsWith(expectedDirectory + "/scale-animation/") ||
      !moviePath.startsWith(expectedDirectory + "/scale-movie.mng") ||
      !sourceColorMatches) {
    fprintf(stderr, "icon result mismatch: expected %d px from %s, regular %dx%d, repeat %dx%d, user %dx%d, native %dx%d, KWin %dx%d\n",
            expectedSize, use32PixelSource ? "32px source" : "16px source",
            themeLoad.width(), themeLoad.height(), repeatedLoad.width(), repeatedLoad.height(),
            userLoad.width(), userLoad.height(), nativeLoad.width(), nativeLoad.height(),
            kwinFallback.width(), kwinFallback.height());
    return 1;
  }

#ifdef HAVE_LIBART
  const TQString svgPath = TQString::fromLatin1(icon16Path).section('/', 0, -4) +
                          "/scalable/apps/scale-vector.svg";
  const TQString selectedSvg = loader->iconPath("scale-vector", -16, true);
  const TQPixmap svgLoad = loader->loadIcon("scale-vector", TDEIcon::NoGroup, 16,
                                           TDEIcon::DefaultState, 0, true);
  if (selectedSvg != svgPath || svgLoad.width() != expectedSize ||
      svgLoad.height() != expectedSize ||
      tqGreen(svgLoad.convertToImage().pixel(0, 0)) < 200) {
    fprintf(stderr, "SVG icon mismatch: selected %s expected %s size %dx%d\n",
            selectedSvg.latin1(), svgPath.latin1(), svgLoad.width(), svgLoad.height());
    return 1;
  }
#endif

  printf("TDEIconLoader selected %s raster and returned %d px; animation/movie paths matched; User size-zero stayed 16 px; KWin fallback %dx%d\n",
         use32PixelSource ? "32px" : "16px", expectedSize,
         kwinFallback.width(), kwinFallback.height());
  return 0;
}

int main(int argc, char *argv[])
{
  const bool hidpiSizeCheck = argc > 1 && !strcmp(argv[1], "--hidpi-size-check");
  if (hidpiSizeCheck) {
      if (!tdeHidpiPrivateRunnerIsActive()) {
          fprintf(stderr, "fixture must be launched by run-private-desktop\n");
          return 86;
      }
      TQApplication app(argc, argv);
      TDEInstance instance(TQCString("kiconloadertest"));
      char icon16Path[4096];
      char icon32Path[4096];
      if (!createHiDPIIconTheme(&instance, icon16Path, icon32Path,
                                sizeof(icon16Path)))
          return 1;
      TQWidget testWindow;
      testWindow.show();
      app.processEvents();
      return checkHiDPIIconSizes(instance.iconLoader(), icon16Path, icon32Path,
                                 testWindow.winId());
  }

  TDEApplication app(argc, argv, TQCString("kiconloadertest")/*,false,false*/);

  TDEIconLoader * mpLoader = TDEGlobal::iconLoader();
  TDEIcon::Context mContext = TDEIcon::Application;
  TQTime dt;
  dt.start();
  int count = 0;
  for ( int mGroup = 0; mGroup < TDEIcon::LastGroup ; ++mGroup )
  {
      kdDebug() << "queryIcons " << mGroup << "," << mContext << endl;
      TQStringList filelist=mpLoader->queryIcons(mGroup, mContext);
      kdDebug() << " -> found " << filelist.count() << " icons." << endl;
      int i=0;
      for(TQStringList::Iterator it = filelist.begin();
          it != filelist.end() /*&& i<10*/;
          ++it, ++i )
      {
          //kdDebug() << ( i==9 ? "..." : (*it) ) << endl;
          mpLoader->loadIcon( (*it), (TDEIcon::Group)mGroup );
	  ++count;
      }
  }
  kdDebug() << "Loading " << count << " icons took " << (float)(dt.elapsed()) / 1000 << " seconds" << endl;
}

