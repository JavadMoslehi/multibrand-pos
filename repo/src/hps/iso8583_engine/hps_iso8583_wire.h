#ifndef HPS_ISO8583_WIRE_H
#define HPS_ISO8583_WIRE_H

#include "hps_iso8583_internal.h"

hps_status_t hps_iso8583_check_message(const hps_iso8583_ctx_t *ctx, hps_iso8583_msg_t *msg,
                                    bool packing);
hps_status_t hps_iso8583_encode(hps_byte_buffer_t *b, const hps_iso8583_ctx_t *ctx,
                            hps_iso8583_msg_t *msg);
hps_status_t hps_iso8583_decode(hps_iso8583_reader_t *in, const hps_iso8583_ctx_t *ctx,
                            hps_iso8583_msg_t *msg);

#endif /* HPS_ISO8583_WIRE_H */
