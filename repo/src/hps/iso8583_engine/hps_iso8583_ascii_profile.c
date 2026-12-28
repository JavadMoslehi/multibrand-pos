#include "hps/iso8583_engine/hps_iso8583_ascii_profile.h"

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
