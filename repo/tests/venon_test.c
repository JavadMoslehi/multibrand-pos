/* Host-only test. Fake device, storage and switch replies, no external I/O. */
#include "app/menu/menu.h"
#include <assert.h>
#include "app/crypto/des_block.h"
#include "service/payment_switch.h"
#include <stdio.h>
#include <string.h>
#include "app/tx/transaction.h"
#include "app/tx/transaction_storage.h"
#include "app/ecd/ecd_switch_codec.h"
#include "app/ecd/ecd_tlv.h"
#include "hps/ui/hps_menu.h"
#include "hps/iso8583_engine/hps_iso8583_ecd_profile.h"
#include "service/transaction_flow.h"
#include "hps/iso8583_engine/hps_iso8583_engine.h"
#include "hps/encoding/hps_hex.h"
#include "pal/device/pal_system.h"

network_settings_t g_terminal_network_settings;
static unsigned char disk[8192];
static file_management handle;

int file_management_write_in_file(file_management *f, void *p, int n) {
    assert(f == &handle && n > 0 && (size_t)n <= sizeof(disk));
    memcpy(disk,p,n);
    return n;
}
int file_management_read_from_file(file_management *f, void *p, int n) {
    assert(f == &handle && n > 0 && (size_t)n <= sizeof(disk));
    memcpy(p,disk,n);
    return n;
}
hps_status_t pal_system_read_serial_number(char *s, size_t n) {
    assert(n >= 13); strcpy(s,"123456789012"); return HPS_OK;
}
unsigned char terminal_config_get_connection_type(void) { return CONNECTION_TYPE_LAN; }
static char *stored_tid = "12345678";
static bool keys_ready = true;
char *terminal_config_get_main_terminal_id(void) { return stored_tid; }
bool terminal_config_has_working_keys(void) { return keys_ready; }
int terminal_config_get_mac_key(char *s,int n) {
    assert(n >= 33); memset(s,'1',32); s[32]=0; return 0;
}
int terminal_config_get_stan(void) { assert(0); return 0; }
static int stan;
int terminal_config_next_stan(void) { return ++stan; }
bool terminal_config_save_file(void) { assert(0); return false; }
bool terminal_config_install_working_keys(const char *a,const char *b,const char *c) {
    (void)a; (void)b; (void)c; assert(0); return false;
}
#define FORBID_SETTER(name) void terminal_config_set_main_##name(char *s) { (void)s; assert(0); }
FORBID_SETTER(terminal_id)
FORBID_SETTER(merchant_id)
FORBID_SETTER(merchant_name)
FORBID_SETTER(merchant_phone_number)
FORBID_SETTER(merchant_postal_code)

static payment_exchange_t exchange;
static hps_byte_buffer_t test_buffer(uint8_t *bytes, size_t capacity)
{
    hps_byte_buffer_t out;
    assert(hps_byte_buffer_init(&out, bytes, capacity) == HPS_OK);
    return out;
}

/* One test DTO at a time. A missing release makes the next init fail. */
HPS_BUFFER_POOL_DEFINE(test_pool, 2048u, 1u)

static void start_dto(hps_iso8583_dto_t *dto)
{
    assert(hps_iso8583_dto_init(dto, test_pool_raw(), hps_lock_single_owner()) == HPS_OK);
}

static void read_request(hps_iso8583_dto_t *dto, const uint8_t *bytes, size_t length)
{
    hps_iso8583_ctx_t ctx;
    start_dto(dto);
    ctx.dto = dto;
    ctx.prf = &hps_iso8583_ecd_request;
    assert(hps_iso8583_msg_unpack(&ctx, bytes, length) == length);
}

static void write_response(hps_byte_buffer_t *out, hps_iso8583_dto_t *dto)
{
    hps_iso8583_ctx_t ctx;
    hps_iso8583_msg_t meta;
    ctx.dto = dto;
    ctx.prf = &hps_iso8583_ecd_response;
    assert(hps_iso8583_msg_append(out, &ctx, &meta) == HPS_OK);
    assert(hps_iso8583_dto_release(dto) == HPS_OK);
}

static bool put_text(hps_iso8583_dto_t *dto, uint16_t de, const char *s)
{
    return hps_iso8583_dto_set(dto, de, (const uint8_t *)s, strlen(s)) == HPS_OK;
}

static size_t read_text(const hps_iso8583_dto_t *dto, uint16_t de, char *out, size_t cap)
{
    size_t n;
    hps_status_t st;
    assert(cap);
    st = hps_iso8583_dto_get(dto, de, (uint8_t *)out, cap-1u, &n);
    if (st == HPS_ERR_OUT_OF_RANGE) return 0u;
    assert(st == HPS_OK);
    out[n] = '\0';
    return n;
}

static bool read_mti(const hps_iso8583_dto_t *dto, char *out)
{
    out[4] = '\0';
    return hps_iso8583_dto_get_mti(dto, (uint8_t *)out) == HPS_OK;
}

static bool has_field(const hps_iso8583_dto_t *dto, uint16_t de)
{
    bool present;
    assert(hps_iso8583_dto_has(dto, de, &present) == HPS_OK);
    return present;
}

static unsigned field_count(const hps_iso8583_dto_t *dto)
{
    uint16_t i;
    unsigned n = 0u;
    for (i = 1u; i <= HPS_ISO8583_FIELDS; ++i)
        if (has_field(dto, i)) ++n;
    return n;
}

static void check_request(transaction_t *t, const char *mti, const char *proc,
                          const char *func, const char *de48)
{
    uint8_t bytes[1024];
    hps_byte_buffer_t b = test_buffer(bytes, sizeof(bytes));
    hps_iso8583_dto_t msg;
    char field[64];
    bool initial = !strcmp(mti,"0100") || !strcmp(mti,"0200");
    assert(transaction_flow_encode(&exchange,t,&b));
    assert(b.length > 5 && bytes[0]==0x60);
    read_request(&msg,bytes+5,b.length-5);
    assert(read_mti(&msg,field) && !strcmp(field,mti));
    assert(read_text(&msg,3,field,sizeof(field))==6 && !strcmp(field,proc));
    if (t->c_iso_msg_type==isoVenonRegister) assert(!has_field(&msg,4));
    else assert(read_text(&msg,4,field,sizeof(field))==12 && !strcmp(field,t->amount));
    assert(read_text(&msg,62,field,sizeof(field))>=5 && !strncmp(field+2,func,3));
    assert(has_field(&msg,48)==(de48!=NULL));
    if (de48) assert(read_text(&msg,48,field,sizeof(field))==strlen(de48) && !strcmp(field,de48));
    assert(has_field(&msg,2) && has_field(&msg,64));
    assert(has_field(&msg,35)==initial && has_field(&msg,52)==initial);
    assert(has_field(&msg,37)==(!strcmp(mti,"0220")));
    if (t->c_iso_msg_type==isoVenonRegister) {
        static const unsigned fields[]={2,3,11,12,13,22,24,25,35,41,48,49,52,62,64};
        size_t i;
        for (i=0;i<sizeof(fields)/sizeof(fields[0]);++i)
            assert(has_field(&msg,fields[i]));
    }
    assert(field_count(&msg) == (initial ? (de48 && t->c_iso_msg_type!=isoVenonRegister ? 16 : 15) : (!strcmp(mti,"0220") ? 15 : 14)));
    assert(hps_iso8583_dto_release(&msg) == HPS_OK);
}

static bool reply(transaction_t *t, const char *mti, const char *proc, const char *stan,
                  const char *tid, const char *rc, const char *offer, const char *rrn)
{
    uint8_t bytes[1024] = {0x60,1,0x29,1,0x29};
    hps_byte_buffer_t out = test_buffer(bytes+5, sizeof(bytes)-5);
    hps_iso8583_dto_t m;
    start_dto(&m);
    assert(hps_iso8583_dto_set_mti(&m,(const uint8_t *)(mti)) == HPS_OK);
    assert(put_text(&m,3,proc) && put_text(&m,4,"000000100000"));
    assert(put_text(&m,11,stan) && put_text(&m,39,rc) && put_text(&m,41,tid));
    if (rrn) assert(put_text(&m,37,rrn));
    if (offer) assert(put_text(&m,48,offer));
    write_response(&out, &m);
    return transaction_flow_decode(&exchange,t,bytes,(int)out.length+5);
}

static transaction_t sample(void)
{
    transaction_t t={0};
    t.c_iso_msg_type=isoVenonInquiry;
    t.reference.stan=123;
    t.date_time.gregorian.year=2026;
    t.date_time.gregorian.month=12;
    t.date_time.gregorian.day=23;
    strcpy(t.terminal_id,"12345678");
    strcpy(t.card.track2,"1234567890123456=3012101000000000");
    strcpy(t.card.encrypted_pin,"1111111111111111");
    strcpy(t.amount,"000000100000");
    return t;
}

/* Verify the actual legacy bytes as well as a round trip. In particular,
 * nonzero padding in the runtime type must never reach the record. */
static void check_storage_layout(void)
{
    static const char expected[]="V2123456789012";
    transaction_t t=sample(), stored={0};
    size_t i, n=(size_t)transaction_storage_size();
    assert(n>=sizeof(expected) && n<=sizeof(disk));
    t.c_iso_msg_type=isoVenonPurchase;
    strcpy(t.amount,"999999999999");
    memset(&t.service.venon,0x5a,sizeof(t.service.venon));
    t.service.venon.market='2';
    strcpy(t.service.venon.credit,"123456789012");
    assert(transaction_storage_write_pending(&handle,&t)==(int)n);
    for(i=0;i+sizeof(expected)<=n;++i) {
        if(!memcmp(disk+i,expected,sizeof(expected))) break;
    }
    assert(i+sizeof(expected)<=n);
    assert(transaction_storage_read(&handle,&stored)==(int)n);
    assert(stored.service.venon.market=='2');
    assert(!strcmp(stored.service.venon.credit,"123456789012"));
    disk[i+sizeof(expected)-1]='9';
    assert(transaction_storage_read(&handle,&stored)==0);
    disk[i+sizeof(expected)-1]=0;
    disk[i]='X';
    assert(transaction_storage_read(&handle,&stored)==0);
    printf("PASS storage: venon_t=%zu, slot=%zu, record=%zu, offset=%zu\n",
           sizeof(venon_t),sizeof(expected),n,i);
}

static void scenario(const char *offer, bool use, const char *de48, const char *paid)
{
    transaction_t t=sample(), stored={0};
    char card[13];
    assert(!transaction_is_financial_type(&t));
    check_request(&t,"0100","100111","108",NULL);
    assert(reply(&t,"0110","100111","000123","12345678","00",offer,NULL));
    assert(t.result.action_code==0 && !transaction_can_confirm(&t));
    assert(venon_select_credit(&t.service.venon,t.amount,use));
    assert(venon_paid_amount(&t.service.venon,t.amount,card) && !strcmp(paid,card));
    t.c_iso_msg_type=isoVenonPurchase;
    t.reference.stan=124;
    assert(transaction_is_financial_type(&t));
    check_request(&t,"0200","100112","282",de48);
    t.result.communication_error=COMM_ERR_RECEIVETIMEOUT;
    assert(transaction_should_it_be_reversed(&t) && !transaction_can_confirm(&t));
    assert(transaction_storage_write_pending(&handle,&t)==transaction_storage_size());
    assert(transaction_storage_read(&handle,&stored)==transaction_storage_size());
    assert(!strstr(stored.card.track2,"3012101") && strcmp(stored.card.encrypted_pin,t.card.encrypted_pin));
    stored.c_iso_msg_type=transaction_followup_kind(&stored,false);
    check_request(&stored,"0420","100112","400",de48);
    assert(reply(&stored,"0430","100112","000124","12345678","00",NULL,NULL));
    check_request(&t,"0200","100112","282",de48);
    assert(reply(&t,"0210","100112","000124","12345678","00",NULL,"123456789123"));
    assert(transaction_can_confirm(&t) && !transaction_should_it_be_reversed(&t));
    assert(transaction_storage_write_pending(&handle,&t)==transaction_storage_size());
    assert(transaction_storage_read(&handle,&stored)==transaction_storage_size());
    stored.c_iso_msg_type=transaction_followup_kind(&stored,true);
    check_request(&stored,"0220","100112","215",de48);
    assert(reply(&stored,"0230","100112","000124","12345678","00",NULL,"123456789123"));
    assert(transaction_storage_write(&handle,&t)==transaction_storage_size());
    assert(transaction_storage_read(&handle,&stored)==transaction_storage_size());
    assert(!strcmp(stored.card.track2,"123456******3456="));
    assert(stored.service.venon.market==t.service.venon.market);
    assert(!strcmp(stored.service.venon.credit,t.service.venon.credit));
}
/* Exercise the customer controller, transaction_send and transport together.
 * The UI, device, file system and switch are in-memory test doubles. */
#include "app/customer/customer_flow.h"
#include "app/i18n/text.h"
#include "hal/net/hal_exchange_lock.h"
#include "app/terminal/followup_queue.h"
#include <stdarg.h>

enum fault { NORMAL, DECLINED, TIMEOUT, SHORT_WRITE, DISK_FULL, SAVE_FAILED, BAD_OFFER, PENDING, DUPLICATE, BAD_PHONE, BAD_CODE, CANCEL_PHONE, CANCEL_CODE, CANCEL_PIN, NO_STAN,
    SKIP_ID, CLEAR_ID, SHORT_ID, REPEATED_ID, FIX_ID, ID_TIMEOUT, RETRY_SKIP };
static int id_errors, pin_prompts;
static const char *quote = "90072|30000";
static int balance_shown;
static enum fault fault;
static int registrations, receipts, print_prompt, duplicate_prompt, input_count;
static bool registering;
#ifndef RELEASE
#include "diagnostics/debug_log_fn.h"
void debug_log_noop(unsigned int mod, const char *fmt, ...) {}
debug_log_fn_t debug_log_at(unsigned char level, const char *file, const char *func, long line, int scope, int enabled)
{ return debug_log_noop; }
unsigned int log_mod_to_id(unsigned int m) { return m; }
bool hps_log_should_emit(unsigned int m,unsigned char l,int s,int f) { return false; }
void debug_log_emit(unsigned char l,unsigned int m,const char *s,const char *f,long n,const char *fmt,...) { assert(0); }
void debug_log_hex(unsigned char l,unsigned int m,const char *s,const char *f,long n,const char *title,const void *data,size_t len) { assert(0); }
void transaction_debug_at(const char *s,const transaction_t *tx,const char *file,const char *func,long line) { assert(!registering); }
enum terminal_debug_followup terminal_config_debug_current(void) { return TERMINAL_DEBUG_OFF; }
void terminal_config_debug_end(void) {}
void terminal_config_debug_begin(void) {}
bool terminal_config_debug_hold_active(void) { return false; }
#endif
static int inquiries, debits, encryptions, has_file, confirm, key;
static char selected[16];
Timer g_menu_timer;
bool m_force_disconnect;
int g_network_socket;
static hps_lock_t test_lock;

const hps_lock_t *hal_exchange_lock(void) { return &test_lock; }
bool followup_allowed(void) { return true; }
bool terminal_has_pending_transactions(void) { return has_file || fault==PENDING; }
file_management *file_management_open_file(const char *name) { (void)name; return has_file ? &handle : NULL; }
file_management *file_management_create_file(const char *name) {
    (void)name;
    if(fault==DISK_FULL) return NULL;
    has_file=1;
    return &handle;
}
void file_management_close_file(file_management *f) { assert(f==&handle); }
bool terminal_config_save_stan(void) { return fault!=NO_STAN && (fault!=SAVE_FAILED || stan!=124); }
unsigned char terminal_config_get_ssl_status(void) { return 0; }
unsigned char terminal_config_get_customer_reciept_status(void) { return 1; }
void terminal_get_date_time(hps_datetime_t *d) { *d=sample().date_time.gregorian; }
void timer_start(Timer *t) { assert(t==&g_menu_timer); }
void keyboard_clear_buffer(void) {}
char keyboard_wait_for_key(Timer *t,const char *keys,unsigned short poll) {
    (void)t; (void)keys; (void)poll; return (char)key;
}
void screen_get_size(int *w,int *h) { *w=128;*h=64; }
int display_gif_start(int x,int y,char *s) { (void)x; (void)y; (void)s; return 0; }
int display_gif_stop(int id) { (void)id; return 0; }
const char *text_get(text_id_t id) {
    if(id==TXT_ID_VENON_ALREADY_REGISTERED) ++duplicate_prompt;
    if(id==TXT_ID_VENON_INVALID_ID) return "Invalid national ID";
    if(id==TXT_ID_VENON) return "Venon";
    if(id==TXT_ID_VENON_REGISTER) return "Register";
    if(id==TXT_ID_PURCHASE) return "Purchase";
    return "test";
}
sharing g_terminal_sharings[5];
void font_convert_legacy_text(char *s,int32_t n,bool reverse) { assert(0); }
void timer_set_time_out(Timer *t,unsigned short n) { t->timeout=n; }
unsigned short timer_get_time_out(Timer *t) { return t->timeout; }

extern menu_result test_enter_venon(void);
extern unsigned int test_menu_usage(void);
static int choice;
menu_result_t ui_show_menu(menu_t *menu) {
    assert(g_menu_timer.timeout==5 SECONDS);
    assert(!strcmp(menu->title,"Venon") && menu->submenu.length==2);
    assert(!strcmp(menu->submenu.data[0]->title,"Register"));
    assert(!strcmp(menu->submenu.data[1]->title,"Purchase"));
    if (!choice) return MENU_STAY;
    menu->selected_index=choice;
    return menu_action(menu_get_submenu(menu));
}
bool ui_show_dialog(int type,int count,...) {
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
#endif
    if (registering && type == DIALOG_SHOW_SLEEP) {
        va_list args;
        assert(count == 1);
        va_start(args, count);
        assert(!strcmp(va_arg(args, const char *), "Invalid national ID"));
        va_end(args);
        ++id_errors;
    }
    if (!registering && count == 4 && (type == DIALOG_CANCEL_OK || type == DIALOG_SHOW_NO_SLEEP)) {
        va_list args;
        va_start(args, count);
        (void)va_arg(args, const char *);
        assert(!strcmp(va_arg(args, char *), "30,000"));
        ++balance_shown;
        if (type == DIALOG_CANCEL_OK) {
            (void)va_arg(args, const char *);
            assert(!strcmp(va_arg(args, char *), "100,000"));
            va_end(args);
            return confirm;
        }
        va_end(args);
    }
    if(type==DIALOG_CANCEL_OK) {
        va_list args;
        if(registering) { assert(count==2); ++print_prompt; return confirm; }
        assert(count==2);
        va_start(args,count);
        (void)va_arg(args,const char *);
        assert(!strcmp(va_arg(args,char *),key==KBD_KEY1 ? "70,000" : "100,000"));
        va_end(args);
        return confirm;
    }
    return true;
}
bool ui_show_communication_error(int err,int print) { (void)err;(void)print;return true; }
bool ui_show_transaction_error2(transaction_t *t,int print) { (void)t;(void)print;return true; }
unsigned char screen_is_color(void) { return 1; }
void screen_clear(void) {}
int show_message_box(const char *title,const char *msg,unsigned char t,icon_position_t pos,int dialog) { return 0; }
/* Run the production numeric editor with a deterministic keypad and clock. */
typedef struct { const char *keys; uint32_t now; } registration_keys_t;

static int32_t registration_poll(void *ctx)
{
    registration_keys_t *input = ctx;
    int32_t ch = *input->keys++;
    assert(ch != 0);
    if (ch == '#') return HPS_KEY_ENTER;
    if (ch == '!') return HPS_KEY_CANCEL;
    if (ch == '-') return HPS_KEY_CLEAR;
    if (ch == '.') { input->now += 20001u; return HPS_KEY_NONE; }
    return ch;
}

static uint32_t registration_now(void *ctx)
{
    return ((registration_keys_t *)ctx)->now;
}

bool ui_get_number_range(char *s,size_t min,size_t max,int line,bool dot,bool group,bool reject_zero) {
    hps_ui_ops_t ops = {0};
    hps_input_spec_t spec = {0};
    registration_keys_t input = {0};
    assert(registering && !dot && !group && !reject_zero && !s[0]);
    if (++input_count == 1) {
        assert(min == 11u && max == 11u);
        input.keys = fault == CANCEL_PHONE ? "!" : fault == BAD_PHONE ? "08123456789#" : "09123456789#";
    } else {
        assert(min == 0u && max == 10u && input_count <= 3);
        input.keys = "0012345679#";
        if (input_count == 3) {
            assert(id_errors == 1 && !pin_prompts);
            if (fault == RETRY_SKIP) input.keys = "#";
            else if (fault != FIX_ID) input.keys = "!";
        } else {
            switch (fault) {
            case SKIP_ID: input.keys = "#"; break;
            case CLEAR_ID: input.keys = "01--#"; break;
            case ID_TIMEOUT: input.keys = "."; break;
            case CANCEL_CODE: input.keys = "!"; break;
            case REPEATED_ID: input.keys = "1111111111#"; break;
            case SHORT_ID: input.keys = "123#"; break;
            case BAD_CODE: case FIX_ID: case RETRY_SKIP: input.keys = "0012345678#"; break;
            default: break;
            }
        }
    }
    ops.poll_key = registration_poll;
    ops.now_ms = registration_now;
    spec.mode = HPS_INPUT_DIGITS;
    spec.min_len = min;
    spec.max_len = max;
    spec.line = line;
    spec.allow_leading_zero = true;
    spec.timeout_ms = 20000u;
    return hps_ui_read_input(&ops, &input, &spec, s, max + 1u, NULL) == HPS_OK;
}
bool receipt_print_transaction(transaction_t *t,int copy) {
    assert(registering && t->c_iso_msg_type==isoVenonRegister && transaction_is_successful(t));
    assert(!t->amount[0] && !t->service.venon_registration.mobile[0] &&
           !t->service.venon_registration.national_code[0] && !t->card.encrypted_pin[0]);
    assert(t->reference.stan==123 && !strcmp(t->reference.rrn,"100000000001"));
    ++receipts;
    return true;
}
bool ui_get_amount(char *a,bool market) { if(choice) assert(g_menu_timer.timeout==30 SECONDS); (void)market; strcpy(a,"000000100000");return true; }
bool ui_get_merchant_id_and_terminal_id_from_user(char *tid,char *mid,char pass) {
    (void)pass; strcpy(tid,"12345678");strcpy(mid,"000000000000001");return true;
}
bool cust_check_printer_paper(void) { return true; }
bool cust_check_trans_limit(transaction_t *t) { (void)t; return true; }
void cust_customer_reset(void) {}
bool cust_get_pin(bool second,char *amount) {
    if (registering) {
        assert(second && !amount && input_count == 2 + id_errors);
        ++pin_prompts;
    }
    return fault != CANCEL_PIN;
}
void customer_initialize_transaction(transaction_t *t,char kind) {
    transaction_t card=sample();
    assert(kind==(registering?isoVenonRegister:isoVenonInquiry));
    t->c_iso_msg_type=kind;
    t->card=card.card;
    t->date_time=card.date_time;
    t->result.action_code=-1;
    t->reference.stan=terminal_config_next_stan();
    strcpy(t->card.encrypted_pin,"1234");
}
void common_encrypt_pin(transaction_t *t) {
    assert(t->c_iso_msg_type==(registering?isoVenonRegister:isoVenonInquiry));
    ++encryptions;
    strcpy(t->card.encrypted_pin,"1111111111111111");
}
customer_transaction_result_t customer_execute_transaction(transaction_t *t,int connected,bool retry) {
    assert(!retry && !connected && t->reference.stan==124 && !t->reference.rrn[0]);
    assert(t->c_iso_msg_type==isoVenonPurchase && t->result.action_code==-1);
    transaction_send(t,connected);
    if(fault==TIMEOUT || fault==SHORT_WRITE) assert(transaction_should_it_be_reversed(t));
    return CUSTOMER_TRANSACTION_HANDLED;
}
int net_connect(void) { return 1; }
void net_disconnect(void) {}
bool hal_net_temporary_dial(void) { return false; }
int mdm_send(unsigned char *p,int n) { (void)p;(void)n;assert(0);return 0; }
int mdm_recv(unsigned char *p,unsigned short *n) { (void)p;(void)n;assert(0);return 0; }
int net_send_raw(int sock,net_transport_proto proto,const unsigned char *data,int n) {
    hps_iso8583_dto_t m;
    char mti[5];
    (void)sock;(void)proto;
    assert(n>7);
    read_request(&m,data+7,n-7);
    assert(read_mti(&m,mti));
    if(registering) {
        char field[32];
        assert(!strcmp(mti,"0100") && !has_file && !debits && !inquiries && ++registrations==1);
        assert(!has_field(&m,4) && has_field(&m,52));
        assert(read_text(&m,3,field,sizeof(field))==6 && !strcmp(field,"100110"));
        {
            ecd_tlv_list_t list;
            const bool skipped = fault == SKIP_ID || fault == CLEAR_ID || fault == RETRY_SKIP;
            const char *expected = skipped ? "09123456789|1111111111" : "09123456789|0012345679";
            assert(read_text(&m,48,field,sizeof(field)) == 26u);
            assert(!memcmp(field, "9116", 4u) && !strcmp(field + 4, expected));
            assert(ecd_tlv_parse(field, 26u, &list));
            assert(list.length == 1u && list.data[0].tag == 0x91u && list.data[0].length == 22u);
            assert(!strcmp(list.data[0].value, expected));
        }
        assert(hps_iso8583_dto_release(&m) == HPS_OK);
        return fault==SHORT_WRITE ? n-1 : n;
    }
    if(!strcmp(mti,"0100")) {
        assert(!has_file && !debits && !has_field(&m,48));
        ++inquiries;
    } else {
        assert(!strcmp(mti,"0200") && has_file && inquiries==1);
        assert(read_text(&m,48,selected,sizeof(selected)));
        ++debits;
    }
    assert(hps_iso8583_dto_release(&m) == HPS_OK);
    return debits && fault==SHORT_WRITE ? n-1 : n;
}
int net_recv_framed(int sock,net_transport_proto proto,unsigned char *bytes,int cap) {
    hps_iso8583_dto_t m;
    hps_byte_buffer_t b = test_buffer(bytes+7, (size_t)cap-7);
    (void)sock;(void)proto;
    if((debits || registering) && fault==TIMEOUT) return -13;
    start_dto(&m);
    assert(hps_iso8583_dto_set_mti(&m,(const uint8_t *)(debits?"0210":"0110")) == HPS_OK);
    assert(put_text(&m,3,registering?"100110":debits?"100112":"100111"));
    assert(put_text(&m,11,debits?"000124":"000123"));
    assert(put_text(&m,37,debits?"100000000002":"100000000001"));
    assert(put_text(&m,39,fault==DUPLICATE?"02":fault==DECLINED?"51":"00"));
    assert(put_text(&m,41,"12345678"));
    if(!debits && !registering) assert(put_text(&m,48,fault==BAD_OFFER?"90052|bad":quote));
    write_response(&b, &m);
    bytes[0]=(unsigned char)((b.length+5)>>8);
    bytes[1]=(unsigned char)(b.length+5);
    bytes[2]=0x60;
    return (int)b.length+7;
}

static void checkout(enum fault f,int k,int consent,int expected)
{
    customer_result_t result;
    fault=f; key=k; confirm=consent;
    test_lock=hps_lock_single_owner();
    inquiries=debits=encryptions=has_file=0;
    stan=122;
    result=customer_venon_purchase();
    assert(inquiries==(f==PENDING?0:1) && encryptions==inquiries);
    assert(debits==expected && has_file==expected);
    if (expected) assert(!strcmp(selected,quote[4]=='1'?"1|":k==KBD_KEY1?"2|30000":"2|0"));
    assert((result==CUSTOMER_OK)==(expected && f==NORMAL));
}

static void register_user(enum fault f,int print,int sends)
{
    customer_result_t result;
    const int success = f == NORMAL || f == SKIP_ID || f == CLEAR_ID || f == FIX_ID || f == RETRY_SKIP;
    const int invalid = f == BAD_CODE || f == SHORT_ID || f == REPEATED_ID || f == FIX_ID || f == RETRY_SKIP;
    fault=f; confirm=print; registering=true;
    id_errors=pin_prompts=0;
    test_lock=hps_lock_single_owner();
    registrations=receipts=print_prompt=duplicate_prompt=input_count=0;
    inquiries=debits=encryptions=has_file=0;
    stan=122;
    result=customer_venon_register();
    assert((result==CUSTOMER_OK)==success);
    assert(id_errors == invalid);
    assert(pin_prompts == (sends || f == CANCEL_PIN || f == NO_STAN));
    assert(!inquiries && !debits && !has_file && registrations==sends && encryptions==sends);
    assert(print_prompt==success && receipts==(print && success));
    assert(duplicate_prompt==(f==DUPLICATE));
    registering=false;
}

static void check_menu(void)
{
    unsigned i;
    g_menu_timer.timeout=17 SECONDS;
    choice=0;
    for (i=0;i<140u;++i) {
        assert(test_enter_venon()==MENU_STAY);
        assert(!test_menu_usage() && g_menu_timer.timeout==17 SECONDS);
    }
    fault=NORMAL; confirm=1; test_lock=hps_lock_single_owner();
    registrations=receipts=print_prompt=duplicate_prompt=input_count=0;
    inquiries=debits=encryptions=has_file=0;
    stan=122; registering=true; choice=1;
    assert(test_enter_venon()==MENU_EXIT_ALL);
    assert(!test_menu_usage() && g_menu_timer.timeout==17 SECONDS);
    assert(registrations==1 && receipts==1 && !inquiries && !debits && !has_file);
    stan=122; registering=false; choice=2; key=KBD_KEY1;
    assert(test_enter_venon()==MENU_EXIT_ALL);
    assert(!test_menu_usage() && g_menu_timer.timeout==17 SECONDS);
    assert(registrations==1 && inquiries==1 && debits==1 && has_file);
    choice=0; has_file=0;
    puts("PASS Venon menu: both callbacks, cancel, timeout restoration and pool release");
}

static void registration_protocol(void)
{
    transaction_t r=sample();
    uint8_t bytes[1024];
    hps_byte_buffer_t b = test_buffer(bytes, sizeof(bytes));
    r.c_iso_msg_type=isoVenonRegister;
    r.amount[0]=0;
    assert(!transaction_profile(isoVenonRegister)->confirmation);
    assert(!transaction_profile(isoVenonRegister)->reversal);
    assert(!transaction_is_financial_type(&r));
    assert(!transaction_flow_encode(&exchange,&r,&b));
    strcpy(r.service.venon_registration.mobile,"09123456789");
    strcpy(r.service.venon_registration.national_code,"0012345679");
    r.card.encrypted_pin[0]=0;
    assert(!transaction_flow_encode(&exchange,&r,&b));
    strcpy(r.card.encrypted_pin,"1111111111111111");
    check_request(&r,"0100","100110","108","911609123456789|0012345679");
    strcpy(r.service.venon_registration.national_code,"0012345678");
    assert(!transaction_flow_encode(&exchange,&r,&b));
    strcpy(r.service.venon_registration.national_code,"1111111111");
    assert(!transaction_flow_encode(&exchange,&r,&b));
    r.service.venon_registration.national_code[0]=0;
    check_request(&r,"0100","100110","108","911609123456789|1111111111");
    strcpy(r.service.venon_registration.national_code,"0012345679");
    {
        char field[27];
        ecd_tlv_list_t list;
        ecd_tlv_init(&list);
        assert(ecd_tlv_add_str(&list, 0x91u, "09123456789|0012345679"));
        assert(!ecd_tlv_serialize(&list, field, 26u));
        assert(ecd_tlv_serialize(&list, field, sizeof(field)) == 26u);
        assert(!strcmp(field, "911609123456789|0012345679"));
        ecd_tlv_init(&list);
        assert(ecd_tlv_add_str(&list, 0x01u, "1") && ecd_tlv_add_str(&list, 0x40u, "03"));
        assert(ecd_tlv_serialize(&list, field, sizeof(field)) == 11u);
        assert(!strcmp(field, "01011400203"));
    }
    assert(!reply(&r,"0210","100110","000123","12345678","00",NULL,NULL));
    assert(!reply(&r,"0110","100111","000123","12345678","00",NULL,NULL));
    assert(!reply(&r,"0110","100110","000122","12345678","00",NULL,NULL));
    assert(!reply(&r,"0110","100110","000123","12345679","00",NULL,NULL));
    assert(reply(&r,"0110","100110","000123","12345678","00","ignored",NULL));
    assert(!venon_mobile_valid("09123") && !venon_mobile_valid("0912345678a"));
    assert(!venon_national_code_valid("001234567x") && !venon_national_code_valid("123"));
    register_user(NORMAL,1,1);
    register_user(NORMAL,0,1);
    register_user(DUPLICATE,1,1);
    register_user(DECLINED,1,1);
    register_user(TIMEOUT,1,1);
    register_user(SHORT_WRITE,1,1);
    register_user(BAD_PHONE,1,0);
    assert(!venon_national_code_valid("0000000000") && !venon_national_code_valid("1111111111"));
    register_user(BAD_CODE,1,0);
    register_user(SHORT_ID,1,0);
    register_user(REPEATED_ID,1,0);
    register_user(ID_TIMEOUT,1,0);
    register_user(SKIP_ID,1,1);
    register_user(CLEAR_ID,0,1);
    register_user(FIX_ID,1,1);
    register_user(RETRY_SKIP,0,1);
    puts("PASS Venon DE48: single 91 TLV, optional ID, checksum, retry, clear, timeout and cancel");
    register_user(CANCEL_PHONE,1,0);
    register_user(CANCEL_CODE,1,0);
    register_user(CANCEL_PIN,1,0);
    register_user(NO_STAN,1,0);
    puts("PASS Venon registration: fields, input, 00/02, receipt, cancellation, no financial replay");
}

static void check_management(int number, int keys, int valid)
{
    transaction_t t;
    uint8_t bytes[1024];
    hps_byte_buffer_t b = test_buffer(bytes,sizeof(bytes));
    hps_iso8583_dto_t msg;
    char field[64], expected[16];
    uint8_t expected_key[16], expected_mac[8];
    assert(transaction_init(&t,isoManagement,keys ? payment_switch.keys_code : payment_switch.info_code));
    t.reference.stan = number;
    assert(!!transaction_flow_encode(&exchange,&t,&b) == valid);
    if (!valid) return;
    assert(b.length > 13u);
    if (keys_ready) memset(expected_key,0x11,sizeof(expected_key));
    else assert(hps_hex_decode(payment_switch.initial_mac_hex,32u,expected_key,16u)==HPS_OK);
    assert(des_calculate_legacy_mac(expected_mac,bytes+5,b.length-13u,expected_key));
    assert(!memcmp(expected_mac,bytes+b.length-8u,8u));
    read_request(&msg,bytes+5,b.length-5);
    assert(read_mti(&msg,field) && !strcmp(field,"0800"));
    sprintf(expected,"%06d",number);
    assert(read_text(&msg,11,field,sizeof(field))==6 && !strcmp(field,expected));
    assert(read_text(&msg,62,field,sizeof(field))>=5 && !strncmp(field+2,keys?"996":"995",3));
    if (!stored_tid[0]) assert(!read_text(&msg,41,field,sizeof(field)));
    else assert(read_text(&msg,41,field,sizeof(field))==8 && !strcmp(field,stored_tid));
    assert(hps_iso8583_dto_release(&msg) == HPS_OK);
}

/* Synthetic switch responses. No socket, payment or key installation. */
#include "build/venon_config.h"

static void check_all_routes(FILE *packets)
{
    static const struct { char kind; const char *reply_mti; const char *code; } cases[]={
        {isoManagement,"0810","990000"}, {isoManagement,"0810","990000"},
        {isoBalanceInquiry,"0110","310000"},
        {isoSale,"0210","000000"}, {isoSalewID,"0210","000000"},
        {isoPurchaseConfirm,"0230","000000"}, {isoPurchaseReversal,"0430","000000"},
        {isoDirectCharge,"0210","500000"}, {isoTopupConfirm,"0230","500000"},
        {isoTopupReversal,"0430","500000"}, {isoNormalCharge,"0210","500000"},
        {isoVoucherConfirm,"0230","500000"}, {isoVoucherReversal,"0430","500000"},
        {isoBillPayment,"0210","500000"}, {isoBillConfirm,"0230","500000"},
        {isoBillReversal,"0430","500000"}, {isoVenonRegister,"0110","100110"},
        {isoVenonInquiry,"0110",VENON_INQUIRY_CODE}, {isoVenonPurchase,"0210","100112"},
        {isoVenonConfirm,"0230","100112"}, {isoVenonReversal,"0430","100112"}
    };
    size_t i;
    for (i=0;i<sizeof(cases)/sizeof(cases[0]);++i) {
        transaction_t base=sample();
        uint8_t bytes[1024];
        base.c_iso_msg_type=cases[i].kind;
        if(i<2u) base.process_code=i ? payment_switch.keys_code : payment_switch.info_code;
        strcpy(base.reference.rrn,"123456789012");
        if(base.c_iso_msg_type==isoSalewID) strcpy(base.service.purchase.sale_id,"123456");
        if(i>=7 && i<=9) strcpy(base.service.recharge.mobile_number,"09123456789");
        if(i>=13 && i<=15) {
            strcpy(base.service.bill.bill_id,"12345678901");
            strcpy(base.service.bill.payment_id,"123456789");
        }
        if(i==16) strcpy(base.service.venon_registration.mobile,"09123456789");
        if(i>=18) {
            base.service.venon.market='2';
            strcpy(base.service.venon.credit,"000000030000");
        }
        {
            hps_byte_buffer_t buf=test_buffer(bytes,sizeof(bytes));
            size_t j;
            assert(transaction_flow_encode(&exchange,&base,&buf));
            if (packets) {
                for (j=0; j<buf.length; ++j)
                    fprintf(packets,"%02x",(unsigned)bytes[j]);
                fputc('\n', packets);
            }
            assert(reply(&base,cases[i].reply_mti,cases[i].code,"000123","12345678","05",NULL,NULL));
            assert(base.result.action_code==5);
        }
    }
    puts("PASS 21 routes and matching synthetic declines");
}

int main(int argc, char **argv)
{
    transaction_t t=sample();
    venon_t max={'2',"999999999999"};
    char paid[13];
    unsigned i;
    const char *bad[]={NULL,"1|0","2|30000","90022|","90033|5","90042|1x","90082|100001",
        "900F2|1234567890123","90042|-1","90041|xx","90052|1|0","91031|0",
        "90031|090031|0","90041|0","90031|0F","90GG1|0","90031;0"};
    FILE *packets = argc > 1 ? fopen(argv[1],"wb") : NULL;
    assert(argc == 1 || packets);
    assert(test_pool_init(hps_lock_single_owner()) == HPS_OK);
    keys_ready=false;
    stored_tid="";
    check_management(1,0,1);
    check_management(1,1,0);
    stored_tid="12345678";
    check_management(1,1,1);
    keys_ready=true;
    check_management(2,0,1);
    check_management(3,1,1);
    stored_tid="";
    check_management(4,0,0);
    stored_tid="12345678";
    check_management(125,0,1);
    check_management(126,1,1);
    check_all_routes(packets);
    if (packets) assert(fclose(packets) == 0);
    puts("PASS 0800 bootstrap and configured 995/996 DE11, DE41, DE62, DE64 initial/working");
    assert(venon_paid_amount(&max,"999999999999",paid) && !strcmp(paid,"000000000000"));
    assert(!venon_total_valid("") && !venon_total_valid("0") && !venon_total_valid("1000000000000"));
    {
        transaction_t fresh = sample();
        assert(!transaction_init(NULL, isoVenonInquiry, 100111));
        assert(transaction_init(&fresh, isoVenonInquiry, 100111) == &fresh);
        assert(fresh.c_iso_msg_type == isoVenonInquiry && fresh.process_code == 100111);
        assert(fresh.result.action_code == -1 && fresh.result.communication_error == COMM_ERR_SUCCESSFUL);
        assert(!fresh.amount[0] && !fresh.card.track2[0] && !fresh.reference.stan);
        assert(fresh.date_time.gregorian.year == 2026);
        {
            transaction_t other;
            uint8_t text[100];
            assert(transaction_copy(&other, &fresh) == &other);
            assert(transaction_equals(&fresh, &other));
            other.card.track2[0] = 'X';
            assert(!transaction_equals(&fresh, &other));
            assert(transaction_to_string(&other, text, sizeof(text)) == text);
            assert(strchr((const char *)text, 'X') == NULL);
            transaction_swap(&fresh, &other);
            assert(transaction_move(&other, &fresh) == &other);
            assert(transaction_is_default(&fresh) && !fresh.card.track2[0]);
            assert(other.card.track2[0] == 'X');
            transaction_clear(&other);
            assert(transaction_is_default(&other));
        }
    }
    check_menu();
    registration_protocol();
    check_storage_layout();
    scenario("0101A90071|300004001B",false,"1|","000000100000");
    scenario("90031|0",false,"1|","000000100000");
    scenario("900E2|000000030000",true,"2|000000030000","000000070000");
    scenario("90072|30000",false,"2|0","000000100000");
    scenario("90032|0",false,"2|0","000000100000");
    scenario("90082|100000",true,"2|100000","000000000000");
    check_request(&t,"0100","100111","108",NULL);
    for(i=0;i<sizeof(bad)/sizeof(bad[0]);++i) {
        assert(!reply(&t,"0110","100111","000123","12345678","00",bad[i],NULL));
        assert(!transaction_should_it_be_reversed(&t));
    }
    assert(!reply(&t,"0210","100111","000123","12345678","00","90031|0",NULL));
    assert(!reply(&t,"0110","100112","000123","12345678","00","90031|0",NULL));
    assert(!reply(&t,"0110","100111","000122","12345678","00","90031|0",NULL));
    assert(!reply(&t,"0110","100111","000123","12345679","00","90031|0",NULL));
    assert(reply(&t,"0110","100111","000123","12345678","51",NULL,NULL));
    assert(t.result.action_code==51 && !t.service.venon.market);
    t.c_iso_msg_type=isoVenonPurchase;
    t.service.venon.market='1';
    check_request(&t,"0200","100112","282","1|");
    assert(!reply(&t,"0210","100112","000123","12345678","00",NULL,NULL));
    assert(transaction_should_it_be_reversed(&t));
    assert(reply(&t,"0210","100112","000123","12345678","91",NULL,NULL));
    assert(transaction_should_it_be_reversed(&t));
    assert(reply(&t,"0210","100112","000123","12345678","51",NULL,NULL));
    assert(!transaction_should_it_be_reversed(&t) && !transaction_can_confirm(&t));
    t.c_iso_msg_type=isoSale;
    assert(transaction_followup_kind(&t,true)==isoPurchaseConfirm);
    assert(transaction_followup_kind(&t,false)==isoPurchaseReversal);
    quote = "90031|0";
    balance_shown = 0;
    checkout(NORMAL,KBD_KEY2,1,1);
    assert(!balance_shown);
    quote = "90071|30000";
    checkout(NORMAL,KBD_KEY2,1,1);
    checkout(NORMAL,KBD_KEY2,0,0);
    assert(balance_shown == 2);
    quote = "90072|30000";
    checkout(NORMAL,KBD_KEY1,1,1);
    assert(balance_shown == 3);
    puts("PASS inquiry tag 90: zero, both markets, display, cancel and malformed TLVs");
    checkout(NORMAL,KBD_KEY2,1,1);
    checkout(NORMAL,KBD_CANCEL,1,0);
    checkout(NORMAL,0,1,0);
    checkout(NORMAL,KBD_KEY1,0,0);
    checkout(DECLINED,KBD_KEY1,1,0);
    checkout(BAD_OFFER,KBD_KEY1,1,0);
    checkout(PENDING,KBD_KEY1,1,0);
    checkout(DISK_FULL,KBD_KEY1,1,0);
    checkout(SAVE_FAILED,KBD_KEY1,1,0);
    checkout(TIMEOUT,KBD_KEY1,1,1);
    checkout(SHORT_WRITE,KBD_KEY2,1,1);
    puts("PASS Venon: checkout, cancellation, storage failures, no debit replay");
    puts("PASS Venon: ISO8583, split, matching, declines, storage, confirmation and reversal");
    return 0;
}
