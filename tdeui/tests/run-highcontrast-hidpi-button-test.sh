#!/bin/bash
# Copyright (c) 2026 Trinity Desktop Project
set -euo pipefail

binary=${1:?Pass the isolated highcontrasthidpibuttontest binary}
plugin_path=${2:?Pass the real HighContrast plugin search path}
library_path=${3:?Pass the private LD_LIBRARY_PATH}
result_root=${4:?Pass a private result directory}
prefix=${5:-}
tqt_source=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-}}
private_desktop=${TDE_HIDPI_PRIVATE_DESKTOP:-}
if [ -z "$private_desktop" ]; then
    [ -n "$tqt_source" ] || { echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT" >&2; exit 2; }
    private_desktop=$("$tqt_source/tests/auto/hidpi/resolve-private-desktop.sh" "$tqt_source")
fi
[ -x "$private_desktop" ] || { echo "private desktop runner is not executable: $private_desktop" >&2; exit 2; }

"$private_desktop" --self-test
mkdir -p "$result_root"

run_case()
{
    label=$1
    scale=$2
    disabled=$3
    wide=$4
    isolation=$(mktemp -d "$result_root/$label.XXXXXX")
    chmod 700 "$isolation"
    mkdir -m 700 -p "$isolation/home/.qt" "$isolation/captures"
    : > "$isolation/home/.qt/qtrc"
    chmod 600 "$isolation/home/.qt/qtrc"
    pd=("$private_desktop"
        --run-dir "$result_root"
        --session-root "$isolation"
        --env "TDEDIRS=$prefix"
        --env "TDE_HIDPI_STYLE_PLUGIN_PATH=$plugin_path" --env "TDE_HIDPI_EXPECT_STYLE_PLUGIN=$plugin_path/styles/highcontrast.so"
        --env "TDE_HIDPI_CAPTURE_DIR=$isolation/captures"
        --env "TDE_HIDPI_HIGHCONTRAST_WIDE_LINES=$wide"
        --env "LD_LIBRARY_PATH=$library_path"
        --env LC_ALL=C.UTF-8)
    if [ -n "$scale" ]; then pd+=(--env "TQT_UI_SCALE=$scale"); fi
    if [ -n "$disabled" ]; then pd+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${pd[@]}" -- "$binary" | tee "$isolation/result.log"
    printf 'ARTIFACTS=%s\n' "$isolation"
}

for wide in 0 1; do
    name=default
    [ "$wide" = 1 ] && name=wide-lines
    run_case "$name-disabled" '' '' "$wide"
    run_case "$name-100" 1.0 '' "$wide"
    run_case "$name-125" 1.25 '' "$wide"
    run_case "$name-150" 1.5 '' "$wide"
    run_case "$name-175" 1.75 '' "$wide"
    run_case "$name-200" 2.0 '' "$wide"
    run_case "$name-optout" 2.0 1 "$wide"
done
