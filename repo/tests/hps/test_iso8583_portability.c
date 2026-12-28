#include "hps/iso8583_engine/hps_iso8583_engine.h"

/* A fixed BCD field and a present but empty DE130 exercise all three maps. */
static const hps_iso8583_rule_t fields[] = {
    { 3u, 0u, 1u, 6u, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_BCD, HPS_ISO_SYMBOLS,
      HPS_ISO_LEFT_ZERO, HPS_ISO_REQUIRED, NULL, NULL, HPS_ISO_C_N },
    { 130u, 0u, 0u, 10u, HPS_ISO_LL, HPS_ISO_U8, HPS_ISO_BINARY, HPS_ISO_OCTETS,
      HPS_ISO_EXACT, HPS_ISO_OPTIONAL, NULL, NULL, HPS_ISO_C_B }
};
static const hps_iso8583_profile_t profile = {
    fields, 2u, HPS_ISO_BCD, HPS_ISO_BINARY, 3u, NULL, NULL, 0u, false
};
HPS_BUFFER_POOL_DEFINE(messages, 64u, 1u)

int main(void)
{
    hps_iso8583_dto_t dto;
    hps_iso8583_ctx_t ctx;
    hps_iso8583_msg_t meta;
    hps_iso8583_profile_t invalid = profile;
    hps_iso8583_rule_t rule = fields[0];
    uint8_t bytes[64];
    bool present = false;
    size_t n;
    ctx.dto = &dto;
    ctx.prf = &profile;
    invalid.rules = &rule;
    invalid.count = 1u;
    rule.de = 65u;
    if (hps_iso8583_profile_validate(&invalid) == HPS_OK) return 1;
    rule.de = 3u;
    rule.content = HPS_ISO_C_B;
    if (hps_iso8583_profile_validate(&invalid) == HPS_OK) return 2;
    rule.content = HPS_ISO_C_N;
    rule.length = (hps_iso8583_length_t)99;
    if (hps_iso8583_profile_validate(&invalid) == HPS_OK) return 3;
    if (messages_init(hps_lock_single_owner()) != HPS_OK ||
        hps_iso8583_dto_init(&dto, messages_raw(), hps_lock_single_owner()) != HPS_OK ||
        hps_iso8583_dto_set_mti(&dto, (const uint8_t *)"02X0") == HPS_OK ||
        hps_iso8583_dto_set_mti(&dto, (const uint8_t *)"0200") != HPS_OK ||
        hps_iso8583_dto_set(&dto, 3u, (const uint8_t *)"123", 3u) != HPS_OK ||
        hps_iso8583_dto_set(&dto, 130u, NULL, 0u) != HPS_OK ||
        hps_iso8583_msg_pack_ex(bytes, sizeof(bytes), &ctx, &meta) != HPS_OK) return 4;
    if (meta.length != 30u || bytes[0] != 0x02u || bytes[1] != 0x00u ||
        bytes[2] != 0xA0u || bytes[10] != 0x80u || bytes[18] != 0x40u ||
        bytes[26] != 0x00u || bytes[27] != 0x01u || bytes[28] != 0x23u || bytes[29] != 0x00u)
        return 5;
    n = meta.length;
    if (hps_iso8583_dto_clear(&dto) != HPS_OK ||
        hps_iso8583_msg_unpack_ex(&ctx, bytes, n, &meta) != HPS_OK ||
        meta.bitmap_len != 24u || hps_iso8583_dto_has(&dto, 130u, &present) != HPS_OK ||
        !present || hps_iso8583_dto_get(&dto, 130u, bytes, sizeof(bytes), &n) != HPS_OK ||
        n != 0u || hps_iso8583_dto_release(&dto) != HPS_OK) return 6;
    return 0;
}
