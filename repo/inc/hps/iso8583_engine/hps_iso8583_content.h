#ifndef HPS_ISO8583_CONTENT_H
#define HPS_ISO8583_CONTENT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_ISO8583_CONTENT_ITEMS(item_) \
    item_(HPS_ISO_C_ANY, "HPS_ISO_C_ANY") \
    item_(HPS_ISO_C_A, "HPS_ISO_C_A") \
    item_(HPS_ISO_C_N, "HPS_ISO_C_N") \
    item_(HPS_ISO_C_XN, "HPS_ISO_C_XN") \
    item_(HPS_ISO_C_S, "HPS_ISO_C_S") \
    item_(HPS_ISO_C_AN, "HPS_ISO_C_AN") \
    item_(HPS_ISO_C_AS, "HPS_ISO_C_AS") \
    item_(HPS_ISO_C_NS, "HPS_ISO_C_NS") \
    item_(HPS_ISO_C_ANS, "HPS_ISO_C_ANS") \
    item_(HPS_ISO_C_ANP, "HPS_ISO_C_ANP") \
    item_(HPS_ISO_C_B, "HPS_ISO_C_B") \
    item_(HPS_ISO_C_P, "HPS_ISO_C_P") \
    item_(HPS_ISO_C_Z, "HPS_ISO_C_Z")

typedef enum {
    HPS_ISO8583_CONTENT_ITEMS(HPS_ENUM_EXPAND_VALUE)
    HPS_ISO8583_CONTENT_COUNT
} hps_iso8583_content_t;

HPS_ENUM_DECLARE(hps_iso8583_content_t, hps_iso8583_content, HPS_ISO8583_CONTENT_ITEMS);

#define HPS_ISO8583_CONTENT_INIT HPS_ISO_C_ANY

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_CONTENT_H */
