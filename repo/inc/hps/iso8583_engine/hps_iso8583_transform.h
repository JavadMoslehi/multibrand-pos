#ifndef HPS_ISO8583_TRANSFORM_H
#define HPS_ISO8583_TRANSFORM_H

#include "hps/iso8583_engine/hps_iso8583_field.h"
#include "hps/memory/hps_byte_buffer.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Callbacks run inside the DTO lock. They must be reentrant, may not retain
 * arguments or call the locking DTO API. A true condition requires the field,
 * false forbids it. Inspect the complete snapshot via field[slot-1]. */
typedef bool (*hps_iso8583_condition_fn)(const hps_iso8583_field_t *fields,
                                         const uint8_t *mti);
typedef hps_status_t (*hps_iso8583_transform_fn)(hps_byte_buffer_t *out,
                                                 const uint8_t *input, size_t length);
typedef struct {
    hps_iso8583_transform_fn encode;
    hps_iso8583_transform_fn decode;
} hps_iso8583_transform_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_TRANSFORM_H */
