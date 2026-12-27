#ifndef ECD_TLV_H
#define ECD_TLV_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_stdint.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "app/ecd/ecd_tlv_limits.h"


#include "app/ecd/ecd_tlv_item.h"

#include "app/ecd/ecd_tlv_list.h"

/* Index borrowed values in a disposable, writable DE48 buffer. Parsing
 * overwrites headers, terminates each value and never retains the buffer
 * beyond the caller-owned index. Only use the index on success. */
typedef struct {
    const char *value;
    uint8_t tag;
    uint8_t length;
} ecd_tlv_ref_t;
typedef struct {
    ecd_tlv_ref_t data[ECD_TLV_MAX_ITEMS];
    size_t length;
} ecd_tlv_index_t;
bool ecd_tlv_index_build(ecd_tlv_index_t *index, char *field, size_t length);
const ecd_tlv_ref_t *ecd_tlv_lookup(const ecd_tlv_index_t *index, uint8_t tag);

void   ecd_tlv_init(ecd_tlv_list_t *list);
bool   ecd_tlv_add_str(ecd_tlv_list_t *list, uint8_t tag, const char *val);
/* One ECD item. Tag and length use two ASCII hex digits each.
 * The returned size excludes the terminating NUL. Zero indicates failure. */
size_t ecd_tlv_serialize_item(uint8_t tag, const char *value, size_t length,
                              char *out, size_t capacity);
size_t ecd_tlv_serialize(const ecd_tlv_list_t *HPS_RESTRICT list, char *HPS_RESTRICT out_str, size_t out_cap);
bool   ecd_tlv_parse(const char *HPS_RESTRICT tlv_str, size_t tlv_len, ecd_tlv_list_t *HPS_RESTRICT out_list);
const ecd_tlv_item_t *ecd_tlv_find(const ecd_tlv_list_t *list, uint8_t tag);
bool   ecd_tlv_extract_key_kcv(const char *HPS_RESTRICT tag_val, char out_key_hex[33], char out_kcv_hex[ECD_KCV_HEX_LEN + 1]);

#ifdef __cplusplus
}
#endif

#endif /* ECD_TLV_H */
