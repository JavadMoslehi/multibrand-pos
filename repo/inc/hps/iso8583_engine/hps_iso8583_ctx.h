#ifndef HPS_ISO8583_CTX_H
#define HPS_ISO8583_CTX_H

#include "hps/iso8583_engine/hps_iso8583_dto.h"
#include "hps/iso8583_engine/hps_iso8583_profile.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_iso8583_ctx_s {
    hps_iso8583_dto_t *dto;
    const hps_iso8583_profile_t *prf;
} hps_iso8583_ctx_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_CTX_H */
