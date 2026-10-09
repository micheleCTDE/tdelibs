#!/bin/sh
set -eu

build_dir='@CMAKE_BINARY_DIR@'
test_program='@CMAKE_CURRENT_BINARY_DIR@/tdeioputsafetytest'
worker="$build_dir/tdeioslave/file/tdeio_file.so"
tdebuildsycoca=${TDE_BUILDSYCOCA:-@TDE_BUILDSYCOCA_EXECUTABLE@}
if [ -z "$tdebuildsycoca" ]; then
  tdebuildsycoca=$(command -v tdebuildsycoca || true)
fi
if [ -z "$tdebuildsycoca" ]; then
  echo "Set TDE_BUILDSYCOCA to the installed tdebuildsycoca executable." >&2
  exit 2
fi
tde_prefix=${TDE_PREFIX:-$(dirname "$(dirname "$tdebuildsycoca")")}
dcopserver="$tde_prefix/bin/dcopserver"
lib_path="$build_dir/tdeio:$build_dir/tdeui:$build_dir/tdecore:$build_dir/dcop:$tde_prefix/lib"
original_ld_library_path=${LD_LIBRARY_PATH:-}

if [ ! -x "$test_program" ] || [ ! -f "$worker" ] ||
   [ ! -x "$tdebuildsycoca" ] || [ ! -x "$dcopserver" ]; then
  echo "Build tdeioputsafetytest and tdeio_file, and provide the installed TDE runtime." >&2
  exit 2
fi

root=
dcop_pid=
cleanup()
{
  if [ -n "$dcop_pid" ]; then
    kill "$dcop_pid" 2>/dev/null || true
    wait "$dcop_pid" 2>/dev/null || true
    dcop_pid=
  fi
  if [ -n "$root" ]; then
    case "$root" in
      "${TMPDIR:-/tmp}"/tdeio-put-safety.??????)
        rm -rf -- "$root"
        root=
        ;;
      *)
        echo "Refusing to remove unexpected test directory: $root" >&2
        ;;
    esac
  fi
}
trap cleanup EXIT HUP INT TERM

run_case()
{
  test_case=$1
  mark_partial=$2
  sentinel=$3
  root=$(mktemp -d "${TMPDIR:-/tmp}/tdeio-put-safety.XXXXXX")
  home="$root/home"
  prefix="$root/prefix"
  work="$root/work"
  mkdir -p "$home/share/config" "$prefix/lib/trinity" "$work"
  ln -s "$worker" "$prefix/lib/trinity/tdeio_file.so"
  sed "s|^libdir=.*|libdir='$prefix/lib/trinity'|" \
    "$build_dir/tdeioslave/file/tdeio_file.la" > "$prefix/lib/trinity/tdeio_file.la"
  printf '[<default>]\nMarkPartial=%s\n' "$mark_partial" > \
    "$home/share/config/tdeio_filerc"
  if [ "$sentinel" = yes ]; then
    printf 'sentinel data' > "$work/.part"
    printf 'sentinel data' > "$work/a"
    printf 'sentinel data' > "$work/a.part"
  fi

  export HOME="$home" TDEHOME="$home"
  export TDEDIRS="$prefix:$tde_prefix"
  export ICEAUTHORITY="$home/.ICEauthority"
  export LD_LIBRARY_PATH="$lib_path${original_ld_library_path:+:$original_ld_library_path}"
  export TDE_FORK_SLAVES=1
  unset DCOPSERVER DCOP_SERVER DISPLAY XAUTHORITY
  "$tdebuildsycoca" --noincremental --nosignal >/dev/null

  "$dcopserver" --nofork > "$root/dcopserver.log" 2>&1 &
  dcop_pid=$!
  attempt=0
  until "$dcopserver" --serverid >/dev/null 2>&1; do
    attempt=$((attempt + 1))
    if [ "$attempt" -ge 20 ]; then
      cat "$root/dcopserver.log" >&2
      return 1
    fi
    sleep 0.25
  done

  (cd "$work" && I825_TEST_CASE="$test_case" \
    I825_SENTINEL="$sentinel" I825_MARK_PARTIAL="$mark_partial" \
    "$test_program")
  kill "$dcop_pid"
  wait "$dcop_pid" 2>/dev/null || true
  dcop_pid=
  cleanup
}

for mark_partial in true false; do
  run_case nul "$mark_partial" yes
  run_case nul "$mark_partial" no
  run_case valid "$mark_partial" no
done
