#include "hps_iso_internal.h"
#include "hps/encoding/hps_hex.h"
#include "hps/encoding/hps_bcd.h"

static void mark(uint8_t *map, size_t de)
{
    size_t i = de - 1u;
    map[i / 8u] |= (uint8_t)(128u >> (i % 8u));
}

static bool marked(const uint8_t *map, size_t de)
{
    size_t i = de - 1u;
    return (map[i / 8u] & (128u >> (i % 8u))) != 0u;
}

static hps_status_t check_message(const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg,
                                    bool packing)
{
    size_t i;
    const hps_iso8583_profile_t *p = ctx->prf;
    const hps_iso8583_dto_t *d = ctx->dto;
    uint8_t mapped[HPS_ISO8583_MAP_BYTES];
    if (!iso_digits(d->mti, 4u) ||
        (p->expected_mti && hps_memcmp(p->expected_mti, d->mti, 4u)))
        return HPS_ERR_POLICY_VIOLATION;
    hps_memcpy(msg->mti, d->mti, 4u);
    hps_memset(mapped, 0, sizeof(mapped));
    if (packing) msg->bitmap_len = 8u;
    for (i = 0u; i < p->count; ++i) {
        const hps_iso8583_rule_t *r = &p->rules[i];
        uint16_t slot = iso_slot(r);
        bool has = d->field[slot - 1u].value != NULL;
        msg->failed_field = r->de;
        if (r->presence == HPS_ISO_REQUIRED && !has) return HPS_ERR_POLICY_VIOLATION;
        if (r->condition && has != r->condition(d->field, d->mti))
            return HPS_ERR_POLICY_VIOLATION;
        if (packing && has) {
            mark(mapped, slot);
            mark(msg->bitmap, r->de);
            if (r->de > 128u) msg->bitmap_len = 24u;
            else if (r->de > 64u && msg->bitmap_len < 16u) msg->bitmap_len = 16u;
        }
    }
    if (packing) {
        for (i = 0u; i < HPS_ISO8583_FIELDS; ++i) {
            if (d->field[i].value && !marked(mapped, i + 1u)) {
                msg->failed_field = (uint16_t)(i + 1u);
                return HPS_ERR_UNSUPPORTED;
            }
        }
        if (msg->bitmap_len >= 16u) mark(msg->bitmap, 1u);
        if (msg->bitmap_len == 24u) mark(msg->bitmap, 65u);
    }
    msg->failed_field = 0u;
    return HPS_OK;
}

static hps_status_t write_header(hps_byte_buffer_t *b, const hps_iso8583_profile_t *p,
                                  const hps_iso8583_msg_t *msg)
{
    uint8_t mti[2];
    char hex[2u * HPS_ISO8583_MAP_BYTES + 1u];
    hps_status_t st;
    if (p->frame_be16) {
        st = hps_byte_buffer_append_fill(b, 0u, 2u);
        if (st != HPS_OK) return st;
    }
    st = hps_byte_buffer_append(b, p->header, p->header_len);
    if (st != HPS_OK) return st;
    if (p->mti_format == HPS_ISO_ASCII) st = hps_byte_buffer_append(b, msg->mti, 4u);
    else if (p->mti_format == HPS_ISO_U16_BE) {
        size_t i;
        unsigned int value = 0u;
        for (i = 0u; i < 4u; ++i) value = value * 10u + (unsigned int)(msg->mti[i] - '0');
        mti[0] = (uint8_t)(value >> 8);
        mti[1] = (uint8_t)(value & 255u);
        st = hps_byte_buffer_append(b, mti, 2u);
    } else {
        size_t i;
        for (i = 0u; i < 2u; ++i)
            mti[i] = (uint8_t)((msg->mti[2u*i] - '0') * 16 + (msg->mti[2u*i+1u] - '0'));
        st = hps_byte_buffer_append(b, mti, 2u);
    }
    if (st != HPS_OK) return st;
    if (p->bitmap_format == HPS_ISO_BINARY)
        return hps_byte_buffer_append(b, msg->bitmap, msg->bitmap_len);
    st = hps_hex_encode(msg->bitmap, msg->bitmap_len, hex, sizeof(hex));
    if (st != HPS_OK) return st;
    return hps_byte_buffer_append(b, (const uint8_t *)hex, 2u * msg->bitmap_len);
}

static hps_status_t read_header(hps_iso_reader_t *in, const hps_iso8583_profile_t *p,
                                 hps_iso8583_msg_t *msg)
{
    const uint8_t *v;
    size_t i;
    if (p->frame_be16) {
        v = iso_take(in, 2u);
        if (!v) return HPS_ERR_UNDERFLOW;
        if ((((size_t)v[0] << 8) | v[1]) != in->left) return HPS_ERR_EXACT_LEN;
    }
    v = iso_take(in, p->header_len);
    if (!v) return HPS_ERR_UNDERFLOW;
    if (p->header_len && hps_memcmp(p->header, v, p->header_len))
        return HPS_ERR_POLICY_VIOLATION;
    v = iso_take(in, p->mti_format == HPS_ISO_ASCII ? 4u : 2u);
    if (!v) return HPS_ERR_UNDERFLOW;
    if (p->mti_format == HPS_ISO_ASCII) hps_memcpy(msg->mti, v, 4u);
    else if (p->mti_format == HPS_ISO_U16_BE) {
        unsigned int value = ((unsigned int)v[0] << 8) | v[1];
        if (value > 9999u) return HPS_ERR_INVALID_ARG;
        for (i = 4u; i > 0u; --i) {
            msg->mti[i - 1u] = (uint8_t)('0' + value % 10u);
            value /= 10u;
        }
    } else {
        for (i = 0u; i < 2u; ++i) {
            if (!hps_bcd_byte_is_valid(v[i])) return HPS_ERR_INVALID_ARG;
            msg->mti[2u*i] = (uint8_t)('0' + (v[i] >> 4));
            msg->mti[2u*i+1u] = (uint8_t)('0' + (v[i] & 15u));
        }
    }
    if (!iso_digits(msg->mti, 4u) ||
        (p->expected_mti && hps_memcmp(p->expected_mti, msg->mti, 4u)))
        return HPS_ERR_POLICY_VIOLATION;
    for (i = 0u; i < p->maps; ++i) {
        uint8_t *map = msg->bitmap + i * 8u;
        v = iso_take(in, p->bitmap_format == HPS_ISO_BINARY ? 8u : 16u);
        if (!v) return HPS_ERR_UNDERFLOW;
        if (p->bitmap_format == HPS_ISO_BINARY) hps_memcpy(map, v, 8u);
        else if (hps_hex_decode((const char *)v, 16u, map, 8u) != HPS_OK)
            return HPS_ERR_INVALID_ARG;
        msg->bitmap_len += 8u;
        if (i == 2u || (map[0] & 128u) == 0u) return HPS_OK;
    }
    return HPS_ERR_UNSUPPORTED;
}

static hps_status_t encode(hps_byte_buffer_t *b, const hps_iso8583_ctx_t *ctx,
                            hps_iso8583_msg_t *msg)
{
    size_t i;
    const hps_iso8583_profile_t *p = ctx->prf;
    hps_status_t st = check_message(ctx, msg, true);
    if (st != HPS_OK) return st;
    st = write_header(b, p, msg);
    if (st != HPS_OK) return st;
    for (i = 0u; i < p->count; ++i) {
        const hps_iso8583_rule_t *r = &p->rules[i];
        if (marked(msg->bitmap, r->de)) {
            msg->failed_field = r->de;
            st = hps_iso_write_field(b, r, &ctx->dto->field[iso_slot(r) - 1u]);
            if (st != HPS_OK) return st;
        }
    }
    msg->failed_field = 0u;
    if (p->frame_be16) {
        size_t payload = b->length - 2u;
        if (payload > UINT16_MAX) return HPS_ERR_OVERFLOW;
        b->data[0] = (uint8_t)(payload >> 8);
        b->data[1] = (uint8_t)(payload & 255u);
    }
    return HPS_OK;
}

static hps_status_t decode(hps_iso_reader_t *in, const hps_iso8583_ctx_t *ctx,
                            hps_iso8583_msg_t *msg)
{
    size_t i = 0u;
    uint16_t de;
    const hps_iso8583_profile_t *p = ctx->prf;
    hps_status_t st = read_header(in, p, msg);
    if (st != HPS_OK) return st;
    hps_memcpy(ctx->dto->mti, msg->mti, 4u);
    for (de = 2u; de <= msg->bitmap_len * 8u; ++de) {
        if (de == 65u || !marked(msg->bitmap, de)) continue;
        msg->failed_field = de;
        while (i < p->count && p->rules[i].de < de) ++i;
        if (i == p->count || p->rules[i].de != de) return HPS_ERR_UNSUPPORTED;
        st = hps_iso_read_field(in, &p->rules[i], ctx->dto);
        if (st != HPS_OK) return st;
    }
    msg->failed_field = 0u;
    if (in->left) return HPS_ERR_EXACT_LEN;
    return check_message(ctx, msg, false);
}

static bool valid_mac(const hps_iso8583_profile_t *p, const hps_iso8583_msg_t *m,
                       const hps_iso8583_mac_t *mac)
{
    size_t i;
    if (mac->de != 64u && mac->de != 128u && mac->de != 192u) return false;
    if (m->bitmap_len * 8u != mac->de || !marked(m->bitmap, mac->de)) return false;
    for (i = 0u; i < p->count; ++i) {
        const hps_iso8583_rule_t *r = &p->rules[i];
        if (r->de == mac->de)
            return r->format == HPS_ISO_BINARY && r->length == HPS_ISO_FIXED &&
                   r->max_len == 8u && r->pad == HPS_ISO_EXACT;
    }
    return false;
}

/* Providers implement the key policy. They receive only the ISO body prefix.
 * Both callers have already consumed the complete, validated header. */
static hps_status_t authenticate(const hps_iso8583_profile_t *p,
    hps_iso8583_msg_t *m, const hps_iso8583_mac_t *mac,
    const uint8_t *wire, size_t length, uint8_t *signature)
{
    size_t start = p->header_len + (p->frame_be16 ? 2u : 0u);
    size_t n;
    bool ok;
    m->failed_field = mac->de;
    if (length < start || length - start < 8u || !valid_mac(p, m, mac))
        return HPS_ERR_POLICY_VIOLATION;
    n = length - start - 8u;
    if (signature)
        ok = mac->sign && mac->sign(wire + start, n, signature, mac->user);
    else
        ok = mac->verify && mac->verify(wire + start, n, wire + length - 8u, mac->user);
    if (!ok) return HPS_ERR_POLICY_VIOLATION;
    m->failed_field = 0u;
    return HPS_OK;
}

static hps_status_t pack_impl(uint8_t *out, size_t capacity,
    const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg, const hps_iso8583_mac_t *mac)
{
    hps_byte_buffer_t b;
    hps_status_t st;
    if (!msg) return HPS_ERR_NULL_ARG;
    hps_memset(msg, 0, sizeof(*msg));
    if (!out || !ctx) return HPS_ERR_NULL_ARG;
    st = hps_iso8583_profile_validate(ctx->prf);
    if (st != HPS_OK) return st;
    st = hps_iso_enter(ctx->dto);
    if (st != HPS_OK) return st;
    b.data = out;
    b.capacity = capacity;
    b.length = 0u;
    st = encode(&b, ctx, msg);
    st = hps_iso_leave(ctx->dto, st);
    if (st == HPS_OK && mac) {
        uint8_t signature[8];
        st = authenticate(ctx->prf, msg, mac, out, b.length, signature);
        if (st == HPS_OK) hps_memcpy(out + b.length - 8u, signature, 8u);
        hps_secure_zero(signature, sizeof(signature));
    }
    if (st == HPS_OK) msg->length = b.length;
    else hps_secure_zero(out, capacity);
    return st;
}

static hps_status_t unpack_impl(const hps_iso8583_ctx_t *ctx,
    const uint8_t *input, size_t length, hps_iso8583_msg_t *msg, const hps_iso8583_mac_t *mac)
{
    hps_iso_reader_t in;
    hps_status_t st;
    if (!msg) return HPS_ERR_NULL_ARG;
    hps_memset(msg, 0, sizeof(*msg));
    if (!ctx || !input) return HPS_ERR_NULL_ARG;
    st = hps_iso8583_profile_validate(ctx->prf);
    if (st != HPS_OK) return st;
    st = hps_iso_enter(ctx->dto);
    if (st != HPS_OK) return st;
    hps_iso_reset(ctx->dto);
    in.ptr = input;
    in.left = length;
    st = decode(&in, ctx, msg);
    if (st == HPS_OK && mac) st = authenticate(ctx->prf, msg, mac, input, length, NULL);
    if (st != HPS_OK) hps_iso_reset(ctx->dto);
    st = hps_iso_leave(ctx->dto, st);
    if (st == HPS_OK) msg->length = length;
    return st;
}

hps_status_t hps_iso8583_msg_pack_mac(uint8_t *out, size_t capacity,
    const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg, const hps_iso8583_mac_t *mac)
{
    if (!mac) return HPS_ERR_NULL_ARG;
    return pack_impl(out, capacity, ctx, msg, mac);
}

hps_status_t hps_iso8583_msg_unpack_mac(const hps_iso8583_ctx_t *ctx,
    const uint8_t *input, size_t length, hps_iso8583_msg_t *msg, const hps_iso8583_mac_t *mac)
{
    if (!mac) return HPS_ERR_NULL_ARG;
    return unpack_impl(ctx, input, length, msg, mac);
}

hps_status_t hps_iso8583_msg_pack_ex(uint8_t *out, size_t capacity,
    const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg)
{
    return pack_impl(out, capacity, ctx, msg, NULL);
}

hps_status_t hps_iso8583_msg_unpack_ex(const hps_iso8583_ctx_t *ctx,
    const uint8_t *input, size_t length, hps_iso8583_msg_t *msg)
{
    return unpack_impl(ctx, input, length, msg, NULL);
}

hps_status_t hps_iso8583_msg_append(hps_byte_buffer_t *out, const hps_iso8583_ctx_t *ctx,
    hps_iso8583_msg_t *msg)
{
    hps_status_t st;
    if (!out || !out->data || !msg) return HPS_ERR_NULL_ARG;
    if (out->length > out->capacity) return HPS_ERR_CORRUPT_STATE;
    st = pack_impl(out->data + out->length, out->capacity - out->length, ctx, msg, NULL);
    if (st == HPS_OK) out->length += msg->length;
    return st;
}

size_t hps_iso8583_msg_pack(uint8_t *out, size_t capacity, const hps_iso8583_ctx_t *ctx)
{
    hps_iso8583_msg_t msg;
    return hps_iso8583_msg_pack_ex(out, capacity, ctx, &msg) == HPS_OK ? msg.length : 0u;
}

size_t hps_iso8583_msg_unpack(const hps_iso8583_ctx_t *ctx, const uint8_t *input, size_t length)
{
    hps_iso8583_msg_t msg;
    return hps_iso8583_msg_unpack_ex(ctx, input, length, &msg) == HPS_OK ? msg.length : 0u;
}
