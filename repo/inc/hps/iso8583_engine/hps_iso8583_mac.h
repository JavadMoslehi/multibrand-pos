#ifndef HPS_ISO8583_MAC_H
#define HPS_ISO8583_MAC_H

#include "hps/base/hps_bool_type.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A final fixed 8-byte binary MAC is supplied by the device provider.
 * Coverage begins at MTI and ends immediately before the final field. */
typedef bool (*hps_iso8583_mac_fn)(const uint8_t *, size_t, uint8_t [8], void *);
typedef bool (*hps_iso8583_verify_fn)(const uint8_t *, size_t, const uint8_t [8], void *);
typedef struct {
    uint16_t de;
    hps_iso8583_mac_fn sign;
    hps_iso8583_verify_fn verify;
    void *user;
} hps_iso8583_mac_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_MAC_H */
