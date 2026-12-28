#ifndef HPS_ISO8583_FIELD_CODEC_H
#define HPS_ISO8583_FIELD_CODEC_H

#include "hps_iso8583_internal.h"

static hps_inline bool hps_iso8583_packed(const hps_iso8583_rule_t *r)
{
    return r->format == HPS_ISO_BCD || r->format == HPS_ISO_BCD_HEX || r->format == HPS_ISO_TRACK2;
}

static hps_inline bool hps_iso8583_left_pad(const hps_iso8583_rule_t *r)
{
    return r->pad == HPS_ISO_LEFT_ZERO || r->pad == HPS_ISO_LEFT_SPACE ||
           r->pad == HPS_ISO_LEFT_F;
}

static hps_inline uint8_t hps_iso8583_fill_symbol(const hps_iso8583_rule_t *r)
{
    if (r->pad == HPS_ISO_LEFT_F || r->pad == HPS_ISO_RIGHT_F) return 15u;
    if (r->pad == HPS_ISO_LEFT_SPACE || r->pad == HPS_ISO_RIGHT_SPACE) return ' ';
    if (hps_iso8583_packed(r) || r->format == HPS_ISO_BINARY) return 0u;
    return '0';
}

static hps_inline bool hps_iso8583_binary_length(const hps_iso8583_rule_t *r)
{
    return r->prefix == HPS_ISO_BINARY || r->prefix == HPS_ISO_U8 ||
           r->prefix == HPS_ISO_U16_BE;
}

bool hps_iso8583_field_content_valid(const hps_iso8583_rule_t *def, const uint8_t *data, size_t length);
size_t hps_iso8583_prefix_width(const hps_iso8583_rule_t *r);
void hps_iso8583_write_length(const hps_iso8583_rule_t *r, uint8_t *p, size_t n);
hps_status_t hps_iso8583_read_length(hps_iso8583_reader_t *in, const hps_iso8583_rule_t *r, size_t *n);
hps_status_t hps_iso8583_write_packed(uint8_t *p, const hps_iso8583_rule_t *r,
    const hps_iso8583_field_t *f, size_t symbols);
hps_status_t hps_iso8583_read_packed(const uint8_t *p, const hps_iso8583_rule_t *r,
                                 uint8_t *dst, size_t symbols);

hps_status_t hps_iso8583_write_field(hps_byte_buffer_t *out, const hps_iso8583_rule_t *r,
                                 const hps_iso8583_field_t *field);
hps_status_t hps_iso8583_read_field(hps_iso8583_reader_t *in, const hps_iso8583_rule_t *r,
                                hps_iso8583_dto_t *dto);

#endif /* HPS_ISO8583_FIELD_CODEC_H */
