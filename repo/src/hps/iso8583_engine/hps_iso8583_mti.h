#ifndef HPS_ISO8583_MTI_H
#define HPS_ISO8583_MTI_H

#include "hps_iso8583_internal.h"

hps_status_t hps_iso8583_write_mti(hps_byte_buffer_t *b, const hps_iso8583_profile_t *p,
                                  const hps_iso8583_msg_t *msg);
hps_status_t hps_iso8583_read_mti(hps_iso8583_reader_t *in, const hps_iso8583_profile_t *p,
                                 hps_iso8583_msg_t *msg);

#endif /* HPS_ISO8583_MTI_H */
