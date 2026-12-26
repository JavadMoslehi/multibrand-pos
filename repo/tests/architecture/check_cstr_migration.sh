#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
"$cc" -Iinc -std=c89 -pedantic-errors -DRELEASE -fcommon -ffunction-sections -fdata-sections \
    -Werror -Wl,--gc-sections tests/architecture/test_cstr_migration.c \
    src/app/tx/transaction.c src/app/config/terminal_config.c \
    src/hps/string/cstr.c src/hps/memory/hps_mem.c -o "$d/check"
"$d/check"
echo 'PASS amount and key padding, capacity and signed length checks'
