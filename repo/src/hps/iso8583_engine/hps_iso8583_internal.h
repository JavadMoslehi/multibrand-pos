#ifndef HPS_ISO8583_INTERNAL_H
#define HPS_ISO8583_INTERNAL_H
#include "hps/iso8583_engine/hps_iso8583_engine.h"
#include "hps/memory/hps_memory_bytes.h"

typedef struct {
    const uint8_t *ptr;
    size_t left;
} hps_iso8583_reader_t;

static hps_inline uint16_t hps_iso8583_slot(const hps_iso8583_rule_t *r)
{
    return r->slot == 0u ? r->de : r->slot;
}

static hps_inline bool hps_iso8583_digits(const uint8_t *data, size_t n)
{
    size_t i;
    for (i = 0u; i < n; ++i)
        if (data[i] < '0' || data[i] > '9') return false;
    return true;
}

static hps_inline const uint8_t *hps_iso8583_take(hps_iso8583_reader_t *in, size_t n)
{
    const uint8_t *p = in->ptr;
    if (n > in->left) return NULL;
    in->ptr += n;
    in->left -= n;
    return p;
}

hps_status_t hps_iso8583_enter(const hps_iso8583_dto_t *dto);
hps_status_t hps_iso8583_leave(const hps_iso8583_dto_t *dto, hps_status_t status);
void hps_iso8583_reset(hps_iso8583_dto_t *dto);

bool hps_iso8583_valid_rule(const hps_iso8583_rule_t *r);
hps_status_t hps_iso8583_authenticate(const hps_iso8583_profile_t *p,
    hps_iso8583_msg_t *m, const hps_iso8583_mac_t *mac,
    const uint8_t *wire, size_t length, uint8_t *signature);

#endif /* HPS_ISO8583_INTERNAL_H */
