#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
grep -F ' -idirafter "$(SDKDIRECTORY)\include"' ../brand_monitor/build_system/common/toolchain.mk >/dev/null
echo '#error SDK_stddef_shadowed_GCC' > "$d/stddef.h"
echo '#include <stddef.h>' > "$d/posapi.h"
src=src/pal/monitor/pal_terminal_capabilities.c
for mode in POS_DEBUG_FOLLOWUP RELEASE; do
    set -- -std=c89 -pedantic-errors -D_S80_POS "-D$mode=1" -Iinc -Isrc -Isrc/pal/sdk -isystem "$("$cc" -print-file-name=include)"
    if "$cc" "$@" -I"$d" -fsyntax-only "$src" 2>"$d/error"; then exit 1; fi
    grep SDK_stddef_shadowed_GCC "$d/error" >/dev/null
    "$cc" "$@" -idirafter "$d" -include posapi.h -c "$src" -o "$d/$mode.o"
    echo "PASS $mode SDK header order"
done
