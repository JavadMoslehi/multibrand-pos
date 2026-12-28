#ifndef HPS_ISO8583_FIELD_H
#define HPS_ISO8583_FIELD_H

#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Slots 1..192 use index slot-1. A non-null value of length zero is present. */
typedef struct hps_iso8583_field_s {
    const uint8_t *value;
    uint16_t len;
} hps_iso8583_field_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_FIELD_H */
