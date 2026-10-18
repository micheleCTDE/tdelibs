/*
 *  Copyright (C) 2026 Trinity Desktop Environment
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include <tdeinstance.h>
#include <ksslcertificate.h>
#include <ksslpeerinfo.h>
#include <tqfile.h>
#include <tqtextstream.h>

#include <iostream>

class TestKSSLPeerInfo : public KSSLPeerInfo
{
public:
	TestKSSLPeerInfo() : KSSLPeerInfo() {}
};

int main(int argc, char **argv)
{
	TDEInstance app("ksslpeerinfotest");

	if (argc != 4) {
		std::cerr << "usage: ksslpeerinfotest <base64-der-cert> <reference-host> <match|no-match>" << std::endl;
		return 2;
	}

	TQFile file(argv[1]);
	if (!file.open(IO_ReadOnly)) {
		std::cerr << "cannot read certificate " << argv[1] << std::endl;
		return 2;
	}
	TQTextStream stream(&file);
	TQString encodedCertificate = stream.read().stripWhiteSpace();

	TestKSSLPeerInfo peerInfo;
	if (!peerInfo.getPeerCertificate().setCert(encodedCertificate)) {
		std::cerr << "cannot decode certificate " << argv[1] << std::endl;
		return 2;
	}
	peerInfo.setPeerHost(TQString::fromUtf8(argv[2]));

	const bool expectedMatch = TQString::fromLatin1(argv[3]) == "match";
	const bool actualMatch = peerInfo.certMatchesAddress();
	if (actualMatch != expectedMatch) {
		std::cerr << argv[1] << " for " << argv[2] << ": expected "
			  << (expectedMatch ? "match" : "no-match") << ", got "
			  << (actualMatch ? "match" : "no-match") << " (normalized host: "
			  << peerInfo.peerHost().utf8().data() << ")" << std::endl;
		return 1;
	}
	return 0;
}
