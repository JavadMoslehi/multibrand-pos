#include "hps_iso8583_field_codec.h"

/* Transforms only see the bounded payload, never the prefix or adjacent DEs. */
static hps_status_t transform(hps_iso8583_transform_fn fn, const uint8_t *data,
    size_t length, uint8_t *target, size_t cap, size_t *written)
{
    hps_byte_buffer_t buf;
    hps_status_t st;
    buf.data = target;
    buf.capacity = cap;
    buf.length = 0u;
    st = fn(&buf, data, length);
    if (st != HPS_OK) return st;
    if (buf.data != target || buf.capacity != cap || buf.length > cap)
        return HPS_ERR_CORRUPT_STATE;
    *written = buf.length;
    return HPS_OK;
}

hps_status_t hps_iso8583_write_field(hps_byte_buffer_t *out, const hps_iso8583_rule_t *r,
                                 const hps_iso8583_field_t *f)
{
    size_t prefix = hps_iso8583_prefix_width(r);
    size_t room = out->capacity - out->length;
    size_t units = f->len;
    size_t bytes;
    size_t symbols;
    uint8_t *base = out->data + out->length;
    uint8_t *p;
    hps_status_t st;
    if (!hps_iso8583_field_content_valid(r, f->value, f->len)) return HPS_ERR_POLICY_VIOLATION;
    if (room < prefix) return HPS_ERR_OVERFLOW;
    room -= prefix;
    p = base + prefix;
    if (r->format == HPS_ISO_CUSTOM) {
        if (room > r->max_len) room = r->max_len;
        st = transform(r->transform->encode, f->value, f->len, p, room, &units);
        if (st != HPS_OK) return st;
    } else if (hps_iso8583_packed(r) && r->unit == HPS_ISO_OCTETS) {
        /* An octet count alone cannot preserve odd digit counts. */
        if (units & 1u) return HPS_ERR_EXACT_LEN;
        units /= 2u;
    }
    if (units < r->min_len || units > r->max_len) return HPS_ERR_OUT_OF_RANGE;
    if (r->length == HPS_ISO_FIXED && units != r->max_len) {
        if (r->pad == HPS_ISO_EXACT || r->content == HPS_ISO_C_XN)
            return HPS_ERR_EXACT_LEN;
        units = r->max_len;
    }
    symbols = units;
    if (hps_iso8583_packed(r) && r->unit == HPS_ISO_OCTETS) symbols *= 2u;
    bytes = hps_iso8583_packed(r) ? symbols / 2u + symbols % 2u : symbols;
    if (bytes > room) return HPS_ERR_OVERFLOW;
    if (hps_iso8583_packed(r)) {
        st = hps_iso8583_write_packed(p, r, f, symbols);
        if (st != HPS_OK) return st;
    } else if (r->format != HPS_ISO_CUSTOM) {
        if (r->format == HPS_ISO_DIGITS && !hps_iso8583_digits(f->value, f->len))
            return HPS_ERR_INVALID_ARG;
        hps_memset(p, hps_iso8583_fill_symbol(r), bytes);
        hps_memcpy(p + (hps_iso8583_left_pad(r) ? bytes - f->len : 0u), f->value, f->len);
    }
    hps_iso8583_write_length(r, base, units);
    out->length += prefix + bytes;
    return HPS_OK;
}

hps_status_t hps_iso8583_read_field(hps_iso8583_reader_t *in, const hps_iso8583_rule_t *r,
                                hps_iso8583_dto_t *dto)
{
    size_t n;
    size_t room = dto->storage.capacity - dto->storage.length;
    uint8_t *dst = dto->storage.data + dto->storage.length;
    hps_iso8583_field_t *f = &dto->field[hps_iso8583_slot(r) - 1u];
    const uint8_t *p;
    hps_status_t st = hps_iso8583_read_length(in, r, &n);
    if (st != HPS_OK) return st;
    if (hps_iso8583_packed(r) && r->unit == HPS_ISO_OCTETS) n *= 2u;
    p = hps_iso8583_take(in, hps_iso8583_packed(r) ? n / 2u + n % 2u : n);
    if (!p) return HPS_ERR_UNDERFLOW;
    if (r->format == HPS_ISO_CUSTOM) {
        if (room > UINT16_MAX) room = UINT16_MAX;
        st = transform(r->transform->decode, p, n, dst, room, &n);
    } else if (n > room) return HPS_ERR_OVERFLOW;
    else if (hps_iso8583_packed(r)) st = hps_iso8583_read_packed(p, r, dst, n);
    else {
        if (r->format == HPS_ISO_DIGITS && !hps_iso8583_digits(p, n)) return HPS_ERR_INVALID_ARG;
        hps_memcpy(dst, p, n);
    }
    if (st != HPS_OK) return st;
    if (!hps_iso8583_field_content_valid(r, dst, n)) return HPS_ERR_POLICY_VIOLATION;
    f->value = dst;
    f->len = (uint16_t)n;
    dto->storage.length += n;
    return HPS_OK;
}
