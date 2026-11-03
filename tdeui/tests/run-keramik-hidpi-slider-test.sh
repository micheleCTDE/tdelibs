#!/bin/bash
# Copyright (C) 2026 Trinity Desktop Project
set -euo pipefail

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
exec "$script_dir/run-plastik-hidpi-slider-test.sh" "$@" Keramik keramik
