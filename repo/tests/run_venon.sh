#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cc=${CC:-gcc}
# Simulate ARM tail padding on the host without changing the product headers.
if [ "${VENON_TEST_PADDED:-0}" = 1 ]; then
  mkdir -p "$tmp/app/tx"
  sed 's/^typedef struct {/typedef struct __attribute__((aligned(4))) {/' \
    inc/app/tx/venon.h > "$tmp/app/tx/venon.h"
  echo 'typedef char padded_venon_must_be_16[(sizeof(venon_t)==16u)?1:-1];' > "$tmp/size_check.inc"
  printf '#include "app/tx/venon.h"\n#include "size_check.inc"\n' | \
    "$cc" -I"$tmp" -Iinc -std=c89 -pedantic-errors -x c -fsyntax-only -
fi
"$cc" -std=c89 -pedantic-errors -Wall -Wextra -Werror -I"$tmp" -Iinc -fsyntax-only \
  src/app/tx/venon.c src/app/tx/transaction_storage.c
# Drive the actual private submenu entry through a test-only wrapper.
cat src/app/menu/app_menu.c > "$tmp/menu.c"
cat >> "$tmp/menu.c" <<'EOF'

menu_result test_enter_venon(void) { return menu_venon(NULL, 0u); }
unsigned int test_menu_usage(void) { return menu_pool_stats().used; }
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
int test_iso_choice(unsigned int choice)
{
    Menu *root=menu_create_text("Support", NULL, NULL, 0u, NULL, NULL, 0u);
    Menu *sub;
    int ok;
    if (!root || !menu_attach_iso(root) || root->submenu.length != 1) return 0;
    sub=root->submenu.data[0];
    if (sub->submenu.length != 2 || choice<1u || choice>2u) return 0;
    sub->selected_index=choice;
    ok=menu_action(menu_get_submenu(sub))==MENU_STAY;
    menu_destroy_menu(root);
    return ok;
}
#endif
EOF
for config in -DRELEASE=1 -DPOS_DEBUG_FOLLOWUP=1; do
echo "Testing $config"
"$cc" -I"$tmp" -Iinc "$config" -E -P src/app/menu/app_menu.c > "$tmp/menu.i"
grep -Eq 'TXT_ID_VENON[ )]*, *menu_venon,' "$tmp/menu.i"
grep -q 'menu_customer_purchase_with_id, obj, obj_size' "$tmp/menu.i"
"$cc" -std=c89 -pedantic-errors -I"$tmp" -Iinc "$config" \
  -fcommon -ffunction-sections -fdata-sections -Wl,--gc-sections -O1 -g \
  -Werror=implicit-function-declaration ${CFLAGS:-} tests/venon_test.c "$tmp/menu.c" \
  src/hps/ui/hps_menu.c src/app/tx/venon.c src/app/tx/transaction_storage.c src/service/transaction_flow.c \
  src/app/tx/transaction.c src/app/customer/customer_venon.c src/service/payment_exchange.c \
  src/app/protocol/monitor_ecd_bridge.c src/app/crypto/des_block.c src/app/ecd/*.c \
  src/hps/iso8583/*.c src/hps/iso8583_msg/*.c src/hps/memory/*.c src/hps/encoding/*.c src/hps/string/*.c \
  src/app/time/date_time.c src/hps/time/hps_datetime.c src/hps/sync/hps_sync.c src/hps/container/hps_bytes_view.c src/hps/container/hps_str_view.c src/hps/container/hps_fixed_vec.c src/hps/container/hps_bitmap.c src/hps/base/*.c \
  -o "$tmp/venon"
"$tmp/venon"
if test "$config" = "-DRELEASE=1"; then
    ! grep -Eq 'menu_select_iso|menu_attach_iso|TXT_ID_ISO_ENGINE' "$tmp/menu.i" || exit 1
else
    grep -q 'menu_attach_iso(managerMenu)' "$tmp/menu.i"
    echo "Repeating in Debug with legacy selected"
    "$tmp/venon" legacy
fi
done
