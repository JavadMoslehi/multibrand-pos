#include "hps/iso8583_engine/hps_iso8583_engine.h"
#include "hps/iso8583_engine/hps_iso8583_profiles.h"
#include "hps/memory/hps_memory_bytes.h"
#include <assert.h>
#include <pthread.h>

#define BYTES(s) ((const uint8_t *)(s))
#define OK(expr) assert((expr) == HPS_OK)
#define COUNT(x) (sizeof(x) / sizeof((x)[0]))
#define SET(d,k,s) OK(hps_iso8583_dto_set(d,k,BYTES(s),sizeof(s)-1u))

HPS_BUFFER_POOL_DEFINE(messages, 2048u, 5u)
static pthread_mutex_t pool_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t dto_mutex = PTHREAD_MUTEX_INITIALIZER;
static hps_status_t take_lock(void *p)
{
    return pthread_mutex_lock((pthread_mutex_t *)p) ? HPS_ERR_BUSY : HPS_OK;
}
static hps_status_t drop_lock(void *p)
{
    return pthread_mutex_unlock((pthread_mutex_t *)p) ? HPS_ERR_FAULTED : HPS_OK;
}
static const hps_lock_ops_t ops = { take_lock, NULL, drop_lock };
static hps_lock_t mutex_lock(pthread_mutex_t *mutex)
{
    hps_lock_t lock;
    OK(hps_lock_init(&lock, &ops, mutex));
    return lock;
}

static void expect(const hps_iso8583_dto_t *d, uint16_t k, const uint8_t *v, size_t n)
{
    uint8_t b[128];
    size_t len;
    OK(hps_iso8583_dto_get(d, k, b, sizeof(b), &len));
    assert(n == len && !hps_memcmp(b, v, n));
}

static void test_storage(void)
{
    hps_mempool_t pool;
    uint8_t data[8], used[1], out[8];
    unsigned short stack[1];
    size_t n;
    hps_iso8583_dto_t d, other;
    hps_mempool_init(&pool, data, stack, used, sizeof(data), 1u);
    OK(hps_iso8583_dto_init(&d, &pool, hps_lock_single_owner()));
    assert(hps_iso8583_dto_init(&other, &pool, hps_lock_single_owner()) == HPS_ERR_BUSY);
    SET(&d, 3, "122");
    SET(&d, 52, "B\0C");
    SET(&d, 48, "");
    SET(&d, 3, "12345");
    assert(hps_iso8583_dto_set(&d, 3u, out, 6u) == HPS_ERR_OVERFLOW);
    assert(hps_iso8583_dto_get(&d, 3u, out, 4u, &n) == HPS_ERR_OVERFLOW && n == 5u);
    expect(&d, 3, BYTES("12345"), 5u);
    expect(&d, 52, BYTES("B\0C"), 3u);
    expect(&d, 48, BYTES(""), 0u);
    OK(hps_iso8583_dto_remove(&d, 52));
    expect(&d, 3, BYTES("12345"), 5u);
    assert(hps_iso8583_dto_get(&d, 52u, out, 8u, &n) == HPS_ERR_OUT_OF_RANGE);
    assert(hps_iso8583_dto_remove(&d, 193) == HPS_ERR_OUT_OF_RANGE);
    assert(hps_iso8583_dto_set(&d, 0, NULL, 0) == HPS_ERR_OUT_OF_RANGE);
    OK(hps_iso8583_dto_release(&d));
    for (n = 0u; n < sizeof(data); ++n) assert(data[n] == 0u);
    assert(hps_iso8583_dto_release(&d) == HPS_ERR_INVALID_STATE);
}

static const uint8_t ecd_body[] = {
    0x02,0x00,0x30,0,0,0,0,0x80,0,0,
    0,0,0x12, 0,0,0,0,0,0x45, 'T','1',' ',' ',' ',' ',' ',' '
};
static const uint8_t ascii_body[] = "0200300000000040000000001200000000004502T1";
static void fill(hps_iso8583_dto_t *d)
{
    OK(hps_iso8583_dto_set_mti(d, BYTES("0200")));
    SET(d, 41, "T1");
    SET(d, 4, "45");
    SET(d, 3, "12");
}

static void test_switches(hps_iso8583_dto_t *d)
{
    hps_iso8583_ctx_t c;
    hps_iso8583_msg_t m;
    uint8_t out[100];
    size_t i;
    c.dto = d;
    c.prf = &hps_iso8583_ecd_request;
    fill(d);
    OK(hps_iso8583_msg_pack_ex(out, sizeof(out), &c, &m));
    assert(m.length == sizeof(ecd_body) && !hps_memcmp(out, ecd_body, m.length));
    for (i = 0u; i < m.length; ++i) {
        out[i] = 0xa5;
        assert(!hps_iso8583_msg_pack(out, i, &c) && out[i] == 0xa5);
    }
    c.prf = &hps_iso8583_example_ascii;
    OK(hps_iso8583_msg_pack_ex(out, sizeof(out), &c, &m));
    assert(m.length == sizeof(ascii_body)-1u && !hps_memcmp(out, ascii_body, m.length));
    expect(d, 3, BYTES("12"), 2);
    expect(d, 41, BYTES("T1"), 2);
    assert(hps_iso8583_msg_unpack(&c, out, m.length) == m.length);
    expect(d, 41, BYTES("T1"), 2);
    OK(hps_iso8583_dto_remove(d, 3));
    assert(hps_iso8583_msg_pack_ex(out, sizeof(out), &c, &m) == HPS_ERR_POLICY_VIOLATION);
    assert(m.failed_field == 3 && !m.length);
    SET(d, 3, "3");
    SET(d, 60, "bad");
    assert(hps_iso8583_msg_pack_ex(out, sizeof(out), &c, &m) == HPS_ERR_UNSUPPORTED);
    assert(m.failed_field == 60u);
    for (i = 0u; i < sizeof(ascii_body)-1u; ++i)
        assert(!hps_iso8583_msg_unpack(&c, ascii_body, i));
    assert(!hps_iso8583_msg_unpack(&c, ascii_body, sizeof(ascii_body)));
    assert(d->storage.length == 0u);
}

static void test_binary(hps_iso8583_dto_t *d)
{
    uint8_t frame[1100], data[1000], copy[1000];
    hps_iso8583_ctx_t c;
    hps_iso8583_msg_t m;
    size_t i, n;
    c.dto = d;
    c.prf = &hps_iso8583_ecd_request;
    OK(hps_iso8583_dto_clear(d));
    OK(hps_iso8583_dto_set_mti(d, BYTES("0210")));
    for (i = 0u; i < sizeof(data); ++i) data[i] = (uint8_t)(i & 255u);
    SET(d, 35, "12D34");
    OK(hps_iso8583_dto_set(d, 52u, data, 8u));
    OK(hps_iso8583_dto_set(d, 55u, data, 999u));
    OK(hps_iso8583_dto_set(d, 128u, data, 8u));
    OK(hps_iso8583_msg_pack_ex(frame, sizeof(frame), &c, &m));
    assert(m.bitmap_len == 16u && frame[30] == 9u && frame[31] == 0x99u);
    assert(m.length == 1039u);
    assert(hps_iso8583_msg_unpack(&c, frame, m.length) == m.length);
    expect(d, 35, BYTES("12=34"), 5u);
    expect(d, 52, data, 8u);
    expect(d, 128, data, 8u);
    OK(hps_iso8583_dto_get(d, 55, copy, sizeof(copy), &n));
    assert(n == 999u && !hps_memcmp(copy, data, n));
    OK(hps_iso8583_dto_set(d, 55u, data, 1000u));
    assert(hps_iso8583_msg_pack_ex(frame, sizeof(frame), &c, &m) == HPS_ERR_OUT_OF_RANGE);
    assert(m.failed_field == 55u);
    for (i = 0; i < sizeof(frame); ++i) assert(!frame[i]);
}

static bool need_private(const hps_iso8583_field_t *fields, const uint8_t *mti)
{
    return mti[1] == '2' && fields[191].value != NULL;
}

static hps_status_t tag(hps_byte_buffer_t *b, const uint8_t *v, size_t n)
{
    hps_status_t st = hps_byte_buffer_append_fill(b, 0x91u, 1u);
    return st == HPS_OK ? hps_byte_buffer_append(b, v, n) : st;
}
static hps_status_t untag(hps_byte_buffer_t *b, const uint8_t *v, size_t n)
{
    if (!n || v[0] != 0x91u) return HPS_ERR_INVALID_ARG;
    return hps_byte_buffer_append(b, v+1, n-1u);
}

static void test_extended(hps_iso8583_dto_t *d)
{
    static const hps_iso8583_transform_t pair = { tag, untag };
    static const uint8_t header[] = {0x60, 0, 0x10};
    static const hps_iso8583_rule_t rules[] = {
        { 2,0,1,19,HPS_ISO_LL,HPS_ISO_BCD,HPS_ISO_BCD,HPS_ISO_SYMBOLS,
          HPS_ISO_RIGHT_F,HPS_ISO_REQUIRED,NULL,NULL, HPS_ISO_C_ANY },
        { 48,0,1,999,HPS_ISO_LLL,HPS_ISO_BINARY,HPS_ISO_CUSTOM,HPS_ISO_OCTETS,
          HPS_ISO_EXACT,HPS_ISO_CONDITIONAL,need_private,&pair, HPS_ISO_C_ANY },
        { 70,0,0,99,HPS_ISO_LL,HPS_ISO_BINARY,HPS_ISO_BCD,HPS_ISO_OCTETS,
          HPS_ISO_EXACT,HPS_ISO_OPTIONAL,NULL,NULL, HPS_ISO_C_ANY },
        { 128,0,0,99,HPS_ISO_LL,HPS_ISO_BCD,HPS_ISO_BINARY,HPS_ISO_OCTETS,
          HPS_ISO_EXACT,HPS_ISO_OPTIONAL,NULL,NULL, HPS_ISO_C_ANY },
        { 129,0,1,9,HPS_ISO_FIXED,HPS_ISO_BINARY,HPS_ISO_BCD,HPS_ISO_SYMBOLS,
          HPS_ISO_LEFT_ZERO,HPS_ISO_OPTIONAL,NULL,NULL, HPS_ISO_C_ANY },
        { 192,0,1,99,HPS_ISO_LL,HPS_ISO_ASCII,HPS_ISO_BINARY,HPS_ISO_OCTETS,
          HPS_ISO_EXACT,HPS_ISO_OPTIONAL,NULL,NULL, HPS_ISO_C_ANY }
    };
    static const hps_iso8583_profile_t p = {
        rules,COUNT(rules),HPS_ISO_BCD,HPS_ISO_BINARY,3u,BYTES("0200"),header,3u,true
    };
    hps_iso8583_profile_t bad = p;
    hps_iso8583_ctx_t c;
    hps_iso8583_msg_t m;
    uint8_t frame[256], again[256];
    size_t n, i;
    c.dto = d;
    c.prf = &p;
    OK(hps_iso8583_dto_clear(d));
    OK(hps_iso8583_dto_set_mti(d, BYTES("0200")));
    SET(d, 2, "123");
    SET(d, 192, "A\0Z");
    assert(!hps_iso8583_msg_pack(frame, sizeof(frame), &c));
    SET(d, 48, "raw");
    SET(d, 70, "123");
    assert(!hps_iso8583_msg_pack(frame, sizeof(frame), &c));
    SET(d, 70, "1234");
    SET(d, 128, "");
    SET(d, 129, "987");
    OK(hps_iso8583_msg_pack_ex(frame, sizeof(frame), &c, &m));
    n = m.length;
    assert(m.bitmap_len == 24u && frame[1] == n-2u);
    assert(frame[7] == 0xc0 && frame[15] == 0x84 && frame[23] == 0x80 && frame[30] == 1);
    assert(frame[31] == 3 && frame[32] == 0x12 && frame[33] == 0x3f);
    assert(frame[34] == 0 && frame[35] == 4 && frame[36] == 0x91 && frame[40] == 2);
    OK(hps_iso8583_msg_unpack_ex(&c, frame, n, &m));
    expect(d, 48, BYTES("raw"), 3);
    expect(d, 70, BYTES("1234"), 4);
    expect(d, 128, BYTES(""), 0);
    expect(d, 129, BYTES("000000987"), 9);
    expect(d, 192, BYTES("A\0Z"), 3);
    assert(hps_iso8583_msg_pack(again, n, &c) == n && !hps_memcmp(frame, again, n));
    for (i = 0u; i < n; ++i) {
        if (i >= 2u) frame[1] = (uint8_t)(i-2u);
        assert(!hps_iso8583_msg_unpack(&c, frame, i));
    }
    frame[1] = (uint8_t)(n-2u);
    frame[33] = 0x30;
    assert(!hps_iso8583_msg_unpack(&c, frame, n));
    frame[33] = 0x3f;
    frame[36] = 0x90;
    assert(!hps_iso8583_msg_unpack(&c, frame, n));
    frame[36] = 0x91;
    frame[31] = 0xfa;
    assert(!hps_iso8583_msg_unpack(&c, frame, n));
    frame[31] = 3;
    frame[7] |= 0x10u;
    assert(!hps_iso8583_msg_unpack(&c, frame, n));
    assert(!d->storage.length);
    bad.maps = 2u;
    assert(hps_iso8583_profile_validate(&bad) == HPS_ERR_INVALID_ARG);
    bad = p;
    bad.expected_mti = BYTES("02x1");
    assert(hps_iso8583_profile_validate(&bad) == HPS_ERR_INVALID_ARG);
}

/* Reuse the repository's synthetic ECD purchase reply at build time. */
static const uint8_t reply[] = {
#include "purchase_frame.h"
};

static void test_ecd(hps_iso8583_dto_t *d)
{
    hps_iso8583_profile_t p = hps_iso8583_ecd_response_zero;
    hps_iso8583_ctx_t c;
    uint8_t out[sizeof(reply)];
    size_t i;
    c.dto = d;
    c.prf = &p;
    p.frame_be16 = true;
    p.header = reply + 2;
    p.header_len = 5u;
    assert(sizeof(reply) == 264u);
    assert(hps_iso8583_msg_unpack(&c, reply, sizeof(reply)) == sizeof(reply));
    assert(hps_iso8583_msg_pack(out, sizeof(out), &c) == sizeof(reply));
    assert(!hps_memcmp(out, reply, sizeof(reply)));
    p = hps_iso8583_ecd_response;
    assert(!hps_iso8583_msg_unpack(&c, out+7, sizeof(out)-7u));
    out[92] |= 15u;
    assert(hps_iso8583_msg_unpack(&c, out+7, sizeof(out)-7u) == sizeof(out)-7u);
    for (i = 0u; i < sizeof(out)-7u; ++i)
        assert(!hps_iso8583_msg_unpack(&c, out+7, i));
}

typedef struct {
    hps_iso8583_ctx_t source;
    const uint8_t *wire;
    size_t n;
} worker_t;

static void *worker(void *arg)
{
    worker_t *w = (worker_t *)arg;
    hps_iso8583_ctx_t rx;
    hps_iso8583_dto_t own;
    uint8_t packet[64];
    size_t i;
    rx.dto = &own;
    rx.prf = w->source.prf;
    for (i = 0u; i < 2000u; ++i) {
        OK(hps_iso8583_dto_init(&own, messages_raw(), hps_lock_single_owner()));
        assert(hps_iso8583_msg_pack(packet, sizeof(packet), &w->source) == w->n);
        assert(!hps_memcmp(w->wire, packet, w->n));
        assert(hps_iso8583_msg_unpack(&rx, packet, w->n) == w->n);
        assert(hps_iso8583_msg_pack(packet, sizeof(packet), &rx) == w->n);
        assert(!hps_memcmp(w->wire, packet, w->n));
        OK(hps_iso8583_dto_release(&own));
    }
    return NULL;
}

static void test_parallel(hps_iso8583_dto_t *d)
{
    worker_t w[4];
    pthread_t threads[4];
    size_t i;
    OK(hps_iso8583_dto_clear(d));
    fill(d);
    for (i = 0u; i < 4u; ++i) {
        w[i].source.dto = d;
        w[i].source.prf = i%2u ? &hps_iso8583_example_ascii : &hps_iso8583_ecd_request;
        w[i].wire = i%2u ? ascii_body : ecd_body;
        w[i].n = i%2u ? sizeof(ascii_body)-1u : sizeof(ecd_body);
        assert(!pthread_create(&threads[i], NULL, worker, &w[i]));
    }
    for (i = 0u; i < 4u; ++i) {
        SET(d, 4, "45");
        assert(!pthread_join(threads[i], NULL));
    }
}

/* No cryptography here. A fake device checks exact bounds and invocation. */
static bool sign_stub(const uint8_t *body, size_t n, uint8_t tag[8], void *user)
{
    size_t i;
    if (!user || n != 13u || body[0] != 2u || body[1] != 0u) return false;
    for (i=0u;i<8u;++i) tag[i]=(uint8_t)(i+1u);
    return true;
}

static bool verify_stub(const uint8_t *body, size_t n, const uint8_t tag[8], void *user)
{
    uint8_t expected[8];
    return sign_stub(body,n,expected,user) && !hps_memcmp(expected,tag,8u);
}

static void test_mac(hps_iso8583_dto_t *d)
{
    static const uint8_t header[5]={0x60,1,0x29,1,0x29};
    static const uint8_t zeros[8]={0};
    uint8_t wire[64];
    bool has;
    hps_iso8583_ctx_t c;
    hps_iso8583_profile_t p=hps_iso8583_ecd_request;
    hps_iso8583_msg_t m;
    hps_iso8583_mac_t mac={64u,sign_stub,verify_stub,NULL};
    hps_byte_buffer_t buf;
    size_t n;
    p.frame_be16=true;
    p.header=header;
    p.header_len=5u;
    c.prf=&p;
    c.dto=d;
    OK(hps_iso8583_dto_clear(d));
    OK(hps_iso8583_dto_set_mti(d,BYTES("0200")));
    SET(d,3,"000000");
    OK(hps_iso8583_dto_has(d,64,&has));
    assert(!has);
    assert(hps_iso8583_msg_pack_mac(wire,sizeof(wire),&c,&m,&mac)!=HPS_OK);
    OK(hps_iso8583_dto_set(d,64,zeros,8));
    assert(hps_iso8583_msg_pack_mac(wire,sizeof(wire),&c,&m,&mac)!=HPS_OK);
    assert(!m.length && m.failed_field==64u);
    mac.user=&has;
    OK(hps_iso8583_msg_pack_mac(wire,sizeof(wire),&c,&m,&mac));
    n=m.length;
    assert(n==28u && wire[1]==26u && wire[n-1u]==8u);
    expect(d,64,zeros,8);
    OK(hps_iso8583_msg_unpack_mac(&c,wire,n,&m,&mac));
    wire[n-1u]^=1u;
    assert(hps_iso8583_msg_unpack_mac(&c,wire,n,&m,&mac)==HPS_ERR_POLICY_VIOLATION);
    OK(hps_iso8583_dto_has(d,64,&has));
    assert(!has && !m.length);
    fill(d);
    OK(hps_byte_buffer_init(&buf,wire,sizeof(wire)));
    OK(hps_byte_buffer_append_fill(&buf,0xa5u,3u));
    OK(hps_iso8583_msg_append(&buf,&c,&m));
    n=buf.length;
    assert(n==3u+m.length && wire[2]==0xa5u);
    buf.capacity=n+1u;
    assert(hps_iso8583_msg_append(&buf,&c,&m)==HPS_ERR_OVERFLOW);
    assert(buf.length==n && wire[2]==0xa5u);
}

static void test_formats(hps_iso8583_dto_t *d)
{
    static const hps_iso8583_rule_t definitions[]={
        {2,0,1,9,HPS_ISO_L,HPS_ISO_BCD,HPS_ISO_ASCII,HPS_ISO_SYMBOLS,
         HPS_ISO_EXACT,HPS_ISO_REQUIRED,NULL,NULL,HPS_ISO_C_AN},
        {3,0,1,255,HPS_ISO_LL,HPS_ISO_U8,HPS_ISO_BCD,HPS_ISO_SYMBOLS,
         HPS_ISO_EXACT,HPS_ISO_REQUIRED,NULL,NULL,HPS_ISO_C_XN},
        {4,0,1,1500,HPS_ISO_LLL,HPS_ISO_U16_BE,HPS_ISO_BINARY,HPS_ISO_OCTETS,
         HPS_ISO_EXACT,HPS_ISO_REQUIRED,NULL,NULL,HPS_ISO_C_B},
        {5,0,1,9,HPS_ISO_L,HPS_ISO_ASCII,HPS_ISO_BCD_HEX,HPS_ISO_SYMBOLS,
         HPS_ISO_RIGHT_F,HPS_ISO_REQUIRED,NULL,NULL,HPS_ISO_C_ANY}
    };
    static const hps_iso8583_profile_t p={
        definitions,COUNT(definitions),HPS_ISO_U16_BE,HPS_ISO_BINARY,1,NULL,NULL,0,false
    };
    uint8_t frame[1400],data[1100];
    hps_iso8583_ctx_t c;
    hps_iso8583_msg_t m;
    size_t n;
    hps_memset(data,0x7e,sizeof(data));
    c.dto=d;
    c.prf=&p;
    OK(hps_iso8583_dto_clear(d));
    OK(hps_iso8583_dto_set_mti(d,BYTES("0200")));
    SET(d,2,"A1");
    SET(d,3,"C12345");
    OK(hps_iso8583_dto_set(d,4,data,sizeof(data)));
    SET(d,5,"A9F");
    OK(hps_iso8583_msg_pack_ex(frame,sizeof(frame),&c,&m));
    n=m.length;
    assert(frame[0]==0u && frame[1]==200u && frame[10]==2 && frame[13]==6);
    assert(frame[14]==0xc1u && frame[17]==4u && frame[18]==0x4cu);
    assert(frame[n-3u]=='3' && frame[n-2u]==0xa9 && frame[n-1u]==0xff);
    OK(hps_iso8583_msg_unpack_ex(&c,frame,n,&m));
    expect(d,3,BYTES("C12345"),6);
    expect(d,5,BYTES("A9F"),3);
    frame[11]='!';
    assert(hps_iso8583_msg_unpack_ex(&c,frame,n,&m)==HPS_ERR_POLICY_VIOLATION);
    assert(!m.length && m.failed_field==2u);
    frame[11]='A';
    frame[0]=0xff;
    assert(!hps_iso8583_msg_unpack(&c,frame,n));
    frame[0]=0;
    OK(hps_iso8583_msg_unpack_ex(&c,frame,n,&m));
    SET(d,3,"A12345");
    assert(hps_iso8583_msg_pack_ex(frame,sizeof(frame),&c,&m)==HPS_ERR_POLICY_VIOLATION);
    assert(m.failed_field==3u);
}

int main(void)
{
    hps_iso8583_dto_t d;
    OK(messages_init(mutex_lock(&pool_mutex)));
    OK(hps_iso8583_dto_init(&d, messages_raw(), mutex_lock(&dto_mutex)));
    test_storage();
    test_switches(&d);
    test_binary(&d);
    test_extended(&d);
    test_ecd(&d);
    test_mac(&d);
    test_formats(&d);
    test_parallel(&d);
    OK(hps_iso8583_dto_release(&d));
    assert(!messages_stats().used);
    return 0;
}
