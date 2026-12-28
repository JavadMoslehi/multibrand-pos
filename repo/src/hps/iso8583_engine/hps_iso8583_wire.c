#include "hps_iso8583_wire.h"
#include "hps_iso8583_bitmap.h"
#include "hps_iso8583_mti.h"
#include "hps_iso8583_field_codec.h"

static hps_status_t write_header(hps_byte_buffer_t *b, const hps_iso8583_profile_t *p,
                                  const hps_iso8583_msg_t *msg)
{
    hps_status_t st;
    if (p->frame_be16) {
        st = hps_byte_buffer_append_fill(b, 0u, 2u);
        if (st != HPS_OK) return st;
    }
    st = hps_byte_buffer_append(b, p->header, p->header_len);
    if (st != HPS_OK) return st;
    st = hps_iso8583_write_mti(b, p, msg);
    if (st != HPS_OK) return st;
    return hps_iso8583_write_bitmap(b, p, msg);
}

static hps_status_t read_header(hps_iso8583_reader_t *in, const hps_iso8583_profile_t *p,
                                 hps_iso8583_msg_t *msg)
{
    const uint8_t *v;
    hps_status_t st;
    if (p->frame_be16) {
        v = hps_iso8583_take(in, 2u);
        if (!v) return HPS_ERR_UNDERFLOW;
        if ((((size_t)v[0] << 8) | v[1]) != in->left) return HPS_ERR_EXACT_LEN;
    }
    v = hps_iso8583_take(in, p->header_len);
    if (!v) return HPS_ERR_UNDERFLOW;
    if (p->header_len && hps_memcmp(p->header, v, p->header_len))
        return HPS_ERR_POLICY_VIOLATION;
    st = hps_iso8583_read_mti(in, p, msg);
    if (st != HPS_OK) return st;
    return hps_iso8583_read_bitmap(in, p, msg);
}

hps_status_t hps_iso8583_encode(hps_byte_buffer_t *b, const hps_iso8583_ctx_t *ctx,
                            hps_iso8583_msg_t *msg)
{
    size_t i;
    const hps_iso8583_profile_t *p = ctx->prf;
    hps_status_t st = hps_iso8583_check_message(ctx, msg, true);
    if (st != HPS_OK) return st;
    st = write_header(b, p, msg);
    if (st != HPS_OK) return st;
    for (i = 0u; i < p->count; ++i) {
        const hps_iso8583_rule_t *r = &p->rules[i];
        if (hps_iso8583_marked(msg->bitmap, r->de)) {
            msg->failed_field = r->de;
            st = hps_iso8583_write_field(b, r, &ctx->dto->field[hps_iso8583_slot(r) - 1u]);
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

hps_status_t hps_iso8583_decode(hps_iso8583_reader_t *in, const hps_iso8583_ctx_t *ctx,
                            hps_iso8583_msg_t *msg)
{
    size_t i = 0u;
    uint16_t de;
    const hps_iso8583_profile_t *p = ctx->prf;
    hps_status_t st = read_header(in, p, msg);
    if (st != HPS_OK) return st;
    hps_memcpy(ctx->dto->mti, msg->mti, 4u);
    for (de = 2u; de <= msg->bitmap_len * 8u; ++de) {
        if (de == 65u || !hps_iso8583_marked(msg->bitmap, de)) continue;
        msg->failed_field = de;
        while (i < p->count && p->rules[i].de < de) ++i;
        if (i == p->count || p->rules[i].de != de) return HPS_ERR_UNSUPPORTED;
        st = hps_iso8583_read_field(in, &p->rules[i], ctx->dto);
        if (st != HPS_OK) return st;
    }
    msg->failed_field = 0u;
    if (in->left) return HPS_ERR_EXACT_LEN;
    return hps_iso8583_check_message(ctx, msg, false);
}
