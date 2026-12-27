#include "hps/iso8583_msg/hps_iso_profiles.h"

#define ECD_DE(de_, lo_, hi_, len_, fmt_, pad_) \
    { de_, 0u, lo_, hi_, len_, HPS_ISO_BCD, fmt_, HPS_ISO_SYMBOLS, pad_, \
      HPS_ISO_OPTIONAL, NULL, NULL, \
      ((fmt_) == HPS_ISO_BCD ? HPS_ISO_C_N : \
       ((fmt_) == HPS_ISO_BINARY ? HPS_ISO_C_B : HPS_ISO_C_ANY)) }

#define ECD_LAYOUT(track_pad_) \
    ECD_DE(  2, 0,  19, HPS_ISO_LL, HPS_ISO_BCD, HPS_ISO_RIGHT_F), \
    ECD_DE(  3, 1,   6, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE(  4, 1,  12, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE(  5, 1,  12, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE(  6, 1,  12, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE(  7, 1,  10, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE(  9, 1,   8, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 10, 1,   8, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 11, 1,   6, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 12, 1,   6, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 13, 1,   4, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 14, 1,   4, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 22, 1,   3, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 24, 1,   3, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 25, 1,   2, HPS_ISO_FIXED, HPS_ISO_BCD, HPS_ISO_LEFT_ZERO), \
    ECD_DE( 35, 0,  37, HPS_ISO_LL, HPS_ISO_TRACK2, track_pad_), \
    ECD_DE( 37, 1,  12, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_RIGHT_SPACE), \
    ECD_DE( 38, 1,   6, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_RIGHT_SPACE), \
    ECD_DE( 39, 1,   2, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 41, 1,   8, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_RIGHT_SPACE), \
    ECD_DE( 42, 1,  15, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_RIGHT_SPACE), \
    ECD_DE( 44, 0,  99, HPS_ISO_LLL, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 48, 0, 999, HPS_ISO_LLL, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 49, 1,   3, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 50, 1,   3, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 51, 1,   3, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 52, 1,   8, HPS_ISO_FIXED, HPS_ISO_BINARY, HPS_ISO_EXACT), \
    ECD_DE( 54, 0, 120, HPS_ISO_LLL, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 55, 0, 999, HPS_ISO_LLL, HPS_ISO_BINARY, HPS_ISO_EXACT), \
    ECD_DE( 62, 0, 999, HPS_ISO_LLL, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 63, 0, 999, HPS_ISO_LLL, HPS_ISO_ASCII, HPS_ISO_EXACT), \
    ECD_DE( 64, 1,   8, HPS_ISO_FIXED, HPS_ISO_BINARY, HPS_ISO_EXACT), \
    ECD_DE(128, 1,   8, HPS_ISO_FIXED, HPS_ISO_BINARY, HPS_ISO_EXACT)
static const hps_iso8583_rule_t ecd[] = { ECD_LAYOUT(HPS_ISO_RIGHT_F) };
static const hps_iso8583_rule_t ecd_zero[] = { ECD_LAYOUT(HPS_ISO_RIGHT_ZERO) };

#define ECD_BODY(table_) \
    { table_, sizeof(table_) / sizeof(table_[0]), HPS_ISO_BCD, HPS_ISO_BINARY, \
      2u, NULL, NULL, 0u, false }
const hps_iso8583_profile_t hps_iso8583_ecd_request = ECD_BODY(ecd);
const hps_iso8583_profile_t hps_iso8583_ecd_response = ECD_BODY(ecd);
const hps_iso8583_profile_t hps_iso8583_ecd_response_zero = ECD_BODY(ecd_zero);

/* Synthetic switch. The same terminal identifier in slot 41 travels in DE 42. */
static const hps_iso8583_rule_t example[] = {
    { 3u, 0u, 1u, 6u, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_DIGITS,
      HPS_ISO_SYMBOLS, HPS_ISO_LEFT_ZERO, HPS_ISO_REQUIRED, NULL, NULL, HPS_ISO_C_ANY },
    { 4u, 0u, 1u, 12u, HPS_ISO_FIXED, HPS_ISO_ASCII, HPS_ISO_DIGITS,
      HPS_ISO_SYMBOLS, HPS_ISO_LEFT_ZERO, HPS_ISO_OPTIONAL, NULL, NULL, HPS_ISO_C_ANY },
    { 42u, 41u, 1u, 16u, HPS_ISO_LL, HPS_ISO_ASCII, HPS_ISO_ASCII,
      HPS_ISO_OCTETS, HPS_ISO_EXACT, HPS_ISO_REQUIRED, NULL, NULL, HPS_ISO_C_ANY }
};
const hps_iso8583_profile_t hps_iso8583_example_ascii = {
    example, sizeof(example) / sizeof(example[0]), HPS_ISO_ASCII, HPS_ISO_ASCII,
    1u, NULL, NULL, 0u, false
};
