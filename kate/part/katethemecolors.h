/* This file is part of the KDE libraries
   Helpers that derive Kate default colours from the current colour scheme.

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License version 2 as published by the Free Software Foundation.
*/

#ifndef KATE_THEME_COLORS_H
#define KATE_THEME_COLORS_H

#include <tqcolor.h>
#include <tdeglobalsettings.h>

/** Perceived brightness of a colour, 0 (black) to 255 (white). */
inline int kateLuma( const TQColor &c )
{
  return ( c.red() * 299 + c.green() * 587 + c.blue() * 114 ) / 1000;
}

/** Mix two colours. percentA is the share of a (0..100). */
inline TQColor kateBlend( const TQColor &a, const TQColor &b, int percentA )
{
  const int pa = percentA < 0 ? 0 : ( percentA > 100 ? 100 : percentA );
  const int pb = 100 - pa;
  return TQColor( ( a.red()   * pa + b.red()   * pb ) / 100,
                  ( a.green() * pa + b.green() * pb ) / 100,
                  ( a.blue()  * pa + b.blue()  * pb ) / 100 );
}

/**
 * Keep the hue of colour, but make sure it can be read on base.
 * If the brightness difference is already large enough, colour is returned
 * unchanged. Otherwise colour is moved towards white (dark base) or towards
 * black (light base) until the difference is at least minDiff.
 */
inline TQColor kateAdapt( const TQColor &color, const TQColor &base, int minDiff = 100 )
{
  const int baseLuma = kateLuma( base );
  const TQColor target = baseLuma < 128 ? TQColor( 255, 255, 255 ) : TQColor( 0, 0, 0 );
  TQColor c( color );

  for ( int pct = 10; pct <= 100; pct += 10 )
  {
    const int diff = kateLuma( c ) - baseLuma;
    if ( ( diff < 0 ? -diff : diff ) >= minDiff )
      break;
    c = kateBlend( target, color, pct );
  }

  return c;
}

/** Default background of a highlighted bracket. */
inline TQColor kateDefaultBracketColor( const TQColor &base )
{
  return kateBlend( TDEGlobalSettings::highlightColor(), base, 35 );
}

/** Default background of the icon border. */
inline TQColor kateDefaultIconBarColor( const TQColor &base )
{
  return kateBlend( TDEGlobalSettings::textColor(), base, 8 );
}

/** Default colour of the line numbers. */
inline TQColor kateDefaultLineNumberColor( const TQColor &base )
{
  return kateBlend( TDEGlobalSettings::textColor(), base, 80 );
}

/**
 * Default colour of line mark type index (0..6). The hues are the classic
 * Kate hues (bookmark blue, breakpoint red, ...). Only the contrast to the
 * background is adapted.
 */
inline TQColor kateDefaultMarkColor( int index, const TQColor &base )
{
  // TQt::blue and friends are TQColor objects in TQt3, not an enum.
  if ( index < 0 || index > 6 )
    return TQColor();

  const TQColor hues[7] =
    { TQt::blue, TQt::red, TQt::yellow, TQt::magenta, TQt::gray, TQt::green, TQt::red };

  return kateAdapt( hues[index], base, 25 );
}

#endif
