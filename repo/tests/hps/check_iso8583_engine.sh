#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT HUP INT TERM
cc=${CC:-gcc}
sed -n '/hps_vec_storage(frame, uint8_t, 264) = {/,/};/p' tests/ecd/test_purchase.c |
    sed '1d;$d' > "$d/purchase_frame.h"
test -s "$d/purchase_frame.h"
for mode in -DRELEASE=1 -DPOS_DEBUG_FOLLOWUP=1; do
    "$cc" -std=c89 -pedantic-errors -Wall -Wextra -Werror -fno-builtin \
        -Iinc -I"$d" -pthread "$mode" ${CFLAGS:--Os} tests/hps/test_iso8583_engine.c \
        src/hps/iso8583_engine/*.c src/hps/memory/hps_byte_buffer.c \
        src/hps/memory/hps_mem.c src/hps/memory/hps_mempool.c \
        src/hps/sync/hps_sync.c src/hps/encoding/hps_hex.c -o "$d/iso"
    "$d/iso"
    echo "PASS $mode: pool, content, binary MTI, MAC callbacks, ECD 264 bytes, 192 slots, malformed input, 4 x 2000 concurrent cycles"
done
