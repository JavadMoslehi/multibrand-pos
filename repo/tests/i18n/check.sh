#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
src="src/app/i18n/text.c src/app/i18n/language.c src/hps/i18n/hps_i18n.c"
$cc -Iinc -std=c89 -pedantic-errors -Wall -Wextra -Werror $src tests/i18n/test_text.c -o "$d/text"
"$d/text"
$cc -Iinc -std=c89 -pedantic-errors -DRELEASE -ffunction-sections -fdata-sections -Wl,--gc-sections \
    $src tests/i18n/test_dialog.c src/app/ui/app_ui.c src/hps/base/hps_object_text.c src/hps/string/cstr.c src/hps/memory/hps_mem.c -o "$d/dialog"
"$d/dialog"
echo 'PASS bilingual catalog, menu language change, fallback, borrowed strings and dialog capacity'
$cc -Iinc -std=c89 -pedantic-errors -Wall -Wextra -Werror src/hps/i18n/hps_i18n.c tests/i18n/test_hps_i18n.c -o "$d/independent"
"$d/independent"
echo 'PASS freestanding i18n API with two contexts and three languages'
