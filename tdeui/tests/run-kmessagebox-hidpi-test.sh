#!/bin/bash
set -euo pipefail

binary=${1:?Pass the isolated kmessageboxhidpitest binary}
result_root=${2:?Pass a private result directory}
tqt_library_path=${3:?Pass the experimental TQt/TDELibs LD_LIBRARY_PATH}
tqt_source=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-}}
private_desktop=${TDE_HIDPI_PRIVATE_DESKTOP:-}
if [ -z "$private_desktop" ]; then
    [ -n "$tqt_source" ] || { echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT" >&2; exit 2; }
    private_desktop=$("$tqt_source/tests/auto/hidpi/resolve-private-desktop.sh" "$tqt_source")
fi
[ -x "$private_desktop" ] || { echo "private desktop runner is not executable: $private_desktop" >&2; exit 2; }

mkdir -p "$result_root"

run_case()
{
    scale=$1
    arg=$2
    disabled=$3
    isolation=$(mktemp -d "$result_root/private.XXXXXX")
    chmod 700 "$isolation"
    pd=("$private_desktop"
        --run-dir "$result_root" --screen 800x600x24 --session-root "$isolation"
        --env "TDE_HIDPI_CAPTURE_DIR=$isolation"
        --env "LD_LIBRARY_PATH=$tqt_library_path")
    if [ -n "$scale" ]; then pd+=(--env "TQT_UI_SCALE=$scale"); fi
    if [ -n "$disabled" ]; then pd+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${pd[@]}" -- "$binary" "$arg" | tee "$isolation/result.log"

}

run_case '' 1.0 ''
run_case 1.0 1.0 ''
run_case 1.25 1.25 ''
run_case 1.5 1.5 ''
run_case 1.75 1.75 ''
run_case 2.0 2.0 ''
run_case 2.0 1.0 1
