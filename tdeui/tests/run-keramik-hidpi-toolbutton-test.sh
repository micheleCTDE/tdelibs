#!/bin/bash
set -euo pipefail
binary=${1:?Pass the isolated keramikhidpitoolbuttontest binary}
plugin_path=${2:?Pass the real Keramik plugin search path}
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

mkdir -p "$result_root"
for row in "disabled::" "100:1.0:" "125:1.25:" "150:1.5:" "175:1.75:" "200:2.0:" "optout:2.0:1"; do
  IFS=: read -r label scale disabled <<< "$row"
  capture=$(mktemp -d "$result_root/$label.XXXXXX")
  chmod 700 "$capture"
  args=("$private_desktop"
        --run-dir "$result_root" --screen 800x600x24
        --env "TDEDIRS=$prefix" --env "TDE_HIDPI_STYLE_PLUGIN_PATH=$plugin_path" --env "TDE_HIDPI_EXPECT_STYLE_PLUGIN=$plugin_path/styles/keramik.so"
        --env "TDE_HIDPI_CAPTURE_DIR=$capture" --env "LD_LIBRARY_PATH=$library_path" --env LC_ALL=C.UTF-8)
  if [[ -n "$scale" ]]; then args+=(--env "TQT_UI_SCALE=$scale"); fi
  if [[ -n "$disabled" ]]; then args+=(--env TQT_UI_SCALE_DISABLE=1); fi
  "${args[@]}" -- "$binary" | tee "$capture/result.log"
  printf 'ARTIFACTS=%s\n' "$capture"
done
