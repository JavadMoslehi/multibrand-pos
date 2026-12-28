#ifndef HPS_ISO8583_ENGINE_H
#define HPS_ISO8583_ENGINE_H

#include "hps/iso8583_engine/hps_iso8583_ctx.h"
#include "hps/iso8583_engine/hps_iso8583_msg.h"
#include "hps/iso8583_engine/hps_iso8583_mac.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Buffers, metadata and DTO storage must be disjoint. Pack never changes the
 * DTO. Decode exactly one message. Failed decode after locking clears the DTO.
 * On encode failure after locking all capacity bytes are wiped.
 * Discard output on error. Short forms return zero on failure. */
hps_status_t hps_iso8583_msg_pack_ex(uint8_t *out, size_t capacity,
    const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg);
hps_status_t hps_iso8583_msg_unpack_ex(const hps_iso8583_ctx_t *ctx,
    const uint8_t *input, size_t length, hps_iso8583_msg_t *msg);
/* MAC variants require an explicit final MAC rule and a present 8-byte
 * placeholder on TX. The original DTO is never patched. */
hps_status_t hps_iso8583_msg_pack_mac(uint8_t *out, size_t capacity,
    const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg, const hps_iso8583_mac_t *mac);
hps_status_t hps_iso8583_msg_unpack_mac(const hps_iso8583_ctx_t *ctx,
    const uint8_t *input, size_t length, hps_iso8583_msg_t *msg, const hps_iso8583_mac_t *mac);
hps_status_t hps_iso8583_msg_append(hps_byte_buffer_t *out, const hps_iso8583_ctx_t *ctx,
    hps_iso8583_msg_t *msg);
size_t hps_iso8583_msg_pack(uint8_t *out, size_t capacity, const hps_iso8583_ctx_t *ctx);
size_t hps_iso8583_msg_unpack(const hps_iso8583_ctx_t *ctx, const uint8_t *input, size_t length);

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_ENGINE_H */
