#include "hps_iso8583_field_codec.h"
#include "hps/encoding/hps_bcd.h"

size_t hps_iso8583_prefix_width(const hps_iso8583_rule_t *r)
{
    if (r->length == HPS_ISO_FIXED) return 0u;
    if (r->prefix == HPS_ISO_ASCII) return (size_t)r->length;
    if (r->prefix == HPS_ISO_U8) return 1u;
    if (r->prefix == HPS_ISO_U16_BE) return 2u;
    return r->length == HPS_ISO_LLL ? 2u : 1u;
}

void hps_iso8583_write_length(const hps_iso8583_rule_t *r, uint8_t *p, size_t n)
{
    size_t i = hps_iso8583_prefix_width(r);
    while (i != 0u) {
        --i;
        if (hps_iso8583_binary_length(r)) {
            p[i] = (uint8_t)(n & 255u);
            n >>= 8;
        } else if (r->prefix == HPS_ISO_BCD) {
            p[i] = hps_uint8_to_bcd((uint8_t)(n % 100u));
            n /= 100u;
        } else {
            p[i] = (uint8_t)('0' + n % 10u);
            n /= 10u;
        }
    }
}

hps_status_t hps_iso8583_read_length(hps_iso8583_reader_t *in, const hps_iso8583_rule_t *r, size_t *n)
{
    size_t i;
    size_t width = hps_iso8583_prefix_width(r);
    const uint8_t *p = hps_iso8583_take(in, width);
    if (!p) return HPS_ERR_UNDERFLOW;
    *n = width == 0u ? r->max_len : 0u;
    for (i = 0u; i < width; ++i) {
        if (hps_iso8583_binary_length(r)) *n = (*n << 8) | p[i];
        else if (r->prefix == HPS_ISO_BCD) {
            if (!hps_bcd_byte_is_valid(p[i])) return HPS_ERR_INVALID_ARG;
            *n = *n * 100u + hps_bcd_to_uint8(p[i]);
        } else {
            if (!hps_iso8583_digits(p + i, 1u)) return HPS_ERR_INVALID_ARG;
            *n = *n * 10u + (size_t)(p[i] - '0');
        }
    }
    if (*n < r->min_len || *n > r->max_len) return HPS_ERR_OUT_OF_RANGE;
    return HPS_OK;
}
