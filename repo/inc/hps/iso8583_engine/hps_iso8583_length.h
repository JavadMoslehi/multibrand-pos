#ifndef HPS_ISO8583_LENGTH_H
#define HPS_ISO8583_LENGTH_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_ISO8583_LENGTH_ITEMS(item_) \
    item_(HPS_ISO_FIXED, "HPS_ISO_FIXED") \
    item_(HPS_ISO_L, "HPS_ISO_L") \
    item_(HPS_ISO_LL, "HPS_ISO_LL") \
    item_(HPS_ISO_LLL, "HPS_ISO_LLL")

typedef enum {
    HPS_ISO8583_LENGTH_ITEMS(HPS_ENUM_EXPAND_VALUE)
    HPS_ISO8583_LENGTH_COUNT
} hps_iso8583_length_t;

HPS_ENUM_DECLARE(hps_iso8583_length_t, hps_iso8583_length, HPS_ISO8583_LENGTH_ITEMS);

#define HPS_ISO8583_LENGTH_INIT HPS_ISO_FIXED

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_LENGTH_H */
