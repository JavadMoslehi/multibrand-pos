#include "hps_iso8583_bitmap.h"
#include "hps/encoding/hps_hex.h"

hps_status_t hps_iso8583_write_bitmap(hps_byte_buffer_t *b, const hps_iso8583_profile_t *p,
                                  const hps_iso8583_msg_t *msg)
{
    char hex[2u * HPS_ISO8583_MAP_BYTES + 1u];
    hps_status_t st;
    if (p->bitmap_format == HPS_ISO_BINARY)
        return hps_byte_buffer_append(b, msg->bitmap, msg->bitmap_len);
    st = hps_hex_encode(msg->bitmap, msg->bitmap_len, hex, sizeof(hex));
    if (st != HPS_OK) return st;
    return hps_byte_buffer_append(b, (const uint8_t *)hex, 2u * msg->bitmap_len);
}

hps_status_t hps_iso8583_read_bitmap(hps_iso8583_reader_t *in, const hps_iso8583_profile_t *p,
                                 hps_iso8583_msg_t *msg)
{
    const uint8_t *v;
    size_t i;
    for (i = 0u; i < p->maps; ++i) {
        uint8_t *map = msg->bitmap + i * 8u;
        v = hps_iso8583_take(in, p->bitmap_format == HPS_ISO_BINARY ? 8u : 16u);
        if (!v) return HPS_ERR_UNDERFLOW;
        if (p->bitmap_format == HPS_ISO_BINARY) hps_memcpy(map, v, 8u);
        else if (hps_hex_decode((const char *)v, 16u, map, 8u) != HPS_OK)
            return HPS_ERR_INVALID_ARG;
        msg->bitmap_len += 8u;
        if (i == 2u || (map[0] & 128u) == 0u) return HPS_OK;
    }
    return HPS_ERR_UNSUPPORTED;
}
