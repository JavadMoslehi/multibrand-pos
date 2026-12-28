#include "hps_iso8583_field_codec.h"
#include "hps/encoding/hps_hex.h"

hps_status_t hps_iso8583_write_packed(uint8_t *p, const hps_iso8583_rule_t *r,
    const hps_iso8583_field_t *f, size_t symbols)
{
    size_t i;
    size_t start = hps_iso8583_left_pad(r) ? symbols - f->len + (symbols & 1u) : 0u;
    uint8_t fill = hps_iso8583_fill_symbol(r);
    if ((symbols & 1u) && r->pad == HPS_ISO_EXACT) return HPS_ERR_EXACT_LEN;
    /* F is only an alignment nibble, never a decimal digit. */
    if (fill == 15u && symbols != f->len) return HPS_ERR_EXACT_LEN;
    hps_memset(p, (int)(fill * 17u), symbols / 2u + symbols % 2u);
    for (i = 0u; i < f->len; ++i) {
        size_t k = start + i;
        uint8_t *b = p + k / 2u;
        uint8_t v = f->value[i];
        if (v >= '0' && v <= '9') v = (uint8_t)(v - '0');
        else if (r->format == HPS_ISO_TRACK2 && (v == '=' || v == 'D' || v == 'd')) v = 13u;
        else if (r->content == HPS_ISO_C_Z && v >= ':' && v <= '?')
            v = (uint8_t)(v - ':' + 10);
        else if (r->format == HPS_ISO_BCD_HEX || r->content == HPS_ISO_C_XN) {
            if (hps_hex_to_nibble(v, &v) != HPS_OK) return HPS_ERR_INVALID_ARG;
        } else return HPS_ERR_INVALID_ARG;
        if (k & 1u) *b = (uint8_t)((*b & 240u) | v);
        else *b = (uint8_t)((*b & 15u) | ((unsigned int)v << 4));
    }
    return HPS_OK;
}

hps_status_t hps_iso8583_read_packed(const uint8_t *p, const hps_iso8583_rule_t *r,
                                 uint8_t *dst, size_t symbols)
{
    size_t i;
    size_t start = 0u;
    if (symbols & 1u) {
        uint8_t spare;
        if (r->pad == HPS_ISO_EXACT) return HPS_ERR_EXACT_LEN;
        start = hps_iso8583_left_pad(r) ? 1u : 0u;
        spare = (uint8_t)(start ? (unsigned int)p[0] >> 4 : p[symbols / 2u] & 15u);
        if (spare != hps_iso8583_fill_symbol(r)) return HPS_ERR_INVALID_ARG;
    }
    for (i = 0u; i < symbols; ++i) {
        size_t k = start + i;
        uint8_t b = p[k / 2u];
        uint8_t v = (uint8_t)((k & 1u) ? b & 15u : (unsigned int)b >> 4);
        if (v <= 9u) dst[i] = (uint8_t)('0' + v);
        else if (r->content == HPS_ISO_C_Z) dst[i] = (uint8_t)(':' + v - 10u);
        else if (r->format == HPS_ISO_BCD_HEX || r->content == HPS_ISO_C_XN)
            dst[i] = (uint8_t)('A' + v - 10u);
        else if (v == 13u && r->format == HPS_ISO_TRACK2) dst[i] = '=';
        else return HPS_ERR_INVALID_ARG;
    }
    return HPS_OK;
}
