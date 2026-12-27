#ifndef HPS_ISO_PROFILES_H
#define HPS_ISO_PROFILES_H
#include "hps/iso8583_msg/hps_iso8583.h"
#ifdef __cplusplus
extern "C" {
#endif

/* Message bodies only. Copy the descriptor to attach a header or constrain MTI.
 * ECD tables mirror the existing field layouts, not transaction authorization. */
extern const hps_iso8583_profile_t hps_iso8583_ecd_request;
extern const hps_iso8583_profile_t hps_iso8583_ecd_response;
extern const hps_iso8583_profile_t hps_iso8583_ecd_response_zero;
extern const hps_iso8583_profile_t hps_iso8583_example_ascii;

#ifdef __cplusplus
}
#endif
#endif
