#ifndef HPS_ISO8583_PRESENCE_H
#define HPS_ISO8583_PRESENCE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_ISO8583_PRESENCE_ITEMS(item_) \
    item_(HPS_ISO_OPTIONAL, "HPS_ISO_OPTIONAL") \
    item_(HPS_ISO_REQUIRED, "HPS_ISO_REQUIRED") \
    item_(HPS_ISO_CONDITIONAL, "HPS_ISO_CONDITIONAL")

typedef enum {
    HPS_ISO8583_PRESENCE_ITEMS(HPS_ENUM_EXPAND_VALUE)
    HPS_ISO8583_PRESENCE_COUNT
} hps_iso8583_presence_t;

HPS_ENUM_DECLARE(hps_iso8583_presence_t, hps_iso8583_presence, HPS_ISO8583_PRESENCE_ITEMS);

#define HPS_ISO8583_PRESENCE_INIT HPS_ISO_OPTIONAL

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_PRESENCE_H */
