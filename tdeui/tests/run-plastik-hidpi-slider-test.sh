#!/bin/bash
set -euo pipefail

binary=${1:?Pass the isolated plastikhidpislidertest binary}
plugin_path=${2:?Pass the real Plastik plugin search path}
library_path=${3:?Pass the private LD_LIBRARY_PATH}
result_root=${4:?Pass a private result directory}
prefix=${5:-}
style_name=${6:-Plastik}
style_module=${7:-plastik}

private_desktop=${TDE_HIDPI_PRIVATE_DESKTOP:-}
if [ -z "$private_desktop" ]; then
    tqt_source=${TQT_SOURCE_ROOT:-${TQT_BUILD_ROOT:-}}
    [ -n "$tqt_source" ] || { echo "Set TQT_SOURCE_ROOT or TQT_BUILD_ROOT" >&2; exit 2; }
    private_desktop=$("$tqt_source/tests/auto/hidpi/resolve-private-desktop.sh" "$tqt_source")
fi
[ -x "$private_desktop" ] || { echo "private desktop runner is not executable: $private_desktop" >&2; exit 2; }
mkdir -p "$result_root"

run_case()
{
    label=$1
    scale=$2
    disabled=$3
    isolation=$(mktemp -d "$result_root/$label.XXXXXX")
    chmod 700 "$isolation"
    pd=("$private_desktop" --run-dir "$result_root" --screen 800x600x24
        --env "TDEDIRS=$prefix"
        --env "TDE_HIDPI_STYLE_PLUGIN_PATH=$plugin_path" --env "TDE_HIDPI_EXPECT_STYLE_PLUGIN=$plugin_path/styles/$style_module.so"
        --env "TDE_HIDPI_STYLE_NAME=$style_name"
        --env "TDE_HIDPI_STYLE_MODULE=$style_module"
        --env "TDE_HIDPI_CAPTURE_DIR=$isolation"
        --env "LD_LIBRARY_PATH=$library_path" --env LC_ALL=C.UTF-8)
    if [ -n "$scale" ]; then pd+=(--env "TQT_UI_SCALE=$scale"); fi
    if [ -n "$disabled" ]; then pd+=(--env TQT_UI_SCALE_DISABLE=1); fi
    "${pd[@]}" -- "$binary" | tee "$isolation/result.log"
    printf 'ARTIFACTS=%s\n' "$isolation"
}

run_case disabled '' ''
run_case 100 1.0 ''
run_case 125 1.25 ''
run_case 150 1.5 ''
run_case 175 1.75 ''
run_case 200 2.0 ''
run_case optout 2.0 1
