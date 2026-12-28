#include "hps/base/hps_status.h"
#include "hps/net/hps_net_status.h"
#include "hps/iso8583_engine/hps_iso8583_rule.h"
#include "hps/ui/hps_rgb_color.h"

#define CHECK_TRAITS(prefix, count, error) do { \
    unsigned int i; \
    prefix##_t parsed; \
    if (prefix##_count() != (count) || prefix##_is_valid((prefix##_t)(count))) return (error); \
    for (i = 0u; i < (count); ++i) { \
        const char *label = prefix##_to_name((prefix##_t)i); \
        if (!prefix##_from_name(label, &parsed) || parsed != (prefix##_t)i) return (error); \
    } \
} while (0)

int main(void)
{
    hps_status_t status = HPS_OK;
    hps_net_status_t network_status = HPS_NET_OK;
    hps_iso8583_length_t length = HPS_ISO_FIXED;
    RgbColor rgb = RGB_COLOR_BLACK;

    if (!hps_status_from_name("HPS_ERR_BUSY", &status) || status != HPS_ERR_BUSY) {
        return 1;
    }
    if (hps_status_from_name("unrecognized", &status) || status != HPS_ERR_BUSY) {
        return 2;
    }
    if (!hps_net_status_from_i32(-5, &network_status) ||
        network_status != HPS_NET_ERR_TIMEOUT ||
        hps_net_status_is_valid((hps_net_status_t)-40)) {
        return 3;
    }
    if (!hps_iso8583_length_next(HPS_ISO_FIXED, &length) || length != HPS_ISO_L) {
        return 4;
    }
    if (!rgb_color_from_name("RGB_COLOR_AQUA", &rgb) || rgb != RGB_COLOR_CYAN) {
        return 5;
    }
    CHECK_TRAITS(hps_iso8583_format, 9u, 6);
    CHECK_TRAITS(hps_iso8583_length, 4u, 7);
    CHECK_TRAITS(hps_iso8583_unit, 2u, 8);
    CHECK_TRAITS(hps_iso8583_pad, 7u, 9);
    CHECK_TRAITS(hps_iso8583_presence, 3u, 10);
    CHECK_TRAITS(hps_iso8583_content, 13u, 11);
    return 0;
}
