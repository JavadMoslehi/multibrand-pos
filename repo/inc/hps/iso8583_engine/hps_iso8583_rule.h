#ifndef HPS_ISO8583_RULE_H
#define HPS_ISO8583_RULE_H

#include "hps/iso8583_engine/hps_iso8583_format.h"
#include "hps/iso8583_engine/hps_iso8583_length.h"
#include "hps/iso8583_engine/hps_iso8583_unit.h"
#include "hps/iso8583_engine/hps_iso8583_pad.h"
#include "hps/iso8583_engine/hps_iso8583_presence.h"
#include "hps/iso8583_engine/hps_iso8583_content.h"
#include "hps/iso8583_engine/hps_iso8583_transform.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_iso8583_rule_s {
    uint16_t de;             /* Wire number. 1 and 65 are extension flags. */
    uint16_t slot;           /* Raw DTO slot. Zero selects de. */
    uint16_t min_len;
    uint16_t max_len;        /* Fixed width or largest permitted prefix value. */
    hps_iso8583_length_t length;
    hps_iso8583_format_t prefix;
    hps_iso8583_format_t format;
    hps_iso8583_unit_t unit;
    hps_iso8583_pad_t pad;
    hps_iso8583_presence_t presence;
    hps_iso8583_condition_fn condition;
    const hps_iso8583_transform_t *transform;
    hps_iso8583_content_t content;
} hps_iso8583_rule_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_RULE_H */
