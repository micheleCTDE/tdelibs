#!/bin/sh

set -eu

TEST_DIR="@CMAKE_CURRENT_BINARY_DIR@/ksslpeerinfotest-fixtures"
OPENSSL="@OPENSSL_EXECUTABLE@"
TEST_PROGRAM="@CMAKE_CURRENT_BINARY_DIR@/ksslpeerinfotest"
mkdir -p "$TEST_DIR"
mkdir -p "$TEST_DIR/home" "$TEST_DIR/tdehome"
HOME="$TEST_DIR/home"
TDEHOME="$TEST_DIR/tdehome"
ICEAUTHORITY="$TEST_DIR/ICEauthority"
export HOME TDEHOME ICEAUTHORITY

"$OPENSSL" genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 -out "$TEST_DIR/key.pem" >/dev/null 2>&1

make_cert() {
	name=$1
	cn=$2
	san=$3
	cat > "$TEST_DIR/$name.cnf" <<EOF
[ req ]
distinguished_name = dn
x509_extensions = server
prompt = no
[ dn ]
CN = $cn
[ server ]
basicConstraints = CA:false
EOF
	if [ -n "$san" ]; then
		printf 'subjectAltName = %s\n' "$san" >> "$TEST_DIR/$name.cnf"
	fi
	"$OPENSSL" req -new -x509 -key "$TEST_DIR/key.pem" -out "$TEST_DIR/$name.pem" -days 2 \
		-config "$TEST_DIR/$name.cnf" >/dev/null 2>&1
	"$OPENSSL" x509 -in "$TEST_DIR/$name.pem" -outform DER | "$OPENSSL" base64 -A > "$TEST_DIR/$name.b64"
}

make_raw_san_cert() {
	name=$1
	cn=$2
	der=$3
	cat > "$TEST_DIR/$name.cnf" <<EOF
[ req ]
distinguished_name = dn
x509_extensions = server
prompt = no
[ dn ]
CN = $cn
[ server ]
basicConstraints = CA:false
subjectAltName = DER:$der
EOF
	"$OPENSSL" req -new -x509 -key "$TEST_DIR/key.pem" -out "$TEST_DIR/$name.pem" -days 2 \
		-config "$TEST_DIR/$name.cnf" >/dev/null 2>&1
	"$OPENSSL" x509 -in "$TEST_DIR/$name.pem" -outform DER | "$OPENSSL" base64 -A > "$TEST_DIR/$name.b64"
}

check() {
	name=$1
	host=$2
	expected=$3
	"$TEST_PROGRAM" "$TEST_DIR/$name.b64" "$host" "$expected"
}

check_openssl() {
	name=$1
	host=$2
	expected=$3
	if "$OPENSSL" x509 -in "$TEST_DIR/$name.pem" -noout -checkhost "$host" >/dev/null 2>&1; then
		actual=match
	else
		actual=no-match
	fi
	if [ "$actual" != "$expected" ]; then
		echo "OpenSSL: $name for $host: expected $expected, got $actual" >&2
		exit 1
	fi
}

check_openssl_ip() {
	name=$1
	host=$2
	expected=$3
	if "$OPENSSL" x509 -in "$TEST_DIR/$name.pem" -noout -checkip "$host" >/dev/null 2>&1; then
		actual=match
	else
		actual=no-match
	fi
	if [ "$actual" != "$expected" ]; then
		echo "OpenSSL: $name for IP $host: expected $expected, got $actual" >&2
		exit 1
	fi
}

make_cert san-cn-mismatch other.example.test DNS:target.example.test
check san-cn-mismatch target.example.test match
check_openssl san-cn-mismatch target.example.test match

make_cert san-mismatch-cn-match target.example.test DNS:other.example.test
check san-mismatch-cn-match target.example.test no-match
check_openssl san-mismatch-cn-match target.example.test no-match

make_cert cn-only target.example.test ""
check cn-only target.example.test no-match
check_openssl cn-only target.example.test match

make_cert multiple-sans unrelated.example.test DNS:other.example.test,DNS:target.example.test
check multiple-sans target.example.test match
check_openssl multiple-sans target.example.test match

make_cert wildcard-valid unrelated.example.test DNS:*.example.test
check wildcard-valid chat.example.test match
check_openssl wildcard-valid chat.example.test match
check wildcard-valid example.test no-match
check_openssl wildcard-valid example.test no-match
check wildcard-valid nested.chat.example.test no-match
check_openssl wildcard-valid nested.chat.example.test no-match

make_cert wildcard-invalid unrelated.example.test DNS:api.*.example.test
check wildcard-invalid api.chat.example.test no-match
check_openssl wildcard-invalid api.chat.example.test no-match

make_cert prohibited-dns unrelated.example.test DNS:bad_name.example.test
check prohibited-dns bad_name.example.test no-match

# dNSName is an IA5String; embedded NULs and truncated DER must fail closed.
make_raw_san_cert embedded-nul unrelated.example.test 30:04:82:02:61:00
check embedded-nul a no-match
make_raw_san_cert malformed-sans unrelated.example.test 30:03:82:02:61
check malformed-sans a no-match

make_cert idn unrelated.example.test DNS:xn--bcher-kva.de
check idn xn--bcher-kva.de match
if [ "@WITH_LIBIDN@" = "ON" ]; then
	check idn bücher.de match
fi

make_cert ipv4 unrelated.example.test IP:192.0.2.10
check ipv4 192.0.2.10 match
check_openssl_ip ipv4 192.0.2.10 match
check ipv4 192.0.2.11 no-match
check_openssl_ip ipv4 192.0.2.11 no-match

make_cert numeric-dns unrelated.example.test DNS:192.0.2.10
check numeric-dns 192.0.2.10 no-match

make_cert ipv6 unrelated.example.test IP:2001:db8::10
check ipv6 2001:db8::10 match
check_openssl_ip ipv6 2001:db8::10 match
check ipv6 '[2001:db8::10]' match
check ipv6 2001:db8::11 no-match
check_openssl_ip ipv6 2001:db8::11 no-match

# Create a leaf that is expired at the actual test time, signed by a local CA.
mkdir -p "$TEST_DIR/newcerts"
: > "$TEST_DIR/index.txt"
printf '1000\n' > "$TEST_DIR/serial"
cat > "$TEST_DIR/ca-req.cnf" <<EOF
[ req ]
distinguished_name = dn
x509_extensions = ca_extensions
prompt = no
[ dn ]
CN = KSSL local test CA
[ ca_extensions ]
basicConstraints = critical,CA:TRUE
keyUsage = critical,keyCertSign,cRLSign
EOF
"$OPENSSL" req -new -x509 -key "$TEST_DIR/key.pem" -out "$TEST_DIR/ca.pem" -days 3650 \
	-config "$TEST_DIR/ca-req.cnf" >/dev/null 2>&1
"$OPENSSL" req -new -key "$TEST_DIR/key.pem" -out "$TEST_DIR/expired.csr" \
	-subj "/CN=expired.example.test" >/dev/null 2>&1
cat > "$TEST_DIR/ca.cnf" <<EOF
[ ca ]
default_ca = local_ca
[ local_ca ]
database = $TEST_DIR/index.txt
new_certs_dir = $TEST_DIR/newcerts
certificate = $TEST_DIR/ca.pem
private_key = $TEST_DIR/key.pem
serial = $TEST_DIR/serial
default_md = sha256
policy = policy
unique_subject = no
x509_extensions = server
[ policy ]
commonName = supplied
[ server ]
basicConstraints = critical,CA:false
subjectAltName = DNS:expired.example.test
extendedKeyUsage = serverAuth
EOF
"$OPENSSL" ca -config "$TEST_DIR/ca.cnf" -in "$TEST_DIR/expired.csr" \
	-out "$TEST_DIR/expired.pem" -startdate 20200101000000Z -enddate 20210101000000Z \
	-batch -notext >/dev/null 2>&1
"$OPENSSL" x509 -in "$TEST_DIR/expired.pem" -outform DER | "$OPENSSL" base64 -A > "$TEST_DIR/expired.b64"
check expired expired.example.test match
if "$OPENSSL" verify -CAfile "$TEST_DIR/ca.pem" "$TEST_DIR/expired.pem" >/dev/null 2>&1; then
	echo "unexpectedly accepted expired certificate" >&2
	exit 1
fi

# Identity matching is independent from certification-path validation. A
# self-signed leaf still matches its SAN, while OpenSSL rejects its chain.
check san-cn-mismatch target.example.test match
if "$OPENSSL" verify -CAfile "$TEST_DIR/cn-only.pem" "$TEST_DIR/san-cn-mismatch.pem" >/dev/null 2>&1; then
	echo "unexpectedly trusted self-signed certificate" >&2
	exit 1
fi

echo "KSSL peer identity cases passed"
