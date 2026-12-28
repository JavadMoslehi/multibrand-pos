#ifndef ECD_SWITCH_CODEC_H
#define ECD_SWITCH_CODEC_H

#include "app/ecd/ecd_transaction_dto.h"
#include "hps/iso8583_engine/hps_iso8583_mac.h"

#ifdef __cplusplus
extern "C" {
#endif

bool ecd_switch_pack_wire(const transaction_dto_t *HPS_RESTRICT dto,
                          hps_iso8583_mac_fn mac_fn, void *mac_ctx,
                          uint8_t *HPS_RESTRICT out_wire, size_t out_cap, size_t *HPS_RESTRICT out_len);

bool ecd_switch_unpack_wire(const uint8_t *HPS_RESTRICT in_wire, size_t in_len,
                            bool has_2byte_len,
                            transaction_dto_t *HPS_RESTRICT io_dto);

#ifndef RELEASE
bool ecd_trace_fields(const uint8_t *body, size_t length,
    char stan[7], char response[3], bool *has_tid);
#endif

bool ecd_switch_get_op_codes(txn_op_type_t op,
                             char out_req_mti[5],
                             char out_proc_code[7],
                             char out_func_code[4]);

#ifdef __cplusplus
}
#endif

#endif /* ECD_SWITCH_CODEC_H */
