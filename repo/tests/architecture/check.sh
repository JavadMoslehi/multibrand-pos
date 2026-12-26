#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
flags="src/app/i18n/text.c src/app/i18n/language.c src/hps/i18n/hps_i18n.c -Iinc -std=c89 -pedantic-errors -fcommon -ffunction-sections -fdata-sections -Wl,--gc-sections"
$cc $flags -DRELEASE src/service/transaction_flow.c -pthread tests/architecture/test_exchange.c src/service/payment_exchange.c \
    src/pal/posix/pal_posix_sync.c src/hps/sync/hps_sync.c src/hps/memory/hps_byte_buffer.c \
    src/hps/memory/hps_mem.c -o "$d/exchange"
"$d/exchange"
echo 'PASS alternate switch, error paths and 4000 exchanges'
$cc $flags -DRELEASE tests/architecture/test_match.c src/app/protocol/monitor_ecd_bridge.c \
    src/hps/string/cstr.c src/hps/memory/hps_mem.c -o "$d/match"
"$d/match"
echo 'PASS ECD STAN and TID correlation'
$cc $flags -DPOS_DEBUG_FOLLOWUP=1 src/service/transaction_flow.c tests/ecd/test_followup_once.c src/app/tx/transaction.c \
    src/app/config/terminal_config.c -o "$d/follow"
"$d/follow"
echo 'PASS one-shot follow-up'
$cc $flags -DRELEASE tests/architecture/test_flow.c src/service/transaction_flow.c \
    src/app/tx/transaction.c src/hps/memory/hps_mem.c src/hps/string/cstr.c \
    -o "$d/flow"
"$d/flow"
echo 'PASS transaction roles, follow-up mapping, config, checkpoint isolation and retries'
$cc $flags -DRELEASE src/service/transaction_flow.c tests/architecture/test_fifo.c src/app/terminal/followup_queue.c \
    src/app/tx/transaction.c src/hps/memory/hps_mem.c src/hps/memory/hps_byte_buffer.c \
    src/hps/string/cstr.c src/hps/base/hps_policy.c -o "$d/fifo"
(cd "$d" && ./fifo && ! grep -a -q FAKE_TRACK_SENTINEL Q0220 Q0420 && ./fifo restart)
echo 'PASS persistent FIFO, restart, duplicate, short write, failed correlation, retry, capacity and corruption'
for std in c89 c99; do
    $cc -Iinc -std="$std" -pedantic-errors -fsyntax-only src/app/log/debug.c src/hal/device/hal_debug.c
    $cc -Iinc -std="$std" -pedantic-errors -DRELEASE -fsyntax-only src/app/log/debug.c src/hal/device/hal_debug.c
done
echo 'PASS C89 and C99 debug/release syntax'
sh tests/ecd/check_purchase.sh
echo 'PASS ECD purchase'
python3 tests/architecture/check_layers.py

$cc -Iinc -std=c89 -pedantic-errors -Wall -Wextra -Werror tests/architecture/test_model.c \
    src/pal/monitor/pal_model.c src/hps/base/hps_object_text.c -o "$d/model"
"$d/model"
echo 'PASS Monitor model matrix'
$cc $flags -DRELEASE tests/architecture/test_apdu.c src/hal/card/hal_*apdu.c \
    src/hps/memory/hps_mem.c -o "$d/apdu"
"$d/apdu"
echo 'PASS APDU reset and command bounds'
$cc $flags -DRELEASE tests/architecture/test_mobile.c src/app/terminal/terminal.c src/service/mobile_link.c \
    src/hps/string/cstr.c src/hps/memory/hps_mem.c -o "$d/mobile"
"$d/mobile"
"$d/mobile" sim
"$d/mobile" ppp
echo 'PASS simulated modem startup, PPP timing, signal expiry and icon recovery'

mkdir "$d/include"
for layer in base hal pal hps diagnostics build; do
    ln -s "$PWD/inc/$layer" "$d/include/$layer"
done
for header in inc/hal/*/*.h inc/pal/*/*.h; do
    printf '#include "%s"\ntypedef int header_probe_t;\n' "${header#inc/}" | "$cc" -I"$d/include" -std=c89 -pedantic-errors -fsyntax-only -x c -
done
for mode in -DRELEASE -DPOS_DEBUG_FOLLOWUP=1; do
    "$cc" -I"$d/include" -std=c89 -pedantic-errors "$mode" -fsyntax-only src/hal/*/*.c
    "$cc" -Iinc -std=c89 -pedantic-errors "$mode" -fsyntax-only src/service/*.c src/app/menu/menu_render.c src/app/ui/wifi_setup.c
done
echo 'PASS independent HAL and PAL headers, isolated HAL, service and UI syntax'
sh tests/i18n/check.sh
sh tests/barcode/check.sh
