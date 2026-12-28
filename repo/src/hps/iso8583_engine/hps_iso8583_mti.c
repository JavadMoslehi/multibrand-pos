#include "hps_iso8583_mti.h"
#include "hps/encoding/hps_bcd.h"

hps_status_t hps_iso8583_write_mti(hps_byte_buffer_t *b, const hps_iso8583_profile_t *p,
                                  const hps_iso8583_msg_t *msg)
{
    uint8_t mti[2];
    hps_status_t st;
    if (p->mti_format == HPS_ISO_ASCII) st = hps_byte_buffer_append(b, msg->mti, 4u);
    else if (p->mti_format == HPS_ISO_U16_BE) {
        size_t i;
        unsigned int value = 0u;
        for (i = 0u; i < 4u; ++i) value = value * 10u + (unsigned int)(msg->mti[i] - '0');
        mti[0] = (uint8_t)(value >> 8);
        mti[1] = (uint8_t)(value & 255u);
        st = hps_byte_buffer_append(b, mti, 2u);
    } else {
        size_t i;
        for (i = 0u; i < 2u; ++i)
            mti[i] = (uint8_t)((msg->mti[2u*i] - '0') * 16 + (msg->mti[2u*i+1u] - '0'));
        st = hps_byte_buffer_append(b, mti, 2u);
    }
    return st;
}

hps_status_t hps_iso8583_read_mti(hps_iso8583_reader_t *in, const hps_iso8583_profile_t *p,
                                 hps_iso8583_msg_t *msg)
{
    const uint8_t *v;
    size_t i;
    v = hps_iso8583_take(in, p->mti_format == HPS_ISO_ASCII ? 4u : 2u);
    if (!v) return HPS_ERR_UNDERFLOW;
    if (p->mti_format == HPS_ISO_ASCII) hps_memcpy(msg->mti, v, 4u);
    else if (p->mti_format == HPS_ISO_U16_BE) {
        unsigned int value = ((unsigned int)v[0] << 8) | v[1];
        if (value > 9999u) return HPS_ERR_INVALID_ARG;
        for (i = 4u; i > 0u; --i) {
            msg->mti[i - 1u] = (uint8_t)('0' + value % 10u);
            value /= 10u;
        }
    } else {
        for (i = 0u; i < 2u; ++i) {
            if (!hps_bcd_byte_is_valid(v[i])) return HPS_ERR_INVALID_ARG;
            msg->mti[2u*i] = (uint8_t)('0' + (v[i] >> 4));
            msg->mti[2u*i+1u] = (uint8_t)('0' + (v[i] & 15u));
        }
    }
    if (!hps_iso8583_digits(msg->mti, 4u) ||
        (p->expected_mti && hps_memcmp(p->expected_mti, msg->mti, 4u)))
        return HPS_ERR_POLICY_VIOLATION;
    return HPS_OK;
}
