#ifndef HPS_ISO8583_DTO_H
#define HPS_ISO8583_DTO_H

#include "hps/iso8583_engine/hps_iso8583_limits.h"
#include "hps/iso8583_engine/hps_iso8583_field.h"
#include "hps/memory/hps_byte_buffer.h"
#include "hps/memory/hps_mempool.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A live DTO is non-copyable. Use the functions below, never edit its members.
 * Input and output bytes must be separate from the DTO and its block.
 * A private pool block owns all field bytes for the lifetime of the DTO. */
typedef struct hps_iso8583_dto_s {
    hps_iso8583_field_t field[HPS_ISO8583_FIELDS];
    uint8_t mti[4];
    hps_byte_buffer_t storage;
    hps_mempool_t *pool;
    hps_lock_t lock;
} hps_iso8583_dto_t;

/* Init and release require exclusive ownership. Initialize the pool before
 * starting workers. Use synchronized HPS locks for shared pools and DTOs. */
hps_status_t hps_iso8583_dto_init(hps_iso8583_dto_t *dto, hps_mempool_t *pool, hps_lock_t lock);
hps_status_t hps_iso8583_dto_release(hps_iso8583_dto_t *dto);
hps_status_t hps_iso8583_dto_clear(hps_iso8583_dto_t *dto);
hps_status_t hps_iso8583_dto_set_mti(hps_iso8583_dto_t *dto, const uint8_t mti[4]);
hps_status_t hps_iso8583_dto_get_mti(const hps_iso8583_dto_t *dto, uint8_t mti[4]);
hps_status_t hps_iso8583_dto_set(hps_iso8583_dto_t *dto, uint16_t slot,
                                  const uint8_t *bytes, size_t length);
hps_status_t hps_iso8583_dto_remove(hps_iso8583_dto_t *dto, uint16_t slot);
/* Missing returns HPS_ERR_OUT_OF_RANGE. Overflow reports the required size. */
hps_status_t hps_iso8583_dto_get(const hps_iso8583_dto_t *dto, uint16_t slot,
                                  uint8_t *out, size_t capacity, size_t *length);
hps_status_t hps_iso8583_dto_has(const hps_iso8583_dto_t *dto, uint16_t slot, bool *present);

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_DTO_H */
