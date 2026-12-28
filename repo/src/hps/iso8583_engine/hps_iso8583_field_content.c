#include "hps_iso8583_field_codec.h"

static bool content_valid(const hps_iso8583_rule_t *codec, const uint8_t *data, size_t length)
{
    static const char track_special[] = ":;<=>?";
    size_t i;
    if (length == 0u || codec->content == HPS_ISO_C_ANY || codec->content == HPS_ISO_C_B)
        return true;
    if (codec->content == HPS_ISO_C_XN &&
        (length < 2u || (data[0] != 'C' && data[0] != 'D')))
        return false;

    for (i = codec->content == HPS_ISO_C_XN ? 1u : 0u; i < length; ++i) {
        const uint8_t c = data[i];
        const bool alpha = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        const bool digit = c >= '0' && c <= '9';
        const bool space = c == ' ';
        const bool special = c > ' ' && c <= '~' && !alpha && !digit;
        switch (codec->content) {
        case HPS_ISO_C_A:   if (!alpha && !space) return false; break;
        case HPS_ISO_C_N:
        case HPS_ISO_C_XN:  if (!digit) return false; break;
        case HPS_ISO_C_S:   if (!special) return false; break;
        case HPS_ISO_C_AN:  if (!alpha && !digit) return false; break;
        case HPS_ISO_C_AS:  if (!alpha && !special && !space) return false; break;
        case HPS_ISO_C_NS:  if (!digit && !special) return false; break;
        case HPS_ISO_C_ANS: if (!alpha && !digit && !special && !space) return false; break;
        case HPS_ISO_C_ANP: if (!alpha && !digit && !space) return false; break;
        case HPS_ISO_C_P:   if (!space) return false; break;
        case HPS_ISO_C_Z: {
            size_t j = 0u;
            while (track_special[j] && c != (uint8_t)track_special[j]) ++j;
            if (!digit && !track_special[j]) return false;
            break;
        }
        default: return false;
        }
    }
    return true;
}

bool hps_iso8583_field_content_valid(const hps_iso8583_rule_t *def, const uint8_t *data, size_t length)
{
    const hps_iso8583_rule_t *codec = def;
    uint8_t fill;

    /* Fixed-width padding remains in the DTO. Ignore it only for class validation. */
    if (content_valid(codec, data, length)) return true;
    if (def->length != HPS_ISO_FIXED || codec->pad == HPS_ISO_EXACT ||
        codec->content == HPS_ISO_C_XN) return false;

    fill = (hps_iso8583_packed(codec) ? (uint8_t)'0' : hps_iso8583_fill_symbol(codec));
    while (length != 0u) {
        if (hps_iso8583_left_pad(codec)) {
            if (*data != fill) break;
            ++data;
        } else if (data[length - 1u] != fill) {
            break;
        }
        --length;
    }
    return length != 0u && content_valid(codec, data, length);
}
