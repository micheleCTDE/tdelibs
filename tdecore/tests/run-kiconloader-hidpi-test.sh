#!/bin/bash
# Copyright (C) 2026 Trinity Desktop Project
# This file is part of the Trinity Desktop Environment.

set -eu

test_binary=${1:?Pass the built kiconloadertest executable}
library_path=${TDE_HIDPI_TEST_LIBRARY_PATH:?Set isolated TDELibs and TQt library paths}
tqt_library_dir=${TDE_HIDPI_TQT_LIBRARY_DIR:?Set the freshly built TQt library directory}
result_root=${TDE_HIDPI_RESULT_DIR:?Set a private result directory}
prefix=${5:-}
tqt_source=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-}}
private_desktop=${TDE_HIDPI_PRIVATE_DESKTOP:-}
if [ -z "$private_desktop" ]; then
    [ -n "$tqt_source" ] || { echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT" >&2; exit 2; }
    private_desktop=$("$tqt_source/tests/auto/hidpi/resolve-private-desktop.sh" "$tqt_source")
fi
[ -x "$private_desktop" ] || { echo "private desktop runner is not executable: $private_desktop" >&2; exit 2; }

test_binary=$(realpath "$test_binary")
[ -x "$test_binary" ] || { echo "test binary is not executable: $test_binary" >&2; exit 2; }
expected_tqt=$(realpath "$tqt_library_dir/libtqt-mt.so.3")
resolved_tqt=
old_ifs=$IFS
IFS=:
for directory in $library_path; do
    if [ -f "$directory/libtqt-mt.so.3" ]; then
        resolved_tqt=$(realpath "$directory/libtqt-mt.so.3")
        break
    fi
done
IFS=$old_ifs
[ -n "$resolved_tqt" ] && [ "$resolved_tqt" = "$expected_tqt" ] || {
    echo "LD_LIBRARY_PATH selects $resolved_tqt, expected $expected_tqt" >&2
    exit 1
}
mkdir -p "$result_root"

run_scale()
{
    scale=$1
    disabled=${2:-}
    isolation=$(mktemp -d "$result_root/$scale.XXXXXX")
    chmod 700 "$isolation"
    args=("$private_desktop" --run-dir "$result_root" --timeout 45 --screen 800x600x24
        --env "TDE_HIDPI_CAPTURE_DIR=$isolation"
        --env "LD_LIBRARY_PATH=$library_path" --env LC_NUMERIC=pt_BR.UTF-8
        --env "TQT_UI_SCALE=$scale")
    if [ -n "$prefix" ]; then args+=(--env "TDEDIRS=$prefix"); fi
    if [ -n "$disabled" ]; then args+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${args[@]}" -- "$test_binary" --hidpi-size-check | tee "$isolation/result.log"
    printf 'ARTIFACTS=%s\n' "$isolation"
}

run_scale 1.0
run_scale 1.25
run_scale 1.5
run_scale 1.75
run_scale 2.0
run_scale 1.75 TQT_UI_SCALE_DISABLE=1

echo "Expected TQt canonical path: $expected_tqt; runtime mapping is recorded by run-private-desktop"
