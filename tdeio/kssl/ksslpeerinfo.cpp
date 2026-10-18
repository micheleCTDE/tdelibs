/* This file is part of the KDE project
 *
 * Copyright (C) 2000-2003 George Staikos <staikos@kde.org>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <tqregexp.h>

#ifdef TQ_WS_WIN
#include <winsock2.h>
#include <ws2tcpip.h>
#define inet_pton InetPtonA
#else
#include <arpa/inet.h>
#endif

#include "ksslpeerinfo.h"
#include <kdebug.h>

#include <ksockaddr.h>
#include <kextsock.h>
#include <netsupp.h>
#ifndef TQ_WS_WIN //TODO kresolver not ported
#include "kresolver.h"
#endif

class KSSLPeerInfoPrivate {
public:
	KSSLPeerInfoPrivate() {}
	~KSSLPeerInfoPrivate() { }
	TQString peerHost;
};



KSSLPeerInfo::KSSLPeerInfo() {
	d = new KSSLPeerInfoPrivate;
}

KSSLPeerInfo::~KSSLPeerInfo() {
	delete d;
}

KSSLCertificate& KSSLPeerInfo::getPeerCertificate() {
	return m_cert;
}

void KSSLPeerInfo::setPeerHost(TQString realHost) {
	d->peerHost = realHost.stripWhiteSpace();
	while(d->peerHost.endsWith("."))
		d->peerHost.truncate(d->peerHost.length()-1);

#ifdef TQ_WS_WIN //TODO kresolver not ported
	d->peerHost = d->peerHost.lower();
#else	
	d->peerHost = TQString::fromLatin1(KNetwork::KResolver::domainToAscii(d->peerHost));
#endif	
}

bool KSSLPeerInfo::certMatchesAddress() {
#ifdef KSSL_HAVE_SSL
	TQString host = d->peerHost;
	bool isIP = false;
	if (host.startsWith("[") && host.endsWith("]")) {
		host = host.mid(1, host.length() - 2);
		isIP = true;
	} else if (host.contains(":")) {
		isIP = true;
	} else if (TQRegExp("^[0-9]+(\\.[0-9]+)+$").exactMatch(host)) {
		isIP = true;
	}

	if (isIP) {
		TQByteArray address;
		address.resize(16);
		int addressLength = 0;
		if (inet_pton(AF_INET, host.latin1(), address.data()) == 1) {
			addressLength = 4;
		} else if (inet_pton(AF_INET6, host.latin1(), address.data()) == 1) {
			addressLength = 16;
		} else {
			return false;
		}
		address.resize(addressLength);
		return m_cert.subjAltIPMatches(address);
	}

	TQStringList names = m_cert.subjAltNames();

	for (TQStringList::Iterator name = names.begin(); name != names.end(); ++name) {
		if (cnMatchesAddress((*name).stripWhiteSpace().lower()))
			return true;
	}

#endif

	return false;
}


bool KSSLPeerInfo::cnMatchesAddress(TQString cn) {
#ifdef KSSL_HAVE_SSL
	cn = cn.stripWhiteSpace().lower();
	TQString host = d->peerHost.lower();

	kdDebug(7029) << "Matching CN=[" << cn << "] to ["
		      << d->peerHost << "]" << endl;

	// Check for invalid characters
	if (TQRegExp("[^a-zA-Z0-9\\.\\*\\-]").search(cn) >= 0) {
		kdDebug(7029) << "CN contains invalid characters!  Failing." << endl;
		return false;
	}

	// Domains can legally end with '.'s.  We don't need them though.
	while(cn.endsWith("."))
		cn.truncate(cn.length()-1);

	// Do not let empty CN's get by!!
	if (cn.isEmpty())
		return false;

	if (cn.contains('*')) {
		// RFC 9525 permits a wildcard only as the complete left-most label.
		if (!cn.startsWith("*.") || cn.mid(2).contains('*')) {
			return false;
		}
		TQString suffix = TQString(".") + cn.mid(2);
		if (!host.endsWith(suffix))
			return false;
		TQString leftmost = host.left(host.length() - suffix.length());
		return !leftmost.isEmpty() && !leftmost.contains('.');
	}

	// We must have an exact match in this case (insensitive though)
	// (note we already did .lower())
	if (cn == host)
		return true;
#endif
	return false;
}


void KSSLPeerInfo::reset() {
	d->peerHost = TQString::null;
}


const TQString& KSSLPeerInfo::peerHost() const {
	return d->peerHost;
}

