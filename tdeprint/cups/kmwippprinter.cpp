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

#include "kmwippprinter.h"
#include "kmwizard.h"
#include "kmprinter.h"
#include "ipprequest.h"
#include "kmcupsmanager.h"
#include "cupsinfos.h"
#ifndef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
#include "networkscanner.h"
#endif

#include <tdelistview.h>
#include <tqheader.h>
#include <kpushbutton.h>
#include <tqlineedit.h>
#include <tqlabel.h>
#include <tdemessagebox.h>
#include <tqtextview.h>
#include <tqlayout.h>
#include <tqregexp.h>
#include <tqurl.h>
#include <kseparator.h>
#include <tdelocale.h>
#include <kiconloader.h>
#include <kguiitem.h>
#include <kurl.h>
#include <kextendedsocket.h>
#include <tqapplication.h>
#include <tqevent.h>
#include <tqthread.h>

#include <cups/http.h>

#include <stdlib.h>
#include <string.h>

#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
namespace
{
const int CupsDestDiscoveryEventType = TQEvent::User + 1;

class CupsDestDiscoveryEvent : public TQCustomEvent
{
public:
	CupsDestDiscoveryEvent(int ok, bool cancelled, int count, cups_dest_t *dests,
	                       const char *error)
		: TQCustomEvent(CupsDestDiscoveryEventType), m_ok(ok), m_cancelled(cancelled),
		  m_count(count), m_dests(dests), m_error(error ? error : "")
	{
	}

	~CupsDestDiscoveryEvent()
	{
		cupsFreeDests(m_count, m_dests);
	}

	cups_dest_t *takeDests(int& count)
	{
		count = m_count;
		m_count = 0;
		cups_dest_t *dests = m_dests;
		m_dests = 0;
		return dests;
	}

	int ok() const { return m_ok; }
	bool cancelled() const { return m_cancelled; }
	const char *error() const { return m_error.data(); }

private:
	int m_ok;
	bool m_cancelled;
	int m_count;
	cups_dest_t *m_dests;
	TQCString m_error;
};
}

class CupsDestDiscoveryWorker : public TQThread
{
public:
	CupsDestDiscoveryWorker(KMWIppPrinter *receiver, const TQString& host, int port)
		: m_receiver(receiver), m_host(host), m_port(port), m_cancel(0), m_count(0), m_dests(0)
	{
	}

	~CupsDestDiscoveryWorker()
	{
		m_cancel = 1;
		wait();
		cupsFreeDests(m_count, m_dests);
	}

	void cancel()
	{
		m_cancel = 1;
	}

protected:
	void run()
	{
		cupsSetServer(m_host.latin1());
		ippSetPort(m_port);
		int ok = cupsEnumDests(CUPS_DEST_FLAGS_NONE, 3000, &m_cancel,
		                       CUPS_PRINTER_DISCOVERED, CUPS_PRINTER_DISCOVERED,
		                       destinationCallback, this);
		CupsDestDiscoveryEvent *event = new CupsDestDiscoveryEvent(
			ok, m_cancel != 0, m_count, m_dests, cupsLastErrorString());
		m_count = 0;
		m_dests = 0;
		TQApplication::postEvent(m_receiver, event);
	}

private:
	static int destinationCallback(void *data, unsigned flags, cups_dest_t *dest)
	{
		CupsDestDiscoveryWorker *worker = static_cast<CupsDestDiscoveryWorker*>(data);
		if (flags & CUPS_DEST_FLAGS_ERROR)
			return 1;
		if (flags & CUPS_DEST_FLAGS_REMOVED)
			worker->m_count = cupsRemoveDest(dest->name, dest->instance,
			                                 worker->m_count, &worker->m_dests);
		else
			worker->m_count = cupsCopyDest(dest, worker->m_count, &worker->m_dests);
		return 1;
	}

	KMWIppPrinter *m_receiver;
	TQString m_host;
	int m_port;
	int m_cancel;
	int m_count;
	cups_dest_t *m_dests;
};
#endif

KMWIppPrinter::KMWIppPrinter(KMWizard *wizard, const char *name)
: KMWizardPage(wizard,name)
{
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	m_wizard = wizard;
#endif
	m_title = i18n("IPP Printer Information");
	m_ID = KMWizard::Custom+1;
	m_nextpage = KMWizard::Driver;

	m_list = new TDEListView(this);
	m_list->addColumn("");
	m_list->header()->hide();
	m_list->setFrameStyle(TQFrame::WinPanel|TQFrame::Sunken);
	m_list->setLineWidth(1);

	TQLabel	*l1 = new TQLabel(i18n("&Printer URI:"),this);

	m_uri = new TQLineEdit(this);

	l1->setBuddy(m_uri);

	m_info = new TQTextView(this);
	m_info->setPaper(colorGroup().background());
	m_info->setMinimumHeight(100);
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	m_info->setText(i18n("<p>Either enter the printer URI directly, or discover available IPP printers on the network.</p>"));
#else
	m_info->setText(i18n("<p>Either enter the printer URI directly, or use the network scanning facility.</p>"));
#endif
	m_ippreport = new KPushButton(KGuiItem(i18n("&IPP Report"), "tdeprint_report"), this);
	m_ippreport->setEnabled(false);

#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	m_discoveryWorker = 0;
	m_numdests = 0;
	m_dests = 0;
	m_ippEverywhere = false;
	m_discover = new KPushButton(KGuiItem(i18n("&Discover Printers"), "viewmag"), this);
#else
	m_scanner = new NetworkScanner( 631, this );
#endif

	KSeparator* sep = new KSeparator( KSeparator::HLine, this);
	sep->setFixedHeight(20);

	connect(m_list,TQ_SIGNAL(selectionChanged(TQListViewItem*)),TQ_SLOT(slotPrinterSelected(TQListViewItem*)));
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	connect(m_discover, TQ_SIGNAL(clicked()), TQ_SLOT(slotScanStarted()));
#else
	connect( m_scanner, TQ_SIGNAL( scanStarted() ), TQ_SLOT( slotScanStarted() ) );
	connect( m_scanner, TQ_SIGNAL( scanFinished() ), TQ_SLOT( slotScanFinished() ) );
	connect( m_scanner, TQ_SIGNAL( scanStarted() ), parent, TQ_SLOT( disableWizard() ) );
	connect( m_scanner, TQ_SIGNAL( scanFinished() ), parent, TQ_SLOT( enableWizard() ) );
#endif
	connect(m_ippreport, TQ_SIGNAL(clicked()), TQ_SLOT(slotIppReport()));

	// layout
	TQHBoxLayout	*lay3 = new TQHBoxLayout(this, 0, 10);
	TQVBoxLayout	*lay2 = new TQVBoxLayout(nullptr, 0, 0);
	TQHBoxLayout	*lay4 = new TQHBoxLayout(nullptr, 0, 0);

	lay3->addWidget(m_list,1);
	lay3->addLayout(lay2,1);
	lay2->addWidget(l1);
	lay2->addWidget(m_uri);
	lay2->addSpacing(10);
	lay2->addWidget(m_info, 1);
	lay2->addSpacing(5);
	lay2->addLayout(lay4);
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	lay4->addWidget(m_discover);
#endif
	lay4->addStretch(1);
	lay4->addWidget(m_ippreport);
	lay2->addWidget(sep);
#ifndef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	lay2->addWidget( m_scanner );
#endif
}

KMWIppPrinter::~KMWIppPrinter()
{
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	if (m_discoveryWorker)
	{
		m_discoveryWorker->cancel();
		m_discoveryWorker->wait();
		delete m_discoveryWorker;
		m_discoveryWorker = 0;
	}
	cupsFreeDests(m_numdests, m_dests);
#endif
}

void KMWIppPrinter::updatePrinter(KMPrinter *p)
{
	p->setDevice(m_uri->text());

#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	const bool useEverywhere = (m_ippEverywhere && !m_selectedUri.isEmpty()
	                            && m_uri->text() == m_selectedUri);
	p->removeOption("kde-driverless");

	if (useEverywhere)
	{
		p->setOption("kde-driverless", "ipp-everywhere");
		p->removeOption("kde-driver");
		p->setDbEntry(0);
		p->setDriver(0);
		p->setManufacturer(TQString::null);
		p->setDriverInfo(i18n("IPP Everywhere"));

		cups_dest_t *dest = selectedDestination(m_list->currentItem());
		if (dest)
		{
			const char *opt = cupsGetOption("printer-make-and-model", dest->num_options, dest->options);
			if (opt && *opt)
				p->setModel(TQString::fromUtf8(opt));

			opt = cupsGetOption("printer-info", dest->num_options, dest->options);
			if (opt && *opt && p->description().isEmpty())
				p->setDescription(TQString::fromUtf8(opt));

			opt = cupsGetOption("printer-location", dest->num_options, dest->options);
			if (opt && *opt && p->location().isEmpty())
				p->setLocation(TQString::fromUtf8(opt));

			if (p->printerName().isEmpty() && dest->name && *dest->name)
				p->setPrinterName(TQString::fromUtf8(dest->name));
		}

		setNextPage(KMWizard::DriverTest);
	}
	else
		setNextPage(KMWizard::Driver);
#endif
}

bool KMWIppPrinter::isValid(TQString& msg)
{
	if (m_uri->text().isEmpty())
	{
		msg = i18n("You must enter a printer URI.");
		return false;
	}

	KURL uri( m_uri->text() );
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	if (uri.host().isEmpty())
	{
		msg = i18n("No printer found at this address/port.");
		return false;
	}

	KExtendedSocket socket(uri.host(), (uri.port() == 0 ? 631 : uri.port()));
	socket.setBlockingMode(false);
	socket.setTimeout(0, 50000);
	if (socket.connect() != 0)
#else
	if (!m_scanner->checkPrinter(uri.host(),(uri.port()==0?631:uri.port())))
#endif
	{
		msg = i18n("No printer found at this address/port.");
		return false;
	}
	return true;
}

#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
void KMWIppPrinter::slotScanStarted()
{
	if (m_discoveryWorker)
		return;

	m_list->clear();
	m_ippreport->setEnabled(false);
	m_ippEverywhere = false;
	m_selectedUri = TQString::null;
	m_discover->setEnabled(false);
	m_info->setText(i18n("Searching for available IPP printers..."));
	m_wizard->disableWizard();

	cupsFreeDests(m_numdests, m_dests);
	m_numdests = 0;
	m_dests = 0;

	CupsInfos *cupsInfos = CupsInfos::self();
	TQString cupsHost = cupsInfos->host();
	int cupsPort = cupsInfos->port();
	m_discoveryWorker = new CupsDestDiscoveryWorker(this, cupsHost, cupsPort);
	m_discoveryWorker->start();
}

void KMWIppPrinter::customEvent(TQCustomEvent *event)
{
	if (event->type() != CupsDestDiscoveryEventType)
	{
		KMWizardPage::customEvent(event);
		return;
	}

	CupsDestDiscoveryEvent *result = static_cast<CupsDestDiscoveryEvent*>(event);
	if (m_discoveryWorker)
	{
		m_discoveryWorker->wait();
		delete m_discoveryWorker;
		m_discoveryWorker = 0;
	}

	if (!result->cancelled())
	{
		cupsFreeDests(m_numdests, m_dests);
		m_dests = result->takeDests(m_numdests);
		if (result->ok())
		{
			populateDestinationList();
			if (m_numdests == 0)
				m_info->setText(i18n("No IPP printers were discovered."));
			else
				m_info->setText(i18n("Select a discovered printer to view its information."));
		}
		else
			m_info->setText(i18n("Unable to discover IPP printers: %1").arg(TQString::fromLocal8Bit(result->error())));
	}

	m_discover->setEnabled(true);
	m_wizard->enableWizard();
}

void KMWIppPrinter::populateDestinationList()
{
	for (int i = 0; i < m_numdests; ++i)
	{
		cups_dest_t *dest = m_dests + i;
		const char *info = cupsGetOption("printer-info", dest->num_options, dest->options);
		TQString name;

		if (info && *info)
			name = TQString::fromUtf8(info);
		else if (dest->name)
			name = TQString::fromUtf8(dest->name);
		else
			name = i18n("<Unknown>");

		TQListViewItem *item = new TQListViewItem(m_list, name, TQString::number(i));
		item->setPixmap(0, SmallIcon("tdeprint_printer"));
	}
}

cups_dest_t* KMWIppPrinter::selectedDestination(TQListViewItem *item) const
{
	if (!item)
		return 0;

	bool ok = false;
	int index = item->text(1).toInt(&ok);
	if (!ok || index < 0 || index >= m_numdests)
		return 0;

	return m_dests + index;
}

TQString KMWIppPrinter::resolveDeviceURI(cups_dest_t *dest, http_t **http,
	char *resource, size_t resourcesize)
{
	*http = 0;
	if (!dest)
		return TQString::null;

	const char *deviceUriOption = cupsGetOption("device-uri", dest->num_options, dest->options);
	if (!deviceUriOption || !*deviceUriOption)
		return TQString::null;
	// cupsConnectDest() may replace destination options. Keep the URI in storage
	// owned by this stack frame before allowing it to mutate the destination.
	const TQCString deviceUri(deviceUriOption);
	const char *device_uri = deviceUri.data();

	// A discovered destination can use an ipp(s) URI whose host is still a
	// DNS-SD service name (for example, printer._ipps._tcp.local).  Let
	// cupsConnectDest() resolve those just like it resolves dnssd:// URIs.
	if ((!strncmp(device_uri, "ipp://", 6) || !strncmp(device_uri, "ipps://", 7))
	    && !strstr(device_uri, "._tcp"))
		return TQString::fromLocal8Bit(device_uri);

	char hostname[256];
	char uri[1400];
	*http = cupsConnectDest(dest, CUPS_DEST_FLAGS_DEVICE, 3000, NULL,
	                        resource, resourcesize, NULL, NULL);
	if (*http)
	{
		// cupsConnectDest() resolves DNS-SD device URIs by replacing the
		// device-uri option. Use that owned URI's scheme: TLS may be negotiated
		// for an ipp:// destination without changing its advertised URI scheme.
		const char *resolvedDeviceUriOption = cupsGetOption("device-uri",
		                                                   dest->num_options,
		                                                   dest->options);
		if (!resolvedDeviceUriOption || !*resolvedDeviceUriOption)
			return TQString::null;
		const TQCString resolvedDeviceUri(resolvedDeviceUriOption);
		const char *resolved_device_uri = resolvedDeviceUri.data();
		const char *scheme = NULL;
		if (!strncmp(resolved_device_uri, "ipps://", 7))
			scheme = "ipps";
		else if (!strncmp(resolved_device_uri, "ipp://", 6))
			scheme = "ipp";
		else
			return TQString::null;
		int port = httpAddrPort(httpGetAddress(*http));
		httpGetHostname(*http, hostname, sizeof(hostname));

		if (httpAssembleURI(HTTP_URI_CODING_ALL, uri, sizeof(uri), scheme,
		                    NULL, hostname, port, resource) == HTTP_URI_STATUS_OK)
			return TQString::fromLocal8Bit(uri);
	}

	return TQString::null;
}

bool KMWIppPrinter::supportsIppEverywhere(http_t *http, const char *resource,
	const TQString& printerUri)
{
	if (!http || !resource || printerUri.isEmpty())
		return false;

	ipp_t *request = ippNewRequest(IPP_OP_GET_PRINTER_ATTRIBUTES);
	TQCString uri = printerUri.local8Bit();
	ippAddString(request, IPP_TAG_OPERATION, IPP_TAG_URI, "printer-uri", NULL, uri.data());
	ippAddString(request, IPP_TAG_OPERATION, IPP_TAG_KEYWORD, "requested-attributes",
	             NULL, "ipp-features-supported");

	ipp_t *response = cupsDoRequest(http, request, resource);
	if (!response)
		return false;

	bool supported = false;
	ipp_attribute_t *attr = ippFindAttribute(response, "ipp-features-supported", IPP_TAG_KEYWORD);
	if (attr)
	{
		int count = ippGetCount(attr);
		for (int i = 0; i < count; ++i)
		{
			const char *value = ippGetString(attr, i, NULL);
			if (value && !strcmp(value, "ipp-everywhere"))
			{
				supported = true;
				break;
			}
		}
	}

	ippDelete(response);
	return supported;
}

void KMWIppPrinter::slotScanFinished()
{
}
#else
void KMWIppPrinter::slotScanStarted()
{
	m_list->clear();
}

void KMWIppPrinter::slotScanFinished()
{
	m_ippreport->setEnabled(false);
	const TQPtrList<NetworkScanner::SocketInfo>	*list = m_scanner->printerList();
	TQPtrListIterator<NetworkScanner::SocketInfo>	it(*list);
	for (;it.current();++it)
	{
		TQString	name;
		if (it.current()->Name.isEmpty())
			name = i18n("Unknown host - 1 is the IP", "<Unknown> (%1)").arg(it.current()->IP);
		else
			name = it.current()->Name;
		TQListViewItem	*item = new TQListViewItem(m_list,name,it.current()->IP,TQString::number(it.current()->Port));
		item->setPixmap(0,SmallIcon("tdeprint_printer"));
	}
}
#endif

void KMWIppPrinter::slotPrinterSelected(TQListViewItem *item)
{
	m_ippreport->setEnabled(false);
	if (!item) return;

#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
	m_ippEverywhere = false;
	m_selectedUri = TQString::null;

	cups_dest_t *dest = selectedDestination(item);
	if (!dest)
		return;

	http_t *http = 0;
	char resource[1024];
	resource[0] = '\0';
	m_uri->clear();
	TQString uri = resolveDeviceURI(dest, &http, resource, sizeof(resource));
	TQString txt, value;
	const char *opt;

	if (!uri.isEmpty())
	{
		m_uri->setText(uri);
		m_selectedUri = uri;
		if (!http)
			http = cupsConnectDest(dest, CUPS_DEST_FLAGS_DEVICE, 3000, NULL,
			                       resource, sizeof(resource), NULL, NULL);
		if (http)
			m_ippEverywhere = supportsIppEverywhere(http, resource, uri);
	}
	else
		txt.append(i18n("<b>Unable to resolve the printer URI.</b><br>"));
	if (http)
	{
		httpClose(http);
		http = 0;
	}

	if (dest->name && *dest->name)
		txt.append(i18n("<b>Name</b>: %1<br>").arg(TQString::fromUtf8(dest->name)));

	opt = cupsGetOption("printer-location", dest->num_options, dest->options);
	if (opt && *opt)
		txt.append(i18n("<b>Location</b>: %1<br>").arg(TQString::fromUtf8(opt)));

	opt = cupsGetOption("printer-info", dest->num_options, dest->options);
	if (opt && *opt)
	{
		value = TQString::fromUtf8(opt);
		txt.append(i18n("<b>Description</b>: %1<br>").arg(value.replace(TQRegExp(";"), "<br>")));
	}

	opt = cupsGetOption("printer-make-and-model", dest->num_options, dest->options);
	if (opt && *opt)
		txt.append(i18n("<b>Model</b>: %1<br>").arg(TQString::fromUtf8(opt)));

	if (m_ippEverywhere)
		txt.append(i18n("<b>Driverless printing</b>: IPP Everywhere<br>"));

	opt = cupsGetOption("printer-state", dest->num_options, dest->options);
	if (opt && *opt)
	{
		switch (atoi(opt))
		{
			case IPP_PRINTER_IDLE: value = i18n("Idle"); break;
			case IPP_PRINTER_STOPPED: value = i18n("Stopped"); break;
			case IPP_PRINTER_PROCESSING: value = i18n("Processing..."); break;
			default: value = i18n("Unknown State", "Unknown"); break;
		}
		txt.append(i18n("<b>State</b>: %1<br>").arg(value));
	}

	if (txt.isEmpty())
		txt = i18n("No additional printer information is available.");
	m_info->setText(txt);

	KURL printerUri(m_uri->text());
	m_ippreport->setEnabled(printerUri.protocol() == "ipp");
#else
	// trying to get printer attributes
	IppRequest	req;
	TQString		uri;
	TQStringList	keys;

	req.setOperation(IPP_GET_PRINTER_ATTRIBUTES);
	req.setHost(item->text(1));
	req.setPort(item->text(2).toInt());
	uri = TQString::fromLatin1("ipp://%1:%2/ipp").arg(item->text(1)).arg(item->text(2));
	req.addURI(IPP_TAG_OPERATION,"printer-uri",uri);
	keys.append("printer-name");
	keys.append("printer-state");
	keys.append("printer-info");
	keys.append("printer-uri-supported");
	keys.append("printer-make-and-model");
	keys.append("printer-location");
	req.addKeyword(IPP_TAG_OPERATION,"requested-attributes",keys);
	if (req.doRequest("/ipp/") && (req.status() == IPP_OK || req.status() == IPP_OK_SUBST || req.status() == IPP_OK_CONFLICT))
	{
		TQString	value, txt;
		int 	state;
		if (req.name("printer-name",value)) txt.append(i18n("<b>Name</b>: %1<br>").arg(value));
		if (req.text("printer-location",value) && !value.isEmpty()) txt.append(i18n("<b>Location</b>: %1<br>").arg(value));
		if (req.text("printer-info",value) && !value.isEmpty()) txt.append(i18n("<b>Description</b>: %1<br>").arg(value.replace(TQRegExp(";"),"<br>")));
		if (req.uri("printer-uri-supported",value))
		{
			if (value[0] == '/')
				value.prepend(TQString::fromLatin1("ipp://%1:%2").arg(item->text(1)).arg(item->text(2)));
			m_uri->setText(value);
		}
		if (req.text("printer-make-and-model",value) && !value.isEmpty()) txt.append(i18n("<b>Model</b>: %1<br>").arg(value));
		if (req.enumvalue("printer-state",state))
		{
			switch (state)
			{
				case IPP_PRINTER_IDLE: value = i18n("Idle"); break;
				case IPP_PRINTER_STOPPED: value = i18n("Stopped"); break;
				case IPP_PRINTER_PROCESSING: value = i18n("Processing..."); break;
				default: value = i18n("Unknown State", "Unknown"); break;
			}
			txt.append(i18n("<b>State</b>: %1<br>").arg(value));
		}
		m_info->setText(txt);
		m_ippreport->setEnabled(true);
	}
	else
	{
		m_uri->setText(uri);
		m_info->setText(i18n("Unable to retrieve printer info. Printer answered:<br><br>%1").arg(ippErrorString((ipp_status_t)req.status())));
	}
#endif
}

void KMWIppPrinter::slotIppReport()
{
	IppRequest	req;
	TQListViewItem	*item = m_list->currentItem();

	if (item)
	{
#ifdef TDEPRINT_HAVE_CUPS_DEST_DISCOVERY
		TQUrl uri(m_uri->text());
		if (uri.protocol() != "ipp" || uri.host().isEmpty())
			return;

		TQString resource = uri.path();
		if (resource.isEmpty())
			resource = "/";

		req.setOperation(IPP_GET_PRINTER_ATTRIBUTES);
		req.setHost(uri.host());
		req.setPort(uri.hasPort() ? uri.port() : 631);
		req.addURI(IPP_TAG_OPERATION, "printer-uri", m_uri->text());
		if (req.doRequest(resource))
#else
		TQString	uri("ipp://%1:%2/ipp");
		req.setOperation(IPP_GET_PRINTER_ATTRIBUTES);
		req.setHost(item->text(1));
		req.setPort(item->text(2).toInt());
		uri = uri.arg(item->text(1)).arg(item->text(2));
		req.addURI(IPP_TAG_OPERATION, "printer-uri", uri);
		if (req.doRequest("/ipp/"))
#endif
		{
			TQString	caption = i18n("IPP Report for %1").arg(item->text(0));
			static_cast<KMCupsManager*>(KMManager::self())->ippReport(req, IPP_TAG_PRINTER, caption);
		}
		else
			KMessageBox::error(this, i18n("Unable to generate report. IPP request failed with message: "
			                              "%1 (0x%2).").arg(ippErrorString((ipp_status_t)req.status())).arg(req.status(),0,16));
	}
}

#include "kmwippprinter.moc"
