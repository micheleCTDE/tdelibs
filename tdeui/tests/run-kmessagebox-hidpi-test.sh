#!/bin/sh
set -euo pipefail

binary=${1:?Pass the isolated kmessageboxhidpitest binary}
result_root=${2:?Pass a private result directory}
mkdir -p "$result_root"

run_case()
{
    scale=$1
    arg=$2
    disabled=$3
    isolation=$(mktemp -d "$result_root/private.XXXXXX")
    chmod 700 "$isolation"
    mkdir -m 700 "$isolation/home" "$isolation/tdehome" \
        "$isolation/tmp" "$isolation/runtime"
    set -- env -i HOME="$isolation/home" TDEHOME="$isolation/tdehome" \
        TDETMP="$isolation/tmp" TDEVARTMP="$isolation/tmp" TMPDIR="$isolation/tmp" \
        XDG_RUNTIME_DIR="$isolation/runtime" ICEAUTHORITY="$isolation/iceauthority" \
        TDE_HIDPI_CAPTURE_DIR="$isolation" \
        DCOPSERVER='' PATH=/usr/bin:/bin \
        LD_LIBRARY_PATH=/home/sguerra/tmp/tde-hidpi-r1418/build/tdelibs-integrated/tdeui:/home/sguerra/tmp/tde-hidpi-r1418/build/tdelibs-integrated/tdecore:/home/sguerra/tmp/tde-hidpi-r1418/build/tdelibs-integrated/dcop:/home/sguerra/tmp/tde-hidpi-r1418/build/tdelibs-integrated/tdefx:/home/sguerra/tmp/tde-hidpi-r1418/prefix/integrated/lib
    if [ -n "$scale" ]; then set -- "$@" "TQT_UI_SCALE=$scale"; fi
    if [ -n "$disabled" ]; then set -- "$@" TQT_UI_SCALE_DISABLE=1; fi
    "$@" dbus-run-session -- xvfb-run -a -s '-screen 0 800x600x24' "$binary" "$arg" \
        | tee "$isolation/result.log"
}

run_case '' 1.0 ''
run_case 1.0 1.0 ''
run_case 1.25 1.25 ''
run_case 1.5 1.5 ''
run_case 1.75 1.75 ''
run_case 2.0 2.0 ''
run_case 2.0 1.0 1
