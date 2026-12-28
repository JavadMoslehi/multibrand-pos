#!/bin/sh
# Native smoke test. Both backends must yield the same partial link for each mode.
set -eu
cd "$(dirname "$0")/../../../brand_monitor/build_system"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for config in Debug Release; do
    mode=$(printf '%s' "$config" | tr '[:upper:]' '[:lower:]')
    c="$work/cmake-$mode"
    m="$work/meson-$mode"
    cmake -G Ninja -S cmake -B "$c" -DMONITOR_HOST_CHECK=ON -DCMAKE_BUILD_TYPE="$config"
    cmake --build "$c" --parallel 4
    meson setup "$m" meson -Dhost_check=true --buildtype "$mode"
    meson compile -C "$m" -j 4
    test -s "$c/PaxMonitor-host.o"
    cmp "$c/PaxMonitor-host.o" "$m/PaxMonitor-host.o"
    echo "PASS $config CMake and Meson host objects match"
done
