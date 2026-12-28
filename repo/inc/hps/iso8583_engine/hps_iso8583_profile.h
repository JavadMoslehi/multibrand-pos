#ifndef HPS_ISO8583_PROFILE_H
#define HPS_ISO8583_PROFILE_H

#include "hps/iso8583_engine/hps_iso8583_rule.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_iso8583_profile_s {
    const hps_iso8583_rule_t *rules; /* Strictly increasing wire numbers. */
    size_t count;
    hps_iso8583_format_t mti_format;
    hps_iso8583_format_t bitmap_format; /* Binary or ASCII hex. */
    uint8_t maps;                       /* Maximum number of maps, 1..3. */
    const uint8_t *expected_mti;        /* NULL or four ASCII digits. */
    const uint8_t *header;              /* Optional constant TPDU. */
    size_t header_len;
    bool frame_be16;                    /* Length excludes the two length bytes. */
} hps_iso8583_profile_t;

hps_status_t hps_iso8583_profile_validate(const hps_iso8583_profile_t *profile);

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_PROFILE_H */
