#ifndef HPS_ISO8583_UNIT_H
#define HPS_ISO8583_UNIT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_ISO8583_UNIT_ITEMS(item_) \
    item_(HPS_ISO_SYMBOLS, "HPS_ISO_SYMBOLS") \
    item_(HPS_ISO_OCTETS, "HPS_ISO_OCTETS")

typedef enum {
    HPS_ISO8583_UNIT_ITEMS(HPS_ENUM_EXPAND_VALUE)
    HPS_ISO8583_UNIT_COUNT
} hps_iso8583_unit_t;

HPS_ENUM_DECLARE(hps_iso8583_unit_t, hps_iso8583_unit, HPS_ISO8583_UNIT_ITEMS);

#define HPS_ISO8583_UNIT_INIT HPS_ISO_SYMBOLS

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_UNIT_H */
