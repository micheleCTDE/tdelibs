/* This file is part of the TDE libraries
   Copyright (C) 2026 Sebastião Guerra <sebastiao.luiz.guerra@gmail.com>

   Based on KXzFilter:
   Copyright (C) 2007-2008 Per Øyvind Karlsen <peroyvind@mandriva.org>

   Based on KBzip2Filter:
   Copyright (C) 2000 David Faure <faure@kde.org>

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public License
   along with this library; see the file COPYING.LIB.  If not, write to
   the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.
*/

#ifndef KLZIPFILTER_H
#define KLZIPFILTER_H

#include "kfilterbase.h"

/**
 * Internal class used by KFilterDev for Lzip streams.
 * @internal
 */
class KLzipFilter : public KFilterBase
{
public:
    KLzipFilter();
    virtual ~KLzipFilter();

    virtual void init( int mode );
    virtual int mode() const;
    virtual void terminate();
    virtual void reset();
    virtual bool readHeader() { return true; }
    virtual bool writeHeader( const TQCString & ) { return true; }
    virtual void setOutBuffer( char * data, uint maxlen );
    virtual void setInBuffer( const char * data, uint size );
    virtual int inBufferAvailable() const;
    virtual int outBufferAvailable() const;
    virtual Result uncompress();
    virtual Result compress( bool finish );

private:
    class Private;
    Private* const d;
};

#endif // KLZIPFILTER_H
