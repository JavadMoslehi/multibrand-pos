#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cat > "$d/test.c" <<'C'
#include "app/terminal/terminal_management.h"
#include <assert.h>
#include <string.h>
typedef struct { char terminal_id[9]; int code; } transaction_t;
static struct { int info_code, keys_code; } payment_switch = {995,996};
static int calls, fail_at, g_connect_to_management;
static const char *fake_tid;
#define terminal_config_get_main_terminal_id() fake_tid
#define terminal_config_get_connection_type() 1
#define CONNECTION_TYPE_HDLC 2
#define net_preconnect(x) 1
#define net_disconnect() ((void)0)
#define net_post_disconnect() ((void)0)
#define LOG_ERR(a,b) ((void)0)
#define TXT(a) ""
#define hps_cstr_has_content(x) ((x)[0]!=0)
#define hps_cstr_length strlen
#define hps_cstr_copy_padded strncpy
static void ui_show_dialog(int mode, int count, ...) {(void)mode; (void)count;}
enum { DIALOG_SHOW_NO_SLEEP,DIALOG_SHOW_ANY_KEY,isoManagement };
static void transaction_init(transaction_t *t,int mode,int code)
{
    (void)mode;
    memset(t,0,sizeof(*t));
    t->code=code;
}
static bool terminal_management_exchange(transaction_t *t,int code,const char *label)
{
    (void)label;
    assert(t->code==code && strcmp(t->terminal_id,fake_tid)==0);
    calls=calls*1000+code;
    if (fail_at==code) return false;
    if (code==995) fake_tid="87654321";
    return true;
}
C
sed -n '/^static bool terminal_management_get_config_from_tabari(/,/^}/p' src/app/terminal/terminal_management.c >> "$d/test.c"
cat >> "$d/test.c" <<'C'
int main(void)
{
    fake_tid="12345678";
    assert(terminal_management_get_config_from_tabari(true) && calls==996);
    calls=0;
    assert(terminal_management_get_config_from_tabari(false) && calls==995996);
    calls=0; fake_tid="";
    assert(terminal_management_get_config_from_tabari(false) && calls==995996);
    calls=0; fail_at=995;
    assert(!terminal_management_get_config_from_tabari(false) && calls==995);
    calls=0; fail_at=996;
    assert(!terminal_management_get_config_from_tabari(false) && calls==995996);
    calls=0; fake_tid="";
    assert(!terminal_management_get_config_from_tabari(true) && calls==0);
    return 0;
}
C
gcc -Iinc -std=c89 -pedantic-errors -Werror=return-type "$d/test.c" -o "$d/probe"
"$d/probe"
echo 'PASS management flow: keys-only, initial and existing TID, failure stops'
