#include "hps_iso8583_bitmap.h"

static bool valid_mac(const hps_iso8583_profile_t *p, const hps_iso8583_msg_t *m,
                       const hps_iso8583_mac_t *mac)
{
    size_t i;
    if (mac->de != 64u && mac->de != 128u && mac->de != 192u) return false;
    if (m->bitmap_len * 8u != mac->de || !hps_iso8583_marked(m->bitmap, mac->de)) return false;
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
hps_status_t hps_iso8583_authenticate(const hps_iso8583_profile_t *p,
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
