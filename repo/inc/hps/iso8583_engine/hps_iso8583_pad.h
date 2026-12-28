#ifndef HPS_ISO8583_PAD_H
#define HPS_ISO8583_PAD_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_ISO8583_PAD_ITEMS(item_) \
    item_(HPS_ISO_EXACT, "HPS_ISO_EXACT") \
    item_(HPS_ISO_LEFT_ZERO, "HPS_ISO_LEFT_ZERO") \
    item_(HPS_ISO_RIGHT_ZERO, "HPS_ISO_RIGHT_ZERO") \
    item_(HPS_ISO_LEFT_SPACE, "HPS_ISO_LEFT_SPACE") \
    item_(HPS_ISO_RIGHT_SPACE, "HPS_ISO_RIGHT_SPACE") \
    item_(HPS_ISO_LEFT_F, "HPS_ISO_LEFT_F") \
    item_(HPS_ISO_RIGHT_F, "HPS_ISO_RIGHT_F")

typedef enum {
    HPS_ISO8583_PAD_ITEMS(HPS_ENUM_EXPAND_VALUE)
    HPS_ISO8583_PAD_COUNT
} hps_iso8583_pad_t;

HPS_ENUM_DECLARE(hps_iso8583_pad_t, hps_iso8583_pad, HPS_ISO8583_PAD_ITEMS);

#define HPS_ISO8583_PAD_INIT HPS_ISO_EXACT

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_PAD_H */
