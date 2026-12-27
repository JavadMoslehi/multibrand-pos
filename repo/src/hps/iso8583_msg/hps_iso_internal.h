#ifndef HPS_ISO_INTERNAL_H
#define HPS_ISO_INTERNAL_H
#include "hps/iso8583_msg/hps_iso8583.h"
#include "hps/memory/hps_memory_bytes.h"

typedef struct {
    const uint8_t *ptr;
    size_t left;
} hps_iso_reader_t;

static hps_inline uint16_t iso_slot(const hps_iso8583_rule_t *r)
{
    return r->slot == 0u ? r->de : r->slot;
}

static hps_inline bool iso_digits(const uint8_t *data, size_t n)
{
    size_t i;
    for (i = 0u; i < n; ++i)
        if (data[i] < '0' || data[i] > '9') return false;
    return true;
}

static hps_inline const uint8_t *iso_take(hps_iso_reader_t *in, size_t n)
{
    const uint8_t *p = in->ptr;
    if (n > in->left) return NULL;
    in->ptr += n;
    in->left -= n;
    return p;
}

hps_status_t hps_iso_enter(const hps_iso8583_dto_t *dto);
hps_status_t hps_iso_leave(const hps_iso8583_dto_t *dto, hps_status_t status);
void hps_iso_reset(hps_iso8583_dto_t *dto);
hps_status_t hps_iso_write_field(hps_byte_buffer_t *out, const hps_iso8583_rule_t *r,
                                 const hps_iso8583_field_t *field);
hps_status_t hps_iso_read_field(hps_iso_reader_t *in, const hps_iso8583_rule_t *r,
                                hps_iso8583_dto_t *dto);
#endif
