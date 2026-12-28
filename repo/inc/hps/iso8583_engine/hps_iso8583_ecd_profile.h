#ifndef HPS_ISO8583_ECD_PROFILE_H
#define HPS_ISO8583_ECD_PROFILE_H

#include "hps/iso8583_engine/hps_iso8583_profile.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Message bodies only. Copy the descriptor to attach a header or constrain MTI.
 * ECD tables mirror the existing field layouts, not transaction authorization. */
extern const hps_iso8583_profile_t hps_iso8583_ecd_request;
extern const hps_iso8583_profile_t hps_iso8583_ecd_response;
extern const hps_iso8583_profile_t hps_iso8583_ecd_response_zero;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_ECD_PROFILE_H */
