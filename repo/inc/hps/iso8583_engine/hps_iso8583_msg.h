#ifndef HPS_ISO8583_MSG_H
#define HPS_ISO8583_MSG_H

#include "hps/iso8583_engine/hps_iso8583_limits.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Per-call wire metadata. No retained pointers into the packet. */
typedef struct hps_iso8583_msg_s {
    uint8_t mti[4];
    uint8_t bitmap[HPS_ISO8583_MAP_BYTES];
    size_t bitmap_len;
    size_t length;
    uint16_t failed_field; /* 0 for message errors. */
} hps_iso8583_msg_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_MSG_H */
