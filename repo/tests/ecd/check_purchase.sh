#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
${CC:-gcc} -std=c89 -pedantic-errors -DRELEASE -ffunction-sections -fdata-sections -Iinc \
    tests/ecd/test_purchase.c src/app/tx/venon.c src/app/ecd/*.c src/hps/iso8583/*.c \
    src/hps/container/*.c src/hps/string/*.c src/hps/base/hps_policy.c \
    src/hps/encoding/hps_hex.c src/hps/encoding/hps_number_text.c \
    src/hps/memory/hps_mem.c src/hps/memory/hps_byte_buffer.c \
    -Wl,--gc-sections -o "$work/purchase"
"$work/purchase"
