#include "hps_iso8583_field_codec.h"

static bool valid_length(const hps_iso8583_rule_t *r)
{
    if (!r->max_len || r->min_len > r->max_len ||
        !hps_iso8583_length_is_valid(r->length)) return false;
    if (r->length == HPS_ISO_FIXED || r->prefix == HPS_ISO_U16_BE) return true;
    if (r->prefix == HPS_ISO_U8) return r->max_len <= 255u;
    switch (r->length) {
    case HPS_ISO_L:   return r->max_len <= 9u;
    case HPS_ISO_LL:  return r->max_len <= 99u;
    case HPS_ISO_LLL: return r->max_len <= 999u;
    default:          return false;
    }
}

bool hps_iso8583_valid_rule(const hps_iso8583_rule_t *r)
{
    bool space = r->pad == HPS_ISO_LEFT_SPACE || r->pad == HPS_ISO_RIGHT_SPACE;
    bool hex_f = r->pad == HPS_ISO_LEFT_F || r->pad == HPS_ISO_RIGHT_F;
    if ((!hps_iso8583_binary_length(r) && r->prefix != HPS_ISO_ASCII && r->prefix != HPS_ISO_BCD) ||
        !hps_iso8583_format_is_valid(r->format) ||
        r->format == HPS_ISO_U8 || r->format == HPS_ISO_U16_BE ||
        !hps_iso8583_content_is_valid(r->content) ||
        (r->content == HPS_ISO_C_B && r->format != HPS_ISO_BINARY &&
         r->format != HPS_ISO_CUSTOM) ||
        (hps_iso8583_packed(r) && r->content != HPS_ISO_C_ANY && r->content != HPS_ISO_C_N &&
         r->content != HPS_ISO_C_XN && r->content != HPS_ISO_C_Z) ||
        (r->format == HPS_ISO_DIGITS && r->content != HPS_ISO_C_ANY &&
         r->content != HPS_ISO_C_N) ||
        !hps_iso8583_pad_is_valid(r->pad) ||
        !hps_iso8583_unit_is_valid(r->unit) ||
        !hps_iso8583_presence_is_valid(r->presence) ||
        ((r->condition != NULL) != (r->presence == HPS_ISO_CONDITIONAL))) return false;
    if (!valid_length(r)) return false;
    if (r->format == HPS_ISO_CUSTOM)
        return r->pad == HPS_ISO_EXACT && r->unit == HPS_ISO_OCTETS &&
               r->transform && r->transform->encode && r->transform->decode;
    if (r->transform || (space && r->format != HPS_ISO_ASCII) ||
        (hex_f && !hps_iso8583_packed(r))) return false;
    if (hps_iso8583_packed(r) && r->unit == HPS_ISO_OCTETS && r->max_len > UINT16_MAX / 2u)
        return false;
    if (hps_iso8583_packed(r) && r->length == HPS_ISO_FIXED && r->unit == HPS_ISO_SYMBOLS &&
        (r->max_len & 1u) && r->pad == HPS_ISO_EXACT) return false;
    return true;
}
