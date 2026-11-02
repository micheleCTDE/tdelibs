#!/bin/sh
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the Trinity Desktop Environment.

set -eu

test_binary=${1:?Pass the built kiconloadertest executable}
library_path=${TDE_HIDPI_TEST_LIBRARY_PATH:?Set isolated TDELibs and TQt library paths}
tqt_library_dir=${TDE_HIDPI_TQT_LIBRARY_DIR:?Set the freshly built TQt library directory}

test_binary=$(realpath "$test_binary")
resolved_tqt=$(LD_LIBRARY_PATH="$library_path" ldd "$test_binary" |
    sed -n 's/.*libtqt-mt\.so[^ ]* => \([^ ]*\).*/\1/p')
case "$resolved_tqt" in
    "$tqt_library_dir"/libtqt-mt.so*) ;;
    *) echo "Test did not resolve the freshly built TQt library: $resolved_tqt" >&2; exit 1 ;;
esac

run_scale()
{
    scale=$1
    disabled=${2:-}
    isolation=$(mktemp -d "${TMPDIR:-/tmp}/tde-iconloader-hidpi.XXXXXX")
    chmod 700 "$isolation"
    mkdir -m 700 "$isolation/home" "$isolation/runtime" "$isolation/tdehome" \
        "$isolation/var" "$isolation/tde-tmp"
    trap 'rm -rf "$isolation"' EXIT HUP INT TERM

    # TDE's cache and socket helpers otherwise fall back to shared /var/tmp paths.
    for temp_kind in cache tmp socket; do
        env -i PATH="$PATH" HOME="$isolation/home" TMPDIR="$isolation" \
            TDEHOME="$isolation/tdehome" TDEVARTMP="$isolation/var" \
            TDETMP="$isolation/tde-tmp" \
            /opt/trinity/bin/lnusertemp "$temp_kind" >/dev/null
    done

    set -- env -i PATH="$PATH" HOME="$isolation/home" TMPDIR="$isolation" \
        TDEHOME="$isolation/tdehome" XDG_RUNTIME_DIR="$isolation/runtime" \
        TDEVARTMP="$isolation/var" TDETMP="$isolation/tde-tmp" \
        LC_NUMERIC=pt_BR.UTF-8 LD_LIBRARY_PATH="$library_path" \
        TQT_UI_SCALE="$scale"
    if [ -n "$disabled" ]; then
        set -- "$@" TQT_UI_SCALE_DISABLE=1
    fi
    timeout 45 "$@" dbus-run-session -- xvfb-run -a -s '-screen 0 800x600x24' \
        "$test_binary" --hidpi-size-check

    rm -rf "$isolation"
    trap - EXIT HUP INT TERM
}

run_scale 1.0
run_scale 1.25
run_scale 1.5
run_scale 1.75
run_scale 2.0
run_scale 1.75 TQT_UI_SCALE_DISABLE=1

echo "Loaded TQt library: $resolved_tqt"
