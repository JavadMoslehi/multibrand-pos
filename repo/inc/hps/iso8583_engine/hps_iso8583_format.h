#ifndef HPS_ISO8583_FORMAT_H
#define HPS_ISO8583_FORMAT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_ISO8583_FORMAT_ITEMS(item_) \
    item_(HPS_ISO_ASCII, "HPS_ISO_ASCII") \
    item_(HPS_ISO_BCD, "HPS_ISO_BCD") \
    item_(HPS_ISO_BINARY, "HPS_ISO_BINARY") \
    item_(HPS_ISO_TRACK2, "HPS_ISO_TRACK2") \
    item_(HPS_ISO_DIGITS, "HPS_ISO_DIGITS") \
    item_(HPS_ISO_CUSTOM, "HPS_ISO_CUSTOM") \
    item_(HPS_ISO_U8, "HPS_ISO_U8") \
    item_(HPS_ISO_U16_BE, "HPS_ISO_U16_BE") \
    item_(HPS_ISO_BCD_HEX, "HPS_ISO_BCD_HEX")

typedef enum {
    HPS_ISO8583_FORMAT_ITEMS(HPS_ENUM_EXPAND_VALUE)
    HPS_ISO8583_FORMAT_COUNT
} hps_iso8583_format_t;

HPS_ENUM_DECLARE(hps_iso8583_format_t, hps_iso8583_format, HPS_ISO8583_FORMAT_ITEMS);

#define HPS_ISO8583_FORMAT_INIT HPS_ISO_ASCII

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_FORMAT_H */
