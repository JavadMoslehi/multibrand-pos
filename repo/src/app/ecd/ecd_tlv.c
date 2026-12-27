#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_tlv.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hps/encoding/hps_hex.h"

void ecd_tlv_init(ecd_tlv_list_t *list) {
    if (list) hps_zero_obj(*list);
}

bool ecd_tlv_add_str(ecd_tlv_list_t *list, uint8_t tag, const char *val) {
    ecd_tlv_item_t *it;
    if (!list || !val) return false;
    {
    const size_t vlen = hps_cstr_length(val);
    if (vlen > 255u || vlen >= ECD_TLV_MAX_VAL_LEN) return false;
    if (list->length >= ECD_TLV_MAX_ITEMS) return false;

    it = &list->data[list->length++];
    it->tag    = tag;
    it->length = (uint16_t)vlen;
    hps_memcpy(it->value, val, vlen);
    it->value[vlen] = '\0';
    return true;
    }
}

size_t ecd_tlv_serialize_item(uint8_t tag, const char *value, size_t length,
                              char *out, size_t capacity)
{
    uint8_t header[2];
    if (!value || !out || length > 255u || length >= ECD_TLV_MAX_VAL_LEN ||
        capacity < 4u + length + 1u) return 0u;
    header[0] = tag;
    header[1] = (uint8_t)length;
    if (hps_hex_encode(header, sizeof(header), out, capacity) != HPS_OK) return 0u;
    if (length) hps_memcpy(out + 4u, value, length);
    out[4u + length] = '\0';
    return 4u + length;
}

size_t ecd_tlv_serialize(const ecd_tlv_list_t *HPS_RESTRICT list, char *HPS_RESTRICT out_str, size_t out_cap) {
    size_t i, pos = 0u;
    if (!list || !out_str || out_cap == 0u || list->length > ECD_TLV_MAX_ITEMS) return 0u;
    out_str[0] = '\0';
    for (i = 0u; i < list->length; ++i) {
        const ecd_tlv_item_t *it = &list->data[i];
        const size_t n = ecd_tlv_serialize_item(it->tag, it->value, it->length,
                                                 out_str + pos, out_cap - pos);
        if (!n) {
            out_str[0] = '\0';
            return 0u;
        }
        pos += n;
    }
    return pos;
}

static bool read_header(const char *text, size_t remaining, uint8_t header[2])
{
    return remaining >= 4u &&
        hps_hex_decode(text, 4u, header, 2u) == HPS_OK &&
        (size_t)header[1] <= remaining - 4u;
}

bool ecd_tlv_index_build(ecd_tlv_index_t *index, char *field, size_t length)
{
    size_t pos = 0u;
    if (!index) return false;
    index->length = 0u;
    if (!field) return false;
    while (pos < length) {
        uint8_t header[2];
        ecd_tlv_ref_t *ref;
        if (index->length >= ECD_TLV_MAX_ITEMS ||
            !read_header(field + pos, length - pos, header)) {
            index->length = 0u;
            return false;
        }
        ref = &index->data[index->length++];
        ref->tag = header[0];
        ref->length = header[1];
        ref->value = field + pos;
        /* Reuse the four-byte header for a terminated value, even for
         * a last item ending exactly at the end of the buffer. */
        if (ref->length)
            hps_memmove(field + pos, field + pos + 4u, ref->length);
        field[pos + ref->length] = '\0';
        pos += 4u + ref->length;
    }
    return true;
}

const ecd_tlv_ref_t *ecd_tlv_lookup(const ecd_tlv_index_t *index, uint8_t tag)
{
    size_t i;
    if (!index || index->length > ECD_TLV_MAX_ITEMS) return NULL;
    for (i = 0u; i < index->length; ++i)
        if (index->data[i].tag == tag) return &index->data[i];
    return NULL;
}

bool ecd_tlv_parse(const char *HPS_RESTRICT tlv_str, size_t tlv_len, ecd_tlv_list_t *HPS_RESTRICT out_list) {
    size_t pos = 0u;
    if (!tlv_str || !out_list) return false;
    ecd_tlv_init(out_list);
    while (pos < tlv_len) {
        uint8_t header[2];
        ecd_tlv_item_t *it;
        if (out_list->length >= ECD_TLV_MAX_ITEMS ||
            !read_header(tlv_str + pos, tlv_len - pos, header)) return false;
        it = &out_list->data[out_list->length++];
#if ECD_TLV_MAX_VAL_LEN < 256
        if ((size_t)header[1] >= sizeof(it->value)) return false;
#endif
        it->tag = header[0];
        it->length = header[1];
        if (it->length) hps_memcpy(it->value, tlv_str + pos + 4u, it->length);
        it->value[it->length] = '\0';
        pos += 4u + it->length;
    }
    return true;
}

const ecd_tlv_item_t *ecd_tlv_find(const ecd_tlv_list_t *list, uint8_t tag) {
    size_t i;
    if (!list) return NULL;

    for (i = 0u; i < list->length; ++i) {
        if (list->data[i].tag == tag) return &list->data[i];
    }
    return NULL;
}

bool ecd_tlv_extract_key_kcv(const char *HPS_RESTRICT tag_val, char out_key_hex[33], char out_kcv_hex[ECD_KCV_HEX_LEN + 1]) {
    if (!tag_val || !out_key_hex) return false;

    {
    const char *kcv_ptr = hps_cstr_find(tag_val, ",KCV:");
    const size_t key_len = kcv_ptr ? (size_t)(kcv_ptr - tag_val) : hps_cstr_length(tag_val);
    if (key_len < 16u || key_len > 32u) return false;

    hps_memcpy(out_key_hex, tag_val, key_len);
    out_key_hex[key_len] = '\0';

    if (out_kcv_hex) {
        out_kcv_hex[0] = '\0';
        if (kcv_ptr) {
            size_t klen;
            const char *p = kcv_ptr + 5;
            while (*p == ' ') p++;
            klen = hps_cstr_length(p);
            if (klen != 6u && klen != 16u && klen != ECD_KCV_HEX_LEN) return false;
            hps_memcpy(out_kcv_hex, p, klen);
            out_kcv_hex[klen] = '\0';
        }
    }
    return true;
    }
}
