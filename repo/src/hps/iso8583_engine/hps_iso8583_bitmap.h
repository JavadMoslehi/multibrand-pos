#ifndef HPS_ISO8583_BITMAP_H
#define HPS_ISO8583_BITMAP_H

#include "hps_iso8583_internal.h"

static hps_inline void hps_iso8583_mark(uint8_t *map, size_t de)
{
    size_t i = de - 1u;
    map[i / 8u] |= (uint8_t)(128u >> (i % 8u));
}

static hps_inline bool hps_iso8583_marked(const uint8_t *map, size_t de)
{
    size_t i = de - 1u;
    return (map[i / 8u] & (128u >> (i % 8u))) != 0u;
}

hps_status_t hps_iso8583_write_bitmap(hps_byte_buffer_t *b, const hps_iso8583_profile_t *p,
                                  const hps_iso8583_msg_t *msg);
hps_status_t hps_iso8583_read_bitmap(hps_iso8583_reader_t *in, const hps_iso8583_profile_t *p,
                                 hps_iso8583_msg_t *msg);

#endif /* HPS_ISO8583_BITMAP_H */
