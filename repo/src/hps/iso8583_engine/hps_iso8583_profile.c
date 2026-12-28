#include "hps_iso8583_internal.h"

hps_status_t hps_iso8583_profile_validate(const hps_iso8583_profile_t *p)
{
    uint8_t used[HPS_ISO8583_MAP_BYTES];
    size_t i;
    uint16_t last = 0u;
    if (!p || (p->count && !p->rules) || (p->header_len && !p->header))
        return HPS_ERR_NULL_ARG;
    if (p->maps < 1u || p->maps > 3u || p->count > HPS_ISO8583_FIELDS ||
        (p->bitmap_format != HPS_ISO_BINARY && p->bitmap_format != HPS_ISO_ASCII) ||
        (p->mti_format != HPS_ISO_ASCII && p->mti_format != HPS_ISO_BCD &&
         p->mti_format != HPS_ISO_U16_BE) ||
        (p->expected_mti && !hps_iso8583_digits(p->expected_mti, 4u)) ||
        (p->frame_be16 && p->header_len > UINT16_MAX)) return HPS_ERR_INVALID_ARG;
    hps_memset(used, 0, sizeof(used));
    for (i = 0u; i < p->count; ++i) {
        const hps_iso8583_rule_t *r = &p->rules[i];
        size_t k = hps_iso8583_slot(r);
        uint8_t bit;
        if (r->de <= last || r->de == 1u || r->de == 65u || r->de > 64u * p->maps ||
            k == 0u || k > HPS_ISO8583_FIELDS || !hps_iso8583_valid_rule(r))
            return HPS_ERR_INVALID_ARG;
        --k;
        bit = (uint8_t)(1u << (k % 8u));
        if ((used[k / 8u] & bit) != 0u) return HPS_ERR_INVALID_ARG;
        used[k / 8u] |= bit;
        last = r->de;
    }
    return HPS_OK;
}
