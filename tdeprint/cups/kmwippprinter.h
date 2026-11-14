/*
 *  This file is part of the KDE libraries
 *  Copyright (c) 2001 Michael Goffioul <tdeprint@swing.be>
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License version 2 as published by the Free Software Foundation.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 02110-1301, USA.
 **/

#ifndef KMWIPPPRINTER_H
#define KMWIPPPRINTER_H

#include "kmwizardpage.h"

#include <cups/cups.h>

class TDEListView;
class TQListViewItem;
class TQLineEdit;
class TQTextView;
class TQPushButton;
class TQCustomEvent;
class NetworkScanner;
class KMWizard;

#if CUPS_VERSION_MAJOR > 2 || \
    (CUPS_VERSION_MAJOR == 2 && (CUPS_VERSION_MINOR > 2 || \
    (CUPS_VERSION_MINOR == 2 && CUPS_VERSION_PATCH >= 4)))
# define TDEPRINT_HAVE_CUPS_DEST_DISCOVERY 1
#endif

#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
class CupsDestDiscoveryWorker;
#endif

class KMWIppPrinter : public KMWizardPage
{
	TQ_OBJECT
public:
	KMWIppPrinter(KMWizard *wizard, const char *name = nullptr);
	~KMWIppPrinter();

	bool isValid(TQString&);
	void updatePrinter(KMPrinter*);

protected slots:
	void slotScanStarted();
	void slotScanFinished();
	void slotPrinterSelected(TQListViewItem*);
	void slotIppReport();

protected:
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	void customEvent(TQCustomEvent*);
#endif

private:
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	void populateDestinationList();
	TQString resolveDeviceURI(cups_dest_t*, http_t**, char*, size_t);
	bool supportsIppEverywhere(http_t*, const char*, const TQString&);
	cups_dest_t* selectedDestination(TQListViewItem*) const;
#endif

	TDEListView	*m_list;
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	KMWizard	*m_wizard;
	TQPushButton	*m_discover;
	CupsDestDiscoveryWorker *m_discoveryWorker;
	int		m_numdests;
	cups_dest_t	*m_dests;
	bool		m_ippEverywhere;
	TQString	m_selectedUri;
#else
	NetworkScanner *m_scanner;
#endif
	TQLineEdit	*m_uri;
	TQTextView	*m_info;
	TQPushButton	*m_ippreport;
};

#endif
