#include "hps_iso8583_wire.h"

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
    st = hps_iso8583_enter(ctx->dto);
    if (st != HPS_OK) return st;
    b.data = out;
    b.capacity = capacity;
    b.length = 0u;
    st = hps_iso8583_encode(&b, ctx, msg);
    st = hps_iso8583_leave(ctx->dto, st);
    if (st == HPS_OK && mac) {
        uint8_t signature[8];
        st = hps_iso8583_authenticate(ctx->prf, msg, mac, out, b.length, signature);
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
    hps_iso8583_reader_t in;
    hps_status_t st;
    if (!msg) return HPS_ERR_NULL_ARG;
    hps_memset(msg, 0, sizeof(*msg));
    if (!ctx || !input) return HPS_ERR_NULL_ARG;
    st = hps_iso8583_profile_validate(ctx->prf);
    if (st != HPS_OK) return st;
    st = hps_iso8583_enter(ctx->dto);
    if (st != HPS_OK) return st;
    hps_iso8583_reset(ctx->dto);
    in.ptr = input;
    in.left = length;
    st = hps_iso8583_decode(&in, ctx, msg);
    if (st == HPS_OK && mac) st = hps_iso8583_authenticate(ctx->prf, msg, mac, input, length, NULL);
    if (st != HPS_OK) hps_iso8583_reset(ctx->dto);
    st = hps_iso8583_leave(ctx->dto, st);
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
