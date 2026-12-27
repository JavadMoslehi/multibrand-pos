#ifndef HPS_ISO8583_MSG_H
#define HPS_ISO8583_MSG_H

#include "hps/memory/hps_byte_buffer.h"
#include "hps/memory/hps_mempool.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_ISO8583_FIELDS 192u
#define HPS_ISO8583_MAP_BYTES 24u

/* Slots 1..192 use index slot-1. A non-null value of length zero is present. */
typedef struct hps_iso8583_field_s {
    const uint8_t *value;
    uint16_t len;
} hps_iso8583_field_t;

/* A live DTO is non-copyable. Use the functions below, never edit its members.
 * Input and output bytes must be separate from the DTO and its block.
 * A private pool block owns all field bytes for the lifetime of the DTO. */
typedef struct hps_iso8583_dto_s {
    hps_iso8583_field_t field[HPS_ISO8583_FIELDS];
    uint8_t mti[4];
    hps_byte_buffer_t storage;
    hps_mempool_t *pool;
    hps_lock_t lock;
} hps_iso8583_dto_t;

typedef enum {
    HPS_ISO_ASCII, HPS_ISO_BCD, HPS_ISO_BINARY, HPS_ISO_TRACK2,
    HPS_ISO_DIGITS, HPS_ISO_CUSTOM, HPS_ISO_U8, HPS_ISO_U16_BE,
    HPS_ISO_BCD_HEX
} hps_iso8583_format_t;
typedef enum { HPS_ISO_FIXED = 0, HPS_ISO_L = 1, HPS_ISO_LL = 2, HPS_ISO_LLL = 3 } hps_iso8583_length_t;
typedef enum { HPS_ISO_SYMBOLS, HPS_ISO_OCTETS } hps_iso8583_unit_t;
typedef enum {
    HPS_ISO_EXACT, HPS_ISO_LEFT_ZERO, HPS_ISO_RIGHT_ZERO,
    HPS_ISO_LEFT_SPACE, HPS_ISO_RIGHT_SPACE, HPS_ISO_LEFT_F, HPS_ISO_RIGHT_F
} hps_iso8583_pad_t;
typedef enum {
    HPS_ISO_OPTIONAL, HPS_ISO_REQUIRED, HPS_ISO_CONDITIONAL
} hps_iso8583_presence_t;

/* Callbacks run inside the DTO lock. They must be reentrant, may not retain
 * arguments or call the locking DTO API. A true condition requires the field,
 * false forbids it. Inspect the complete snapshot via field[slot-1]. */
typedef bool (*hps_iso8583_condition_fn)(const hps_iso8583_field_t *fields,
                                         const uint8_t *mti);
typedef hps_status_t (*hps_iso8583_transform_fn)(hps_byte_buffer_t *out,
                                                 const uint8_t *input, size_t length);
typedef struct {
    hps_iso8583_transform_fn encode;
    hps_iso8583_transform_fn decode;
} hps_iso8583_transform_t;

/* Content constraints apply to the logical symbols, not to the prefix. */
typedef enum {
    HPS_ISO_C_ANY, HPS_ISO_C_A, HPS_ISO_C_N, HPS_ISO_C_XN, HPS_ISO_C_S,
    HPS_ISO_C_AN, HPS_ISO_C_AS, HPS_ISO_C_NS, HPS_ISO_C_ANS,
    HPS_ISO_C_ANP, HPS_ISO_C_B, HPS_ISO_C_P, HPS_ISO_C_Z
} hps_iso8583_content_t;

typedef struct hps_iso8583_rule_s {
    uint16_t de;             /* Wire number. 1 and 65 are extension flags. */
    uint16_t slot;           /* Raw DTO slot. Zero selects de. */
    uint16_t min_len;
    uint16_t max_len;        /* Fixed width or largest permitted prefix value. */
    hps_iso8583_length_t length;
    hps_iso8583_format_t prefix;
    hps_iso8583_format_t format;
    hps_iso8583_unit_t unit;
    hps_iso8583_pad_t pad;
    hps_iso8583_presence_t presence;
    hps_iso8583_condition_fn condition;
    const hps_iso8583_transform_t *transform;
    hps_iso8583_content_t content;
} hps_iso8583_rule_t;

typedef struct hps_iso8583_profile_s {
    const hps_iso8583_rule_t *rules; /* Strictly increasing wire numbers. */
    size_t count;
    hps_iso8583_format_t mti_format;
    hps_iso8583_format_t bitmap_format; /* Binary or ASCII hex. */
    uint8_t maps;                       /* Maximum number of maps, 1..3. */
    const uint8_t *expected_mti;        /* NULL or four ASCII digits. */
    const uint8_t *header;              /* Optional constant TPDU. */
    size_t header_len;
    bool frame_be16;                    /* Length excludes the two length bytes. */
} hps_iso8583_profile_t;

typedef struct hps_iso8583_ctx_s {
    hps_iso8583_dto_t *dto;
    const hps_iso8583_profile_t *prf;
} hps_iso8583_ctx_t;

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

/* Per-call wire metadata. No retained pointers into the packet. */
typedef struct hps_iso8583_msg_s {
    uint8_t mti[4];
    uint8_t bitmap[HPS_ISO8583_MAP_BYTES];
    size_t bitmap_len;
    size_t length;
    uint16_t failed_field; /* 0 for message errors. */
} hps_iso8583_msg_t;

/* Init and release require exclusive ownership. Initialize the pool before
 * starting workers. Use synchronized HPS locks for shared pools and DTOs. */
hps_status_t hps_iso8583_dto_init(hps_iso8583_dto_t *dto, hps_mempool_t *pool, hps_lock_t lock);
hps_status_t hps_iso8583_dto_release(hps_iso8583_dto_t *dto);
hps_status_t hps_iso8583_dto_clear(hps_iso8583_dto_t *dto);
hps_status_t hps_iso8583_dto_set_mti(hps_iso8583_dto_t *dto, const uint8_t mti[4]);
hps_status_t hps_iso8583_dto_get_mti(const hps_iso8583_dto_t *dto, uint8_t mti[4]);
hps_status_t hps_iso8583_dto_set(hps_iso8583_dto_t *dto, uint16_t slot,
                                  const uint8_t *bytes, size_t length);
hps_status_t hps_iso8583_dto_remove(hps_iso8583_dto_t *dto, uint16_t slot);
/* Missing returns HPS_ERR_OUT_OF_RANGE. Overflow reports the required size. */
hps_status_t hps_iso8583_dto_get(const hps_iso8583_dto_t *dto, uint16_t slot,
                                  uint8_t *out, size_t capacity, size_t *length);
hps_status_t hps_iso8583_profile_validate(const hps_iso8583_profile_t *profile);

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
hps_status_t hps_iso8583_dto_has(const hps_iso8583_dto_t *dto, uint16_t slot, bool *present);
size_t hps_iso8583_msg_pack(uint8_t *out, size_t capacity, const hps_iso8583_ctx_t *ctx);
size_t hps_iso8583_msg_unpack(const hps_iso8583_ctx_t *ctx, const uint8_t *input, size_t length);

#ifdef __cplusplus
}
#endif
#endif
