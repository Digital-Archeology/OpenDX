#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Exercise the installed executive without launching the GUI.
set -euo pipefail

if [[ $# -ne 1 ]]; then
    echo "Usage: $0 /path/to/staged/dx" >&2
    exit 2
fi

root=$(cd "$1" && pwd)
export DXROOT="$root" DXEXECROOT="$root"
exec_path="$root/bin_linux/dxexec"
test -x "$exec_path"
test -x "$root/bin_linux/dxui"
test -s "$root/lib/dx.mdf"

version=$(timeout 30s "$exec_path" -v)
printf '%s\n' "$version"
grep -Fq 'Open Visualization Data Explorer Executive, version' <<<"$version"

# Feed a real script to the executive, not merely --help. EOF terminates
# script mode after work is complete. Use one processor and a bounded arena.
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
cat > smoke.net <<'DX'
result = Compute("$0 + $1", 19, 23);
Echo("OPEN_DX_CI_RESULT", result);
DX
if ! timeout 90s "$exec_path" -p 1 -M 128 < smoke.net > smoke.log 2>&1; then
    cat smoke.log
    exit 1
fi
cat smoke.log
grep -Eq 'OPEN_DX_CI_RESULT[^0-9]*42([^0-9]|$)' smoke.log
