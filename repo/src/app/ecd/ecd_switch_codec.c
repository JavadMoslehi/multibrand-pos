#include "build/venon_config.h"
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_switch_codec.h"
#include "app/log/debug.h"
#include "hps/string/cstr.h"

#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
#define ECD_COMPARE_ENGINES
#include "app/ecd/ecd_iso8583_profile.h"
#include "hps/iso8583/iso8583_engine.h"
#endif
#include "hps/container/hps_view.h"
#include "app/ecd/ecd_tlv.h"
#include "hps/encoding/hps_number_text.h"
#include "hps/encoding/hps_hex.h"

#include "hps/memory/hps_memory.h"

/* Iranian merchant titles in old ECD profiles can carry hex-wrapped locale
 * bytes. Only unwrap a valid localized payload, so plain names such as
 * "CAFE" or "1234" keep their original spelling. */
static bool ecd_has_multibyte_utf8(const uint8_t *text, size_t length)
{
    size_t i = 0u;
    bool localized = false;

    while (i < length) {
        uint8_t lead = text[i++];

        if (lead >= 0x20u && lead <= 0x7Eu) {
            continue;
        }
        if (lead < 0xC2u || lead > 0xF4u) return false;
        {
            size_t remaining = lead < 0xE0u ? 1u : (lead < 0xF0u ? 2u : 3u);
            if (remaining > length - i) return false;
            /* Exclude overlong sequences, surrogates and values above U+10FFFF. */
            if ((lead == 0xE0u && text[i] < 0xA0u) ||
                (lead == 0xEDu && text[i] >= 0xA0u) ||
                (lead == 0xF0u && text[i] < 0x90u) ||
                (lead == 0xF4u && text[i] >= 0x90u)) return false;
            while (remaining > 0u) {
                if ((text[i++] & 0xC0u) != 0x80u) return false;
                --remaining;
            }
            localized = true;
        }
    }
    return localized;
}

static uint16_t ecd_iran_system_codepoint(uint8_t byte)
{
    /* Presentation forms collapse to the same letter. The display shapes
     * those letters after the protocol conversion. */
    static const uint16_t lower[] = {
        0x06F0u, 0x06F1u, 0x06F2u, 0x06F3u, 0x06F4u, 0x06F5u, 0x06F6u, 0x06F7u,
        0x06F8u, 0x06F9u, 0x060Cu, 0x002Du, 0x061Fu, 0x0622u, 0x0626u, 0x0621u,
        0x0627u, 0x0627u, 0x0628u, 0x0628u, 0x067Eu, 0x067Eu, 0x062Au, 0x062Au,
        0x062Bu, 0x062Bu, 0x062Cu, 0x062Cu, 0x0686u, 0x0686u, 0x062Du, 0x062Du,
        0x062Eu, 0x062Eu, 0x062Fu, 0x0630u, 0x0631u, 0x0632u, 0x0698u, 0x0633u,
        0x0633u, 0x0634u, 0x0634u, 0x0635u, 0x0635u, 0x0636u, 0x0636u, 0x0637u
    };
    static const uint16_t upper[] = {
        0x0638u, 0x0639u, 0x0639u, 0x0639u, 0x0639u, 0x063Au, 0x063Au, 0x063Au,
        0x063Au, 0x0641u, 0x0641u, 0x0642u, 0x0642u, 0x06A9u, 0x06A9u, 0x06AFu,
        0x06AFu, 0x0644u, 0x0644u, 0x0644u, 0x0645u, 0x0645u, 0x0646u, 0x0646u,
        0x0648u, 0x0647u, 0x0647u, 0x0647u, 0x06CCu, 0x06CCu, 0x06CCu, 0x0020u
    };

    if (byte >= 0x20u && byte <= 0x7Eu) {
        return byte;
    }
    if (byte >= 0x80u && byte <= 0xAFu) {
        return lower[byte - 0x80u];
    }
    if (byte >= 0xE0u) {
        return upper[byte - 0xE0u];
    }
    return 0u;
}

bool ecd_merchant_name_to_utf8(const char *value, char *out, size_t capacity)
{
    hps_vec_storage(bytes, uint8_t, ECD_MERCHANT_NAME_LEN / 2u);
    size_t length;
    size_t i;
    const uint8_t *source = bytes;
    size_t used = 0u;
    bool localized = false;

    if (!value || !out || capacity == 0u) {
        return false;
    }
    length = hps_cstr_length(value);
    if (ecd_has_multibyte_utf8((const uint8_t *)value, length)) {
        if (length >= capacity) {
            return false;
        }
        hps_memcpy(out, value, length + 1u);
        return true;
    }
    if (!length) return false;
    if ((length % 2u) == 0u && length / 2u <= sizeof(bytes) &&
        hps_hex_decode(value, length, bytes, sizeof(bytes)) == HPS_OK) {
        length /= 2u;
    } else {
        source = (const uint8_t *)value;
    }
    if (source == bytes && ecd_has_multibyte_utf8(source, length)) {
        if (length >= capacity) {
            return false;
        }
        hps_memcpy(out, source, length);
        out[length] = '\0';
        return true;
    }

    /* A numeric name may also look like hex-encoded Persian digits. */
    if (source == bytes) {
        for (i = 0u; i < length * 2u; ++i)
            if (value[i] < '0' || value[i] > '9') break;
        if (i == length * 2u) return false;
    }
    for (i = 0u; i < length; ++i) {
        uint16_t cp = ecd_iran_system_codepoint(source[i]);
        size_t width = cp >= 0x80u ? 2u : 1u;

        if (cp == 0u || width >= capacity - used) {
            return false;
        }
        if (width == 2u) {
            out[used++] = (char)(0xC0u | (cp >> 6));
            out[used++] = (char)(0x80u | (cp & 0x3Fu));
            localized = true;
        } else {
            out[used++] = (char)cp;
        }
    }
    out[used] = '\0';
    return localized;
}

enum { ECD_LENGTH_BYTES = 2, ECD_TPDU_BYTES = 5, ECD_MAC_BYTES = 8, ECD_MAC_FIELD = 64 };

typedef struct {
    txn_op_type_t op;
    hps_cstr_field(mti, 4);
    hps_cstr_field(proc, 6);
    hps_cstr_field(func, 3);
} ecd_op_meta_t;

HPS_STATIC_ASSERT(venon_inquiry_code_width, sizeof(VENON_INQUIRY_CODE) == 7u);

static const ecd_op_meta_t ECD_OP_TABLE[] = {
    { TXN_OP_GET_TERMINAL_INFO, "0800", "990000", "995" },
    { TXN_OP_GET_TERMINAL_KEYS, "0800", "990000", "996" },
    { TXN_OP_VENON_REGISTER,   "0100", "100110", "108" },
    { TXN_OP_VENON_INQUIRY,    "0100", VENON_INQUIRY_CODE, "108" },
    { TXN_OP_VENON_PURCHASE,   "0200", "100112", "282" },
    { TXN_OP_VENON_CONFIRM,    "0220", "100112", "215" },
    { TXN_OP_VENON_REVERSAL,   "0420", "100112", "400" },
    { TXN_OP_BALANCE_INQUIRY,   "0100", "310000", "108" },
    { TXN_OP_PURCHASE,          "0200", "000000", "200" },
    { TXN_OP_PURCHASE_CONFIRM,  "0220", "000000", "215" },
    { TXN_OP_PURCHASE_REVERSAL, "0420", "000000", "400" },
    { TXN_OP_TOPUP,             "0200", "500000", "284" },
    { TXN_OP_TOPUP_CONFIRM,     "0220", "500000", "215" },
    { TXN_OP_TOPUP_REVERSAL,    "0420", "500000", "400" },
    { TXN_OP_VOUCHER,           "0200", "500000", "282" },
    { TXN_OP_VOUCHER_CONFIRM,   "0220", "500000", "215" },
    { TXN_OP_VOUCHER_REVERSAL,  "0420", "500000", "400" },
    { TXN_OP_BILL,              "0200", "500000", "280" },
    { TXN_OP_BILL_CONFIRM,      "0220", "500000", "215" },
    { TXN_OP_BILL_REVERSAL,     "0420", "500000", "400" }
};

bool ecd_switch_get_op_codes(txn_op_type_t op,
                             char out_req_mti[5],
                             char out_proc_code[7],
                             char out_func_code[4]) {
    size_t i;
    for (i = 0u; i < HPS_ARR_LEN(ECD_OP_TABLE); ++i) {
        if (ECD_OP_TABLE[i].op == op) {
            if (out_req_mti)   hps_memcpy(out_req_mti,   ECD_OP_TABLE[i].mti,  5u);
            if (out_proc_code) hps_memcpy(out_proc_code, ECD_OP_TABLE[i].proc, 7u);
            if (out_func_code) hps_memcpy(out_func_code, ECD_OP_TABLE[i].func, 4u);
            return true;
        }
    }
    return false;
}

static void left_pad_str(const char *src, char pad_ch, size_t width, char *dst, size_t dst_cap) {
    if (dst_cap <= width) return;
    {
    const size_t slen = src ? hps_cstr_length(src) : 0u;
    if (slen >= width) {
        hps_memcpy(dst, src + (slen - width), width);
    } else {
        const size_t pad = width - slen;
        hps_memset(dst, (unsigned char)pad_ch, pad);
        if (slen > 0u) hps_memcpy(dst + pad, src, slen);
    }
    dst[width] = '\0';
    }
}

static void build_tpdu(const char *nii_str, uint8_t out_tpdu[5]) {
    hps_cstr_field(nii4, 4);
    hps_vec_storage(nii_bin, uint8_t, 2) = { 0x01, 0x29 };
    left_pad_str((nii_str && nii_str[0]) ? nii_str : "129", '0', 4u, nii4, sizeof(nii4));
    (void)hps_hex_decode(nii4, 4u, nii_bin, 2u);
    out_tpdu[0] = 0x60;
    out_tpdu[1] = nii_bin[0];
    out_tpdu[2] = nii_bin[1];
    out_tpdu[3] = nii_bin[0];
    out_tpdu[4] = nii_bin[1];
}

static bool is_confirm_op(txn_op_type_t op) {
    return (op == TXN_OP_PURCHASE_CONFIRM || op == TXN_OP_VENON_CONFIRM ||
            op == TXN_OP_TOPUP_CONFIRM ||
            op == TXN_OP_VOUCHER_CONFIRM ||
            op == TXN_OP_BILL_CONFIRM);
}

static bool is_reversal_op(txn_op_type_t op) {
    return (op == TXN_OP_PURCHASE_REVERSAL || op == TXN_OP_VENON_REVERSAL ||
            op == TXN_OP_TOPUP_REVERSAL ||
            op == TXN_OP_VOUCHER_REVERSAL ||
            op == TXN_OP_BILL_REVERSAL);
}

static bool is_config_op(txn_op_type_t op) {
    return (op == TXN_OP_GET_TERMINAL_INFO || op == TXN_OP_GET_TERMINAL_KEYS);
}

static bool venon_op(txn_op_type_t op)
{
    return op == TXN_OP_VENON_REGISTER || op == TXN_OP_VENON_INQUIRY || op == TXN_OP_VENON_PURCHASE ||
           op == TXN_OP_VENON_CONFIRM || op == TXN_OP_VENON_REVERSAL;
}

/* Per-call storage. Only one of the two DTOs is live, even in Debug. */
typedef struct {
    hps_iso8583_dto_t dto;
    hps_mempool_t pool;
    uint8_t bytes[2048];
    unsigned short stack[1];
    unsigned char live[1];
} ecd_workspace_t;

typedef struct {
    union {
        ecd_workspace_t current;
#ifdef ECD_COMPARE_ENGINES
        iso8583_dto_t old;
#endif
    } data;
    bool legacy;
} ecd_packet_t;

static bool packet_open(ecd_packet_t *p, bool legacy)
{
    ecd_workspace_t *w = &p->data.current;
    hps_lock_t owner = hps_lock_single_owner();
    p->legacy = legacy;
    if (legacy) {
#ifdef ECD_COMPARE_ENGINES
        iso8583_init(&p->data.old);
        return true;
#else
        return false;
#endif
    }
    return hps_mempool_init_with_lock(&w->pool, w->bytes, w->stack, w->live,
               sizeof(w->bytes), 1u, owner) == HPS_OK &&
           hps_iso8583_dto_init(&w->dto, &w->pool, owner) == HPS_OK;
}

static bool packet_close(ecd_packet_t *p, bool ok)
{
    if (!p->legacy && hps_iso8583_dto_release(&p->data.current.dto) != HPS_OK)
        ok = false;
    hps_secure_zero(p, sizeof(*p));
    return ok;
}

static bool packet_set_mti(ecd_packet_t *p, const char *mti)
{
#ifdef ECD_COMPARE_ENGINES
    if (p->legacy) return iso8583_message_set_mti(&p->data.old, mti);
#endif
    return hps_iso8583_dto_set_mti(&p->data.current.dto, (const uint8_t *)mti) == HPS_OK;
}

static bool packet_mti(ecd_packet_t *p, char mti[5])
{
#ifdef ECD_COMPARE_ENGINES
    if (p->legacy) return iso8583_get_mti(&p->data.old, mti);
#endif
    mti[4] = '\0';
    return hps_iso8583_dto_get_mti(&p->data.current.dto, (uint8_t *)mti) == HPS_OK;
}

static bool packet_put(ecd_packet_t *p, uint16_t de, const uint8_t *v, uint16_t n)
{
#ifdef ECD_COMPARE_ENGINES
    if (p->legacy) return iso8583_put_bytes(&p->data.old, de, v, n);
#endif
    return hps_iso8583_dto_set(&p->data.current.dto, de, v, n) == HPS_OK;
}

static bool packet_put_text(ecd_packet_t *p, uint16_t de, const char *text)
{
    size_t n;
    if (!text) return false;
    n = hps_cstr_length(text);
    return n <= UINT16_MAX && packet_put(p, de, (const uint8_t *)text, (uint16_t)n);
}

static uint16_t packet_get_text(ecd_packet_t *p, uint16_t de, char *out, size_t cap)
{
    size_t n;
    if (!out || !cap) return 0u;
    out[0] = '\0';
#ifdef ECD_COMPARE_ENGINES
    if (p->legacy) return iso8583_get_str(&p->data.old, de, out, cap);
#endif
    if (hps_iso8583_dto_get(&p->data.current.dto, de, (uint8_t *)out, cap-1u, &n) != HPS_OK)
        return 0u;
    out[n] = '\0';
    return (uint16_t)n;
}

static bool packet_encode(ecd_packet_t *p, hps_byte_buffer_t *body,
                          hps_iso8583_mac_fn sign, void *user)
{
    hps_iso8583_ctx_t ctx;
    hps_iso8583_msg_t meta;
    hps_iso8583_mac_t mac;
    hps_status_t st;
#ifdef ECD_COMPARE_ENGINES
    if (p->legacy) {
        uint8_t tag[ECD_MAC_BYTES];
        bool ok;
        if (iso8583_message_pack(body, &p->data.old, &ecd_iso8583_request_profile) != HPS_OK)
            return false;
        if (!sign) return true;
        ok = body->length >= ECD_MAC_BYTES &&
            sign(body->data, body->length - ECD_MAC_BYTES, tag, user);
        if (ok) hps_memcpy(body->data + body->length - ECD_MAC_BYTES, tag, sizeof(tag));
        hps_secure_zero(tag, sizeof(tag));
        return ok;
    }
#endif
    ctx.dto = &p->data.current.dto;
    ctx.prf = &hps_iso8583_ecd_request;
    mac.de = ECD_MAC_FIELD;
    mac.sign = sign;
    mac.user = user;
    mac.verify = NULL;
    st = sign ? hps_iso8583_msg_pack_mac(body->data, body->capacity, &ctx, &meta, &mac)
              : hps_iso8583_msg_pack_ex(body->data, body->capacity, &ctx, &meta);
    if (st != HPS_OK) {
        LOG_ERR(LOG_MOD_ISO, "ECD encode status=%d DE=%u", (int)st, (unsigned)meta.failed_field);
        return false;
    }
    body->length = meta.length;
    return true;
}

static hps_status_t packet_decode(ecd_packet_t *p, const uint8_t *body, size_t n, bool zero)
{
    hps_iso8583_ctx_t ctx;
    hps_iso8583_msg_t meta;
#ifdef ECD_COMPARE_ENGINES
    if (p->legacy)
        return iso8583_message_unpack(&p->data.old, hps_bytes_view_make(body, n),
            zero ? &ecd_zero_pad_response_profile : &ecd_iso8583_response_profile);
#endif
    ctx.dto = &p->data.current.dto;
    ctx.prf = zero ? &hps_iso8583_ecd_response_zero : &hps_iso8583_ecd_response;
    return hps_iso8583_msg_unpack_ex(&ctx, body, n, &meta);
}

/* The registration request carries only tag 91. Keep the optional ID empty
 * in the application and substitute the reserved digits at the wire boundary. */
static bool put_venon_registration(ecd_packet_t *msg, const venon_registration_t *reg)
{
    static const char omitted[] = "1111111111";
    const char *code = reg->national_code;
    char identity[11u + 1u + 10u];
    char field[4u + sizeof(identity) + 1u];
    size_t length;
    bool ok;
    if (!venon_mobile_valid(reg->mobile)) return false;
    if (!code[0]) code = omitted;
    else if (!venon_national_code_valid(code)) return false;

    hps_memcpy(identity, reg->mobile, 11u);
    identity[11] = '|';
    hps_memcpy(identity + 12u, code, 10u);
    length = ecd_tlv_serialize_item(0x91u, identity, sizeof(identity), field, sizeof(field));
    ok = length == sizeof(field) - 1u &&
         packet_put(msg, 48, (const uint8_t *)field, (uint16_t)length);
    hps_secure_zero(identity, sizeof(identity));
    hps_secure_zero(field, sizeof(field));
    return ok;
}

/* Purchase and its follow-ups retain the existing market|credit format. */
static bool put_venon_field(ecd_packet_t *msg, const transaction_dto_t *dto)
{
    char field[2 + MAXIMUM_NUMBER_OF_AMOUNT + 1];
    char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
    if (dto->op == TXN_OP_VENON_REGISTER)
        return put_venon_registration(msg, &dto->venon_registration);
    if (dto->op == TXN_OP_VENON_INQUIRY) return true;
    if (!venon_paid_amount(&dto->venon, ecd_amount_cstr(&dto->amount), paid)) return false;
    field[0] = dto->venon.market;
    field[1] = '|';
    hps_memcpy(field + 2, dto->venon.credit, sizeof(dto->venon.credit));
    return packet_put_text(msg, 48, field);
}

/* Scan the complete ASCII-hex TLV stream without a large stack list.
 * Reject ambiguous offers and malformed trailing items before committing. */
static bool read_venon_offer(venon_t *offer, const char *field, size_t length)
{
    size_t pos = 0u, size = 0u, i;
    const char *value = NULL;
    hps_zero_obj(*offer);
    while (pos < length) {
        uint8_t header[2];
        if (length - pos < 4u ||
            hps_hex_decode(field + pos, 4u, header, sizeof(header)) != HPS_OK) return false;
        pos += 4u;
        if (header[1] > length - pos) return false;
        if (header[0] == 0x90u) {
            if (value) return false;
            value = field + pos;
            size = header[1];
        }
        pos += header[1];
    }
    if (!value || size < 3u || size > 2u + MAXIMUM_NUMBER_OF_AMOUNT ||
        value[1] != '|' || (value[0] != '1' && value[0] != '2')) return false;
    for (i = 2u; i < size; ++i) {
        if (value[i] < '0' || value[i] > '9') return false;
    }
    offer->market = value[0];
    hps_memcpy(offer->credit, value + 2, size - 2u);
    return true;
}

typedef struct {
    char *out;
    size_t remaining;
    bool ok;
} de48_writer_t;

static void append_de48(de48_writer_t *writer, uint8_t tag, const char *value)
{
    size_t n;
    if (!writer->ok) return;
    n = ecd_tlv_serialize_item(tag, value, hps_cstr_length(value),
                               writer->out, writer->remaining);
    writer->ok = n != 0u;
    writer->out += n;
    writer->remaining -= n;
}

static bool build_de48_tlv(const transaction_dto_t *HPS_RESTRICT dto, char *HPS_RESTRICT out_de48, size_t out_cap) {
    de48_writer_t writer;
    writer.out = out_de48;
    writer.remaining = out_cap;
    writer.ok = out_de48 != NULL && out_cap > 0u;

    {
    const char *conn = !ecd_conn_type_is_empty(&dto->conn_type) ? ecd_conn_type_cstr(&dto->conn_type) : "02";
    const char *lang = !ecd_lang_code_is_empty(&dto->lang_code) ? ecd_lang_code_cstr(&dto->lang_code) : "00";

    const bool rojeh_config = is_config_op(dto->op) && !ecd_nii_is_empty(&dto->nii) &&
                              hps_cstr_compare(ecd_nii_cstr(&dto->nii), "121") == 0;
    if (rojeh_config) {
        append_de48(&writer, 0x01, lang);
        append_de48(&writer, 0x40, conn);
    } else if (dto->op == TXN_OP_BILL || dto->op == TXN_OP_BILL_CONFIRM || dto->op == TXN_OP_BILL_REVERSAL) {
        /* ECD sample 280 uses 0D-byte decimal IDs. Preserve longer inputs. */
        const char *payment = ecd_pay_id_cstr(&dto->pay_id);
        const char *bill = ecd_bill_id_cstr(&dto->bill_id);
        hps_cstr_field(padded, 18);
        if (dto->op == TXN_OP_BILL && (!*payment || !*bill)) return false;
        if (*payment) {
            left_pad_str(payment, '0', 13u, padded, sizeof(padded));
            append_de48(&writer, 0x13, hps_cstr_length(payment) > 13u ? payment : padded);
        }
        append_de48(&writer, 0x40, conn);
        if (*bill) {
            left_pad_str(bill, '0', 13u, padded, sizeof(padded));
            append_de48(&writer, 0x12, hps_cstr_length(bill) > 13u ? bill : padded);
        }
        append_de48(&writer, 0x01, lang);
        append_de48(&writer, 0x08, !ecd_operator_code_is_empty(&dto->operator_code)
                                     ? ecd_operator_code_cstr(&dto->operator_code) : "0001");
    } else if (dto->op == TXN_OP_TOPUP || dto->op == TXN_OP_TOPUP_CONFIRM || dto->op == TXN_OP_TOPUP_REVERSAL) {
        append_de48(&writer, 0x40, conn);
        if (dto->op == TXN_OP_TOPUP && ecd_mobile_number_len(&dto->mobile_number) != 11u)
            return false;
        if (!ecd_mobile_number_is_empty(&dto->mobile_number)) {
            append_de48(&writer, 0x37, ecd_mobile_number_cstr(&dto->mobile_number));
        }
        append_de48(&writer, 0x01, lang);
        if (!ecd_operator_code_is_empty(&dto->operator_code)) {
            append_de48(&writer, 0x08, ecd_operator_code_cstr(&dto->operator_code));
        }
    } else if (dto->op == TXN_OP_VOUCHER || dto->op == TXN_OP_VOUCHER_CONFIRM || dto->op == TXN_OP_VOUCHER_REVERSAL) {
        append_de48(&writer, 0x40, conn);
        append_de48(&writer, 0x01, lang);
        if (!ecd_operator_code_is_empty(&dto->operator_code)) {
            append_de48(&writer, 0x08, ecd_operator_code_cstr(&dto->operator_code));
        }
    } else {
        append_de48(&writer, 0x40, conn);
        append_de48(&writer, 0x01, lang);
    }

    if (is_confirm_op(dto->op) && !ecd_orig_date_is_empty(&dto->orig_date_yyyymmdd)) {
        append_de48(&writer, 0x24, ecd_orig_date_cstr(&dto->orig_date_yyyymmdd));
    }
    if (!ecd_app_info_is_empty(&dto->app_info)) {
        append_de48(&writer, 0x43, ecd_app_info_cstr(&dto->app_info));
    }
    append_de48(&writer, 0x6D, "0");
    if (!ecd_ip_addr_is_empty(&dto->terminal_ip)) {
        append_de48(&writer, 0x35, ecd_ip_addr_cstr(&dto->terminal_ip));
    }
    if (rojeh_config) {
        append_de48(&writer, 0x6C, "0");
    }
    if (!ecd_device_info_is_empty(&dto->device_info)) {
        append_de48(&writer, 0x44, ecd_device_info_cstr(&dto->device_info));
    }
    if (!rojeh_config) {
        append_de48(&writer, 0x6C, "0");
    }

    return writer.ok && writer.remaining < out_cap;
    }
}

static bool build_request(ecd_packet_t *packet, const transaction_dto_t *HPS_RESTRICT dto,
                          hps_iso8583_mac_fn mac_fn, void *mac_ctx,
                          uint8_t *HPS_RESTRICT out_wire, size_t out_cap, size_t *HPS_RESTRICT out_len) {
    hps_byte_buffer_t body;
    bool ok;
    const size_t header_size = ECD_LENGTH_BYTES + ECD_TPDU_BYTES;
    if (!dto || !out_wire || !out_len || out_cap < header_size) {
        LOG_ERR(LOG_MOD_ECD, "Pack rejected: invalid buffer or capacity=%lu", (unsigned long)out_cap);
        return false;
    }
    if (venon_op(dto->op)) {
        const bool initial = dto->op == TXN_OP_VENON_REGISTER ||
                             dto->op == TXN_OP_VENON_INQUIRY || dto->op == TXN_OP_VENON_PURCHASE;
        if (!mac_fn || !dto->stan || dto->stan > ECD_STAN_MAX ||
            ecd_terminal_id_len(&dto->terminal_id) != ECD_TERMINAL_ID_LEN ||
            (dto->op != TXN_OP_VENON_REGISTER && !venon_total_valid(ecd_amount_cstr(&dto->amount))) ||
            (ecd_pan_is_empty(&dto->pan) && ecd_track2_is_empty(&dto->track2)) ||
            (initial && (!dto->has_pin_block || ecd_track2_is_empty(&dto->track2))) ||
            (dto->op == TXN_OP_VENON_CONFIRM && ecd_rrn_is_empty(&dto->rrn))) return false;
    }

    body.data = out_wire + header_size;
    body.capacity = out_cap - header_size;
    body.length = 0u;

    {
    hps_cstr_field(mti, 4);
    hps_cstr_field(proc, 6);
    hps_cstr_field(func, 3);
    if (!ecd_switch_get_op_codes(dto->op, mti, proc, func)) {
        LOG_WARN(LOG_MOD_ECD, "Pack rejected: operation=%d is unsupported", (int)dto->op);
        return false;
    }


    if (!packet_set_mti(packet, mti)) return false;

    ok = true;
    {
    hps_cstr_define(pan_local, 19);
    if (!ecd_pan_is_empty(&dto->pan)) {
        hps_cstr_copy_padded(pan_local, ecd_pan_cstr(&dto->pan), sizeof(pan_local) - 1u);
        pan_local[sizeof(pan_local) - 1u] = '\0';
    } else if (!ecd_track2_is_empty(&dto->track2)) {
        txndto_extract_pan_from_track2(ecd_track2_cstr(&dto->track2), pan_local, sizeof(pan_local));
    }

    if (venon_op(dto->op) && hps_cstr_length(pan_local) < 13u) ok = false;
    if (!is_config_op(dto->op) && pan_local[0]) {
        ok = ok && packet_put_text(packet, 2, pan_local);
    }
    hps_secure_zero(pan_local, sizeof(pan_local));

    ok = ok && packet_put_text(packet, 3, proc);

    if (!is_config_op(dto->op) && dto->op != TXN_OP_BALANCE_INQUIRY && dto->op != TXN_OP_VENON_REGISTER) {
        const char *amt = !ecd_amount_is_empty(&dto->amount) ? ecd_amount_cstr(&dto->amount) : "0";
        ok = ok && packet_put_text(packet, 4, amt);
    }

    {
    hps_cstr_field(stan_str, 6);
    ok = ok && hps_uint32_format_decimal(dto->stan % 1000000u, stan_str,
                                          sizeof(stan_str), 6u) == HPS_OK
            && packet_put_text(packet, 11, stan_str);
    ok = ok && packet_put_text(packet, 12, !ecd_local_time_is_empty(&dto->local_time) ? ecd_local_time_cstr(&dto->local_time) : "000000");
    ok = ok && packet_put_text(packet, 13, !ecd_local_date_is_empty(&dto->local_date) ? ecd_local_date_cstr(&dto->local_date) : "0101");

    {
    const char *nii_str = !ecd_nii_is_empty(&dto->nii) ? ecd_nii_cstr(&dto->nii) : "129";
    ok = ok && packet_put_text(packet, 22, !ecd_entry_mode_is_empty(&dto->entry_mode) ? ecd_entry_mode_cstr(&dto->entry_mode) : "021");
    ok = ok && packet_put_text(packet, 24, nii_str);
    ok = ok && packet_put_text(packet, 25, is_config_op(dto->op) ? "29" : "10");

    if (!is_config_op(dto->op) && !is_confirm_op(dto->op) && !is_reversal_op(dto->op)) {
        if (!ecd_track2_is_empty(&dto->track2)) {
            ok = ok && packet_put_text(packet, 35, ecd_track2_cstr(&dto->track2));
        }
    }

    if (is_confirm_op(dto->op) && !ecd_rrn_is_empty(&dto->rrn)) {
        ok = ok && packet_put_text(packet, 37, ecd_rrn_cstr(&dto->rrn));
    }

    if (is_config_op(dto->op) && (!dto->stan || dto->stan > ECD_STAN_MAX)) return false;
    if (dto->op == TXN_OP_GET_TERMINAL_INFO &&
        (dto->stan != 1u || !ecd_terminal_id_is_empty(&dto->terminal_id)) &&
        ecd_terminal_id_len(&dto->terminal_id) != ECD_TERMINAL_ID_LEN) {
        LOG_ERR(LOG_MOD_ECD, "0800/995 requires DE41 for an assigned terminal");
        return false;
    }
    if (dto->op == TXN_OP_GET_TERMINAL_KEYS && ecd_terminal_id_len(&dto->terminal_id) != ECD_TERMINAL_ID_LEN) {
        LOG_ERR(LOG_MOD_ECD, "0800/996 requires a valid terminal ID from 0810/995");
        return false;
    }
    if (!ecd_terminal_id_is_empty(&dto->terminal_id)) {
        ok = ok && packet_put_text(packet, 41, ecd_terminal_id_cstr(&dto->terminal_id));
    }

    if (venon_op(dto->op)) {
        ok = ok && put_venon_field(packet, dto);
    } else if (!ecd_raw_de48_is_empty(&dto->raw_de48)) {
        ok = ok && packet_put(packet, 48,
                                     (const uint8_t *)ecd_raw_de48_const_data(&dto->raw_de48),
                                     (uint16_t)ecd_raw_de48_len(&dto->raw_de48));
    } else {
        hps_cstr_field(de48_buf, 511);
        ok = ok && build_de48_tlv(dto, de48_buf, sizeof(de48_buf));
        ok = ok && packet_put_text(packet, 48, de48_buf);
    }

    if (!is_config_op(dto->op)) {
        ok = ok && packet_put_text(packet, 49, "364");
    }

    if (!is_config_op(dto->op) && !is_confirm_op(dto->op) && !is_reversal_op(dto->op)) {
        if (dto->has_pin_block) {
            ok = ok && packet_put(packet, 52, dto->pin_block.data, (uint16_t)ecd_pin_block_size());
        }
    }

    {
    hps_cstr_field(sn12, 12);
    const char *serial = ecd_serial_number_cstr(&dto->serial_number);
    size_t serial_len = ecd_serial_number_len(&dto->serial_number);
    if (hps_cstr_compare(nii_str, "121") != 0) {
        left_pad_str(serial, '0', 12u, sn12, sizeof(sn12));
        serial = sn12;
        serial_len = 12u;
    } else if (serial_len == 0u) {
        LOG_ERR(LOG_MOD_ECD, "ROJEH DE62 requires a terminal serial number");
        return false;
    }
    {
    const char *pcode = !ecd_pos_code_is_empty(&dto->pos_code) ? ecd_pos_code_cstr(&dto->pos_code) : "14";
    hps_cstr_field(de62_buf, 31);
    de62_buf[0] = pcode[0];
    de62_buf[1] = pcode[1] ? pcode[1] : '4';
    hps_memcpy(&de62_buf[2], func, 3u);
    hps_memcpy(&de62_buf[5], serial, serial_len);
    de62_buf[5u + serial_len] = '\0';
    ok = ok && packet_put_text(packet, 62, de62_buf);

    if (ok && mac_fn) {
        const hps_vec_storage(placeholder, uint8_t, ECD_MAC_BYTES) = { 0 };
        ok = packet_put(packet, ECD_MAC_FIELD, placeholder, sizeof(placeholder));
    }
    if (!ok || !packet_encode(packet, &body, mac_fn, mac_ctx) ||
        body.length > 0xFFFFu - ECD_TPDU_BYTES) return false;
    build_tpdu(nii_str, out_wire + ECD_LENGTH_BYTES);
    {
    const size_t payload_size = ECD_TPDU_BYTES + body.length;
    out_wire[0] = (uint8_t)(payload_size >> 8);
    out_wire[1] = (uint8_t)payload_size;
    *out_len = ECD_LENGTH_BYTES + payload_size;
    return true;
    }
    }
    }
    }
    }
    }
    }
}

static void ecd_read_key_tag(const ecd_tlv_index_t *list, uint8_t tag,
                             ecd_key_hex *key, ecd_kcv_hex *check, bool trace)
{
    const ecd_tlv_ref_t *item = ecd_tlv_lookup(list, tag);
    hps_cstr_define(key_text, 32);
    hps_cstr_define(kcv_text, ECD_KCV_HEX_LEN);

    if (!item) {
        if (trace) {
            LOG_DBG(LOG_MOD_ECD, "996 DE48 tag=%02X missing", (unsigned int)tag);
        }
        return;
    }
    if (!ecd_tlv_extract_key_kcv(item->value, key_text, kcv_text)) {
        if (trace) {
            LOG_DBG(LOG_MOD_ECD, "996 DE48 tag=%02X extraction failed value_bytes=%u",
                    (unsigned int)tag, (unsigned int)item->length);
        }
    } else {
        const hps_status key_status = ecd_key_hex_set(key, key_text);
        if (trace) {
            LOG_DBG(LOG_MOD_ECD, "996 DE48 tag=%02X value_bytes=%u key_chars=%u key_set_rc=%d",
                    (unsigned int)tag, (unsigned int)item->length,
                    (unsigned int)hps_cstr_length(key_text), (int)key_status);
        }
        (void)key_status;
        if (kcv_text[0]) {
            const hps_status kcv_status = ecd_kcv_hex_set(check, kcv_text);
            if (trace) {
                LOG_DBG(LOG_MOD_ECD, "996 DE48 tag=%02X kcv_chars=%u kcv_set_rc=%d",
                        (unsigned int)tag, (unsigned int)hps_cstr_length(kcv_text), (int)kcv_status);
            }
            (void)kcv_status;
        } else if (trace) {
            LOG_DBG(LOG_MOD_ECD, "996 DE48 tag=%02X missing KCV", (unsigned int)tag);
        }
    }
    hps_secure_zero(key_text, sizeof(key_text));
    hps_secure_zero(kcv_text, sizeof(kcv_text));
}

static bool parse_response(ecd_packet_t *packet, const uint8_t *HPS_RESTRICT in_wire, size_t in_len,
                            bool has_2byte_len,
                            transaction_dto_t *HPS_RESTRICT io_dto) {
    if (!in_wire || !io_dto) return false;

    if (has_2byte_len) {
        if (in_len < ECD_LENGTH_BYTES) return false;
        {
        const size_t declared = ((size_t)in_wire[0] << 8) | in_wire[1];
        if (declared != in_len - ECD_LENGTH_BYTES) {
            LOG_WARN(LOG_MOD_ECD, "Frame length mismatch: declared=%lu received=%lu",
                     (unsigned long)declared, (unsigned long)(in_len - ECD_LENGTH_BYTES));
            return false;
        }
        in_wire += ECD_LENGTH_BYTES;
        in_len -= ECD_LENGTH_BYTES;
        }
    }
    if (in_len < ECD_TPDU_BYTES) return false;

    {
    const hps_bytes_view body = hps_bytes_view_make(in_wire + ECD_TPDU_BYTES, in_len - ECD_TPDU_BYTES);
    hps_status_t status = packet_decode(packet, body.data, body.length, false);
    /* ECD may zero-pad odd DE35 on an 0110, 0210 or a declined 0200 echo. */
    const bool echo = body.length >= 2u && body.data[0] == 0x02u && body.data[1] == 0u;
    const bool financial_response = body.length >= 2u && body.data[0] == 0x02u && body.data[1] == 0x10u;
    const bool inquiry_response = (io_dto->op == TXN_OP_BALANCE_INQUIRY ||
        io_dto->op == TXN_OP_VENON_REGISTER || io_dto->op == TXN_OP_VENON_INQUIRY) &&
        body.length >= 2u && body.data[0] == 0x01u && body.data[1] == 0x10u;
    if (status != HPS_OK && (echo || financial_response || inquiry_response) && !is_config_op(io_dto->op)) {
        status = packet_decode(packet, body.data, body.length, true);
    }
    if (status != HPS_OK) {
        LOG_ERR(LOG_MOD_ISO, "ECD response unpack failed: status=%d bytes=%lu",
                (int)status, (unsigned long)body.length);
        return false;
    }

    {
    hps_cstr_field(tmp_str, 63);
    if (is_config_op(io_dto->op)) {
        hps_cstr_field(mti, 4);
        if (!packet_mti(packet, mti) || hps_cstr_compare(mti, "0810") != 0) {
            LOG_WARN(LOG_MOD_ECD, "Expected 0810 management response");
            return false;
        }
    }
    if (packet_get_text(packet, 11, tmp_str, sizeof(tmp_str)) != 6u) {
        LOG_WARN(LOG_MOD_ECD, "Response is missing a valid STAN");
        return false;
    }
    io_dto->stan = (uint32_t)hps_cstr_to_int(tmp_str);
    if (packet_get_text(packet, 39, tmp_str, sizeof(tmp_str)) != 2u ||
        tmp_str[0] < '0' || tmp_str[0] > '9' || tmp_str[1] < '0' || tmp_str[1] > '9') {
        LOG_WARN(LOG_MOD_ECD, "Response is missing a valid DE39");
        return false;
    }
    if (venon_op(io_dto->op)) {
        char proc[7], received[7], amount[13];
        const uint16_t amount_len = packet_get_text(packet, 4, amount, sizeof(amount));
        if (((io_dto->op == TXN_OP_VENON_INQUIRY || io_dto->op == TXN_OP_VENON_REGISTER) && !inquiry_response) ||
            (io_dto->op == TXN_OP_VENON_PURCHASE && !financial_response) ||
            !ecd_switch_get_op_codes(io_dto->op, NULL, proc, NULL) ||
            packet_get_text(packet, 3, received, sizeof(received)) != 6u ||
            hps_cstr_compare(proc, received) != 0 ||
            (amount_len && ecd_amount_set(&io_dto->amount, amount) != HPS_OK)) {
            return false;
        }
    }
    if ((io_dto->op == TXN_OP_BALANCE_INQUIRY && !inquiry_response) ||
        (echo && tmp_str[0] == '0' && tmp_str[1] == '0') ||
        ((io_dto->op == TXN_OP_PURCHASE || io_dto->op == TXN_OP_TOPUP) && !echo &&
         (body.data[0] != 0x02u || body.data[1] != 0x10u)) ||
        (is_confirm_op(io_dto->op) && (body.data[0] != 0x02u || body.data[1] != 0x30u)) ||
        (is_reversal_op(io_dto->op) && (body.data[0] != 0x04u || body.data[1] != 0x30u))) {
        return false;
    }
    ecd_response_code_set(&io_dto->response_code, tmp_str);
    if (packet_get_text(packet, 37, tmp_str, sizeof(tmp_str)) > 0) ecd_rrn_set(&io_dto->rrn, tmp_str);
    if (packet_get_text(packet, 38, tmp_str, sizeof(tmp_str)) > 0) ecd_auth_code_set(&io_dto->auth_code, tmp_str);
    if (packet_get_text(packet, 41, tmp_str, sizeof(tmp_str)) > 0) ecd_terminal_id_set(&io_dto->terminal_id, tmp_str);
    if (packet_get_text(packet, 42, tmp_str, sizeof(tmp_str)) > 0) ecd_merchant_id_set(&io_dto->merchant_id, tmp_str);

    {
    hps_cstr_field(de54_str, 127);
    const uint16_t n54 = packet_get_text(packet, 54, de54_str, sizeof(de54_str));
    if (io_dto->op == TXN_OP_BALANCE_INQUIRY) {
        /* DE4 may be zero on 0110. DE54 entries carry their own amount type. */
        size_t offset;
        for (offset = 0u; offset + 20u <= n54; offset += 20u) {
            const char *entry = de54_str + offset;
            if (entry[2] != '0') continue;
            if (entry[3] == '2')
                ecd_balance_set_n(&io_dto->avail_balance, entry + 8, 12u);
            else if (entry[3] == '1')
                ecd_balance_set_n(&io_dto->ledger_balance, entry + 8, 12u);
        }
    } else if (n54 >= 20u) {
        ecd_balance_set_n(&io_dto->avail_balance, &de54_str[8], 12u);
        if (n54 >= 40u)
            ecd_balance_set_n(&io_dto->ledger_balance, &de54_str[28], 12u);
    }

    {
    hps_cstr_field(de48_str, 1023);
    const uint16_t n48 = packet_get_text(packet, 48, de48_str, sizeof(de48_str));
    if (venon_op(io_dto->op)) {
        bool valid = true;
        hps_zero_obj(io_dto->venon);
        if (hps_cstr_compare(ecd_response_code_cstr(&io_dto->response_code), "00") == 0) {
            if (io_dto->op == TXN_OP_VENON_INQUIRY)
                valid = read_venon_offer(&io_dto->venon, de48_str, n48);
            if (io_dto->op == TXN_OP_VENON_PURCHASE) {
                const char *rrn = ecd_rrn_cstr(&io_dto->rrn);
                while (*rrn == ' ') ++rrn;
                valid = *rrn != 0;
            }
        }
        hps_secure_zero(de48_str, sizeof(de48_str));
        return valid;
    }
    {
    const bool trace_keys = io_dto->op == TXN_OP_GET_TERMINAL_KEYS;
    if (trace_keys) {
        LOG_DBG(LOG_MOD_ECD, "996 DE48 bytes=%u", (unsigned int)n48);
    }
    if (n48 > 0) {
        ecd_tlv_index_t tlv;
        const size_t store_n = (n48 <= ecd_raw_de48_capacity()) ? (size_t)n48 : ecd_raw_de48_capacity();
        ecd_raw_de48_set(&io_dto->raw_de48, de48_str, store_n);


        {
        const bool parsed = ecd_tlv_index_build(&tlv, de48_str, n48);
        if (trace_keys) {
            LOG_DBG(LOG_MOD_ECD, "996 DE48 TLV parsed=%d items=%u", (int)parsed, (unsigned int)tlv.length);
        }
        if (parsed) {
            const ecd_tlv_ref_t *it = NULL;
            ecd_read_key_tag(&tlv, 0x45u, &io_dto->out_mac_key_hex, &io_dto->out_mac_kcv_hex, trace_keys);
            ecd_read_key_tag(&tlv, 0x46u, &io_dto->out_pin_key_hex, &io_dto->out_pin_kcv_hex, trace_keys);
            ecd_read_key_tag(&tlv, 0x47u, &io_dto->out_data_key_hex, &io_dto->out_data_kcv_hex, trace_keys);

            if ((it = ecd_tlv_lookup(&tlv, 0x50)) != NULL) ecd_merchant_name_set(&io_dto->out_merchant_name, it->value);
            if ((it = ecd_tlv_lookup(&tlv, 0x59)) != NULL) ecd_merchant_phone_set(&io_dto->out_merchant_phone, it->value);
            if ((it = ecd_tlv_lookup(&tlv, 0x60)) != NULL) ecd_postal_code_set(&io_dto->out_postal_code, it->value);
            if ((it = ecd_tlv_lookup(&tlv, 0x55)) != NULL) ecd_ip_addr_set(&io_dto->out_switch_ip, it->value);
            if ((it = ecd_tlv_lookup(&tlv, 0x56)) != NULL) ecd_switch_port_set(&io_dto->out_switch_port, it->value);
            if ((it = ecd_tlv_lookup(&tlv, 0x70)) != NULL) ecd_voucher_code_set(&io_dto->out_voucher_serial, it->value);
            if ((it = ecd_tlv_lookup(&tlv, 0x71)) != NULL) ecd_voucher_code_set(&io_dto->out_voucher_pin, it->value);
        }
        }
    }

    hps_secure_zero(de48_str, sizeof(de48_str));
    return true;
    }
    }
    }
    }
    }
}

bool ecd_pack_selected(bool legacy, const transaction_dto_t *dto,
    hps_iso8583_mac_fn sign, void *user, uint8_t *wire, size_t cap, size_t *written)
{
    ecd_packet_t packet;
    bool ok;
    if (!written) return false;
    *written = 0u;
    if (!dto || !wire || !packet_open(&packet, legacy)) return false;
    ok = build_request(&packet, dto, sign, user, wire, cap, written);
    if (!packet_close(&packet, ok)) {
        hps_secure_zero(wire, cap);
        *written = 0u;
        return false;
    }
    return true;
}

bool ecd_unpack_selected(bool legacy, const uint8_t *wire, size_t length,
    bool framed, transaction_dto_t *dto)
{
    ecd_packet_t packet;
    bool ok;
    if (!wire || !dto || !packet_open(&packet, legacy)) return false;
    ok = parse_response(&packet, wire, length, framed, dto);
    return packet_close(&packet, ok);
}

bool ecd_switch_pack_wire(const transaction_dto_t *HPS_RESTRICT dto,
    hps_iso8583_mac_fn sign, void *user, uint8_t *HPS_RESTRICT wire,
    size_t cap, size_t *HPS_RESTRICT written)
{
    return ecd_pack_selected(false, dto, sign, user, wire, cap, written);
}

bool ecd_switch_unpack_wire(const uint8_t *HPS_RESTRICT wire, size_t length,
    bool framed, transaction_dto_t *HPS_RESTRICT dto)
{
    return ecd_unpack_selected(false, wire, length, framed, dto);
}

#ifndef RELEASE
bool ecd_trace_fields(bool legacy, const uint8_t *body, size_t length,
    char stan[7], char response[3], bool *has_tid)
{
    ecd_packet_t packet;
    bool ok;
    char tid[9];
    if (!body || !stan || !response || !has_tid || !packet_open(&packet, legacy)) return false;
    ok = packet_decode(&packet, body, length, false) == HPS_OK;
    if (ok) {
        (void)packet_get_text(&packet, 11u, stan, 7u);
        (void)packet_get_text(&packet, 39u, response, 3u);
        *has_tid = packet_get_text(&packet, 41u, tid, sizeof(tid)) != 0u;
        hps_secure_zero(tid, sizeof(tid));
    }
    return packet_close(&packet, ok);
}
#endif
