#include "hps_iso8583_wire.h"
#include "hps_iso8583_bitmap.h"

hps_status_t hps_iso8583_check_message(const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg,
                                    bool packing)
{
    size_t i;
    const hps_iso8583_profile_t *p = ctx->prf;
    const hps_iso8583_dto_t *d = ctx->dto;
    uint8_t mapped[HPS_ISO8583_MAP_BYTES];
    if (!hps_iso8583_digits(d->mti, 4u) ||
        (p->expected_mti && hps_memcmp(p->expected_mti, d->mti, 4u)))
        return HPS_ERR_POLICY_VIOLATION;
    hps_memcpy(msg->mti, d->mti, 4u);
    hps_memset(mapped, 0, sizeof(mapped));
    if (packing) msg->bitmap_len = 8u;
    for (i = 0u; i < p->count; ++i) {
        const hps_iso8583_rule_t *r = &p->rules[i];
        uint16_t slot = hps_iso8583_slot(r);
        bool has = d->field[slot - 1u].value != NULL;
        msg->failed_field = r->de;
        if (r->presence == HPS_ISO_REQUIRED && !has) return HPS_ERR_POLICY_VIOLATION;
        if (r->condition && has != r->condition(d->field, d->mti))
            return HPS_ERR_POLICY_VIOLATION;
        if (packing && has) {
            hps_iso8583_mark(mapped, slot);
            hps_iso8583_mark(msg->bitmap, r->de);
            if (r->de > 128u) msg->bitmap_len = 24u;
            else if (r->de > 64u && msg->bitmap_len < 16u) msg->bitmap_len = 16u;
        }
    }
    if (packing) {
        for (i = 0u; i < HPS_ISO8583_FIELDS; ++i) {
            if (d->field[i].value && !hps_iso8583_marked(mapped, i + 1u)) {
                msg->failed_field = (uint16_t)(i + 1u);
                return HPS_ERR_UNSUPPORTED;
            }
        }
        if (msg->bitmap_len >= 16u) hps_iso8583_mark(msg->bitmap, 1u);
        if (msg->bitmap_len == 24u) hps_iso8583_mark(msg->bitmap, 65u);
    }
    msg->failed_field = 0u;
    return HPS_OK;
}
