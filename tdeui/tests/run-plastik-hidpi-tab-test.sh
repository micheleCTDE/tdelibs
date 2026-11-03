#!/bin/bash
set -euo pipefail

binary=${1:?Pass the isolated plastikhidpitabtest binary}
plugin_path=${2:?Pass the real Plastik plugin search path}
library_path=${3:?Pass the private LD_LIBRARY_PATH}
result_root=${4:?Pass a private result directory}
prefix=${5:-}
mkdir -p "$result_root"

run_case()
{
    label=$1
    scale=$2
    disabled=$3
    isolation=$(mktemp -d "$result_root/$label.XXXXXX")
    chmod 700 "$isolation"
    mkdir -m 700 "$isolation/home" "$isolation/runtime" \
        "$isolation/tdehome" "$isolation/var" "$isolation/tde-tmp" \
        "$isolation/tmp"
    set -- env -i PATH=/usr/bin:/bin HOME="$isolation/home" \
        TMPDIR="$isolation/tmp" TDEHOME="$isolation/tdehome" \
        TDETMP="$isolation/tde-tmp" TDEVARTMP="$isolation/var" \
        XDG_RUNTIME_DIR="$isolation/runtime" \
        XDG_CONFIG_HOME="$isolation/home/.config" \
        XDG_CACHE_HOME="$isolation/home/.cache" \
        XDG_DATA_HOME="$isolation/home/.local/share" \
        XDG_CONFIG_DIRS="$isolation/config" XDG_DATA_DIRS="$isolation/data" \
        ICEAUTHORITY="$isolation/ice/authority" \
        DBUS_SYSTEM_BUS_ADDRESS="unix:path=$isolation/system-bus" \
        DCOPSERVER='' TDEDIRS="$prefix" \
        TDE_HIDPI_STYLE_PLUGIN_PATH="$plugin_path" \
        TDE_HIDPI_CAPTURE_DIR="$isolation" \
        LD_LIBRARY_PATH="$library_path" LC_ALL=C.UTF-8
    if [ -n "$scale" ]; then set -- "$@" "TQT_UI_SCALE=$scale"; fi
    if [ -n "$disabled" ]; then set -- "$@" TQT_UI_SCALE_DISABLE=1; fi
    "$@" dbus-run-session -- xvfb-run -a -s '-screen 0 800x600x24' \
        "$binary" | tee "$isolation/result.log"
    printf 'ARTIFACTS=%s\n' "$isolation"
}

run_case disabled '' ''
run_case 100 1.0 ''
run_case 125 1.25 ''
run_case 150 1.5 ''
run_case 175 1.75 ''
run_case 200 2.0 ''
run_case optout 2.0 1
