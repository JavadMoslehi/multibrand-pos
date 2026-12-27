#include "hps_iso_internal.h"
#include "hps/encoding/hps_bcd.h"
#include "hps/encoding/hps_hex.h"

static bool packed(const hps_iso8583_rule_t *r)
{
    return r->format == HPS_ISO_BCD || r->format == HPS_ISO_BCD_HEX || r->format == HPS_ISO_TRACK2;
}

static bool left_pad(const hps_iso8583_rule_t *r)
{
    return r->pad == HPS_ISO_LEFT_ZERO || r->pad == HPS_ISO_LEFT_SPACE ||
           r->pad == HPS_ISO_LEFT_F;
}

static uint8_t fill_symbol(const hps_iso8583_rule_t *r)
{
    if (r->pad == HPS_ISO_LEFT_F || r->pad == HPS_ISO_RIGHT_F) return 15u;
    if (r->pad == HPS_ISO_LEFT_SPACE || r->pad == HPS_ISO_RIGHT_SPACE) return ' ';
    if (packed(r) || r->format == HPS_ISO_BINARY) return 0u;
    return '0';
}

static bool content_valid(const hps_iso8583_rule_t *codec, const uint8_t *data, size_t length) {
    static const char track_special[] = ":;<=>?";
    size_t i;
    if (length == 0u || codec->content == HPS_ISO_C_ANY || codec->content == HPS_ISO_C_B)
        return true;
    if (codec->content == HPS_ISO_C_XN &&
        (length < 2u || (data[0] != 'C' && data[0] != 'D')))
        return false;

    for (i = codec->content == HPS_ISO_C_XN ? 1u : 0u; i < length; ++i) {
        const uint8_t c = data[i];
        const bool alpha = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        const bool digit = c >= '0' && c <= '9';
        const bool space = c == ' ';
        const bool special = c > ' ' && c <= '~' && !alpha && !digit;
        switch (codec->content) {
        case HPS_ISO_C_A:   if (!alpha && !space) return false; break;
        case HPS_ISO_C_N:
        case HPS_ISO_C_XN:  if (!digit) return false; break;
        case HPS_ISO_C_S:   if (!special) return false; break;
        case HPS_ISO_C_AN:  if (!alpha && !digit) return false; break;
        case HPS_ISO_C_AS:  if (!alpha && !special && !space) return false; break;
        case HPS_ISO_C_NS:  if (!digit && !special) return false; break;
        case HPS_ISO_C_ANS: if (!alpha && !digit && !special && !space) return false; break;
        case HPS_ISO_C_ANP: if (!alpha && !digit && !space) return false; break;
        case HPS_ISO_C_P:   if (!space) return false; break;
        case HPS_ISO_C_Z: {
            size_t j = 0u;
            while (track_special[j] && c != (uint8_t)track_special[j]) ++j;
            if (!digit && !track_special[j]) return false;
            break;
        }
        default: return false;
        }
    }
    return true;
}

static bool field_content_valid(const hps_iso8583_rule_t *def, const uint8_t *data, size_t length) {
    const hps_iso8583_rule_t *codec = def;
    uint8_t fill;

    /* Fixed-width padding remains in the DTO. Ignore it only for class validation. */
    if (content_valid(codec, data, length)) return true;
    if (def->length != HPS_ISO_FIXED || codec->pad == HPS_ISO_EXACT ||
        codec->content == HPS_ISO_C_XN) return false;

    fill = (packed(codec) ? (uint8_t)'0' : fill_symbol(codec));
    while (length != 0u) {
        if (left_pad(codec)) {
            if (*data != fill) break;
            ++data;
        } else if (data[length - 1u] != fill) {
            break;
        }
        --length;
    }
    return length != 0u && content_valid(codec, data, length);
}

static bool binary_length(const hps_iso8583_rule_t *r)
{
    return r->prefix == HPS_ISO_BINARY || r->prefix == HPS_ISO_U8 ||
           r->prefix == HPS_ISO_U16_BE;
}

static bool valid_rule(const hps_iso8583_rule_t *r)
{
    bool space = r->pad == HPS_ISO_LEFT_SPACE || r->pad == HPS_ISO_RIGHT_SPACE;
    bool hex_f = r->pad == HPS_ISO_LEFT_F || r->pad == HPS_ISO_RIGHT_F;
    if ((!binary_length(r) && r->prefix != HPS_ISO_ASCII && r->prefix != HPS_ISO_BCD) ||
        ((unsigned int)r->format > HPS_ISO_CUSTOM && r->format != HPS_ISO_BCD_HEX) ||
        (unsigned int)r->content > HPS_ISO_C_Z ||
        (r->content == HPS_ISO_C_B && r->format != HPS_ISO_BINARY &&
         r->format != HPS_ISO_CUSTOM) ||
        (packed(r) && r->content != HPS_ISO_C_ANY && r->content != HPS_ISO_C_N &&
         r->content != HPS_ISO_C_XN && r->content != HPS_ISO_C_Z) ||
        (r->format == HPS_ISO_DIGITS && r->content != HPS_ISO_C_ANY &&
         r->content != HPS_ISO_C_N) ||
        (unsigned int)r->pad > HPS_ISO_RIGHT_F ||
        (unsigned int)r->unit > HPS_ISO_OCTETS ||
        (unsigned int)r->presence > HPS_ISO_CONDITIONAL ||
        ((r->condition != NULL) != (r->presence == HPS_ISO_CONDITIONAL))) return false;
    if (!r->max_len || r->min_len > r->max_len) return false;
    if (r->length != HPS_ISO_L && r->length != HPS_ISO_LL &&
        r->length != HPS_ISO_LLL && r->length != HPS_ISO_FIXED) return false;
    if (r->length == HPS_ISO_FIXED || r->prefix == HPS_ISO_U16_BE) {
        /* Full uint16_t range. */
    } else if (r->prefix == HPS_ISO_U8) {
        if (r->max_len > 255u) return false;
    } else if (r->length == HPS_ISO_L) {
        if (r->max_len > 9u) return false;
    } else if (r->length == HPS_ISO_LL) {
        if (r->max_len > 99u) return false;
    } else if (r->length == HPS_ISO_LLL) {
        if (r->max_len > 999u) return false;
    }
    if (r->format == HPS_ISO_CUSTOM)
        return r->pad == HPS_ISO_EXACT && r->unit == HPS_ISO_OCTETS &&
               r->transform && r->transform->encode && r->transform->decode;
    if (r->transform || (space && r->format != HPS_ISO_ASCII) ||
        (hex_f && !packed(r))) return false;
    if (packed(r) && r->unit == HPS_ISO_OCTETS && r->max_len > UINT16_MAX / 2u)
        return false;
    if (packed(r) && r->length == HPS_ISO_FIXED && r->unit == HPS_ISO_SYMBOLS &&
        (r->max_len & 1u) && r->pad == HPS_ISO_EXACT) return false;
    return true;
}

hps_status_t hps_iso8583_profile_validate(const hps_iso8583_profile_t *p)
{
    uint8_t used[HPS_ISO8583_MAP_BYTES];
    size_t i;
    uint16_t last = 0u;
    if (!p || (p->count && !p->rules) || (p->header_len && !p->header))
        return HPS_ERR_NULL_ARG;
    if (p->maps < 1u || p->maps > 3u || p->count > HPS_ISO8583_FIELDS ||
        (p->bitmap_format != HPS_ISO_BINARY && p->bitmap_format != HPS_ISO_ASCII) ||
        (p->mti_format != HPS_ISO_ASCII && p->mti_format != HPS_ISO_BCD &&
         p->mti_format != HPS_ISO_U16_BE) ||
        (p->expected_mti && !iso_digits(p->expected_mti, 4u)) ||
        (p->frame_be16 && p->header_len > UINT16_MAX)) return HPS_ERR_INVALID_ARG;
    hps_memset(used, 0, sizeof(used));
    for (i = 0u; i < p->count; ++i) {
        const hps_iso8583_rule_t *r = &p->rules[i];
        size_t k = iso_slot(r);
        uint8_t bit;
        if (r->de <= last || r->de == 1u || r->de == 65u || r->de > 64u * p->maps ||
            k == 0u || k > HPS_ISO8583_FIELDS || !valid_rule(r))
            return HPS_ERR_INVALID_ARG;
        --k;
        bit = (uint8_t)(1u << (k % 8u));
        if ((used[k / 8u] & bit) != 0u) return HPS_ERR_INVALID_ARG;
        used[k / 8u] |= bit;
        last = r->de;
    }
    return HPS_OK;
}

static size_t prefix_width(const hps_iso8583_rule_t *r)
{
    if (r->length == HPS_ISO_FIXED) return 0u;
    if (r->prefix == HPS_ISO_ASCII) return (size_t)r->length;
    if (r->prefix == HPS_ISO_U8) return 1u;
    if (r->prefix == HPS_ISO_U16_BE) return 2u;
    return r->length == HPS_ISO_LLL ? 2u : 1u;
}

static void write_length(const hps_iso8583_rule_t *r, uint8_t *p, size_t n)
{
    size_t i = prefix_width(r);
    while (i != 0u) {
        --i;
        if (binary_length(r)) {
            p[i] = (uint8_t)(n & 255u);
            n >>= 8;
        } else if (r->prefix == HPS_ISO_BCD) {
            p[i] = hps_uint8_to_bcd((uint8_t)(n % 100u));
            n /= 100u;
        } else {
            p[i] = (uint8_t)('0' + n % 10u);
            n /= 10u;
        }
    }
}

static hps_status_t read_length(hps_iso_reader_t *in, const hps_iso8583_rule_t *r, size_t *n)
{
    size_t i;
    size_t width = prefix_width(r);
    const uint8_t *p = iso_take(in, width);
    if (!p) return HPS_ERR_UNDERFLOW;
    *n = width == 0u ? r->max_len : 0u;
    for (i = 0u; i < width; ++i) {
        if (binary_length(r)) *n = (*n << 8) | p[i];
        else if (r->prefix == HPS_ISO_BCD) {
            if (!hps_bcd_byte_is_valid(p[i])) return HPS_ERR_INVALID_ARG;
            *n = *n * 100u + hps_bcd_to_uint8(p[i]);
        } else {
            if (!iso_digits(p + i, 1u)) return HPS_ERR_INVALID_ARG;
            *n = *n * 10u + (size_t)(p[i] - '0');
        }
    }
    if (*n < r->min_len || *n > r->max_len) return HPS_ERR_OUT_OF_RANGE;
    return HPS_OK;
}

/* Transforms only see the bounded payload, never the prefix or adjacent DEs. */
static hps_status_t transform(hps_iso8583_transform_fn fn, const uint8_t *data,
    size_t length, uint8_t *target, size_t cap, size_t *written)
{
    hps_byte_buffer_t buf;
    hps_status_t st;
    buf.data = target;
    buf.capacity = cap;
    buf.length = 0u;
    st = fn(&buf, data, length);
    if (st != HPS_OK) return st;
    if (buf.data != target || buf.capacity != cap || buf.length > cap)
        return HPS_ERR_CORRUPT_STATE;
    *written = buf.length;
    return HPS_OK;
}

static hps_status_t write_packed(uint8_t *p, const hps_iso8583_rule_t *r,
    const hps_iso8583_field_t *f, size_t symbols)
{
    size_t i;
    size_t start = left_pad(r) ? symbols - f->len + (symbols & 1u) : 0u;
    uint8_t fill = fill_symbol(r);
    if ((symbols & 1u) && r->pad == HPS_ISO_EXACT) return HPS_ERR_EXACT_LEN;
    /* F is only an alignment nibble, never a decimal digit. */
    if (fill == 15u && symbols != f->len) return HPS_ERR_EXACT_LEN;
    hps_memset(p, (int)(fill * 17u), symbols / 2u + symbols % 2u);
    for (i = 0u; i < f->len; ++i) {
        size_t k = start + i;
        uint8_t *b = p + k / 2u;
        uint8_t v = f->value[i];
        if (v >= '0' && v <= '9') v = (uint8_t)(v - '0');
        else if (r->format == HPS_ISO_TRACK2 && (v == '=' || v == 'D' || v == 'd')) v = 13u;
        else if (r->content == HPS_ISO_C_Z && v >= ':' && v <= '?')
            v = (uint8_t)(v - ':' + 10);
        else if (r->format == HPS_ISO_BCD_HEX || r->content == HPS_ISO_C_XN) {
            if (hps_hex_to_nibble(v, &v) != HPS_OK) return HPS_ERR_INVALID_ARG;
        } else return HPS_ERR_INVALID_ARG;
        if (k & 1u) *b = (uint8_t)((*b & 240u) | v);
        else *b = (uint8_t)((*b & 15u) | ((unsigned int)v << 4));
    }
    return HPS_OK;
}

hps_status_t hps_iso_write_field(hps_byte_buffer_t *out, const hps_iso8583_rule_t *r,
                                 const hps_iso8583_field_t *f)
{
    size_t prefix = prefix_width(r);
    size_t room = out->capacity - out->length;
    size_t units = f->len;
    size_t bytes;
    size_t symbols;
    uint8_t *base = out->data + out->length;
    uint8_t *p;
    hps_status_t st;
    if (!field_content_valid(r, f->value, f->len)) return HPS_ERR_POLICY_VIOLATION;
    if (room < prefix) return HPS_ERR_OVERFLOW;
    room -= prefix;
    p = base + prefix;
    if (r->format == HPS_ISO_CUSTOM) {
        if (room > r->max_len) room = r->max_len;
        st = transform(r->transform->encode, f->value, f->len, p, room, &units);
        if (st != HPS_OK) return st;
    } else if (packed(r) && r->unit == HPS_ISO_OCTETS) {
        /* An octet count alone cannot preserve odd digit counts. */
        if (units & 1u) return HPS_ERR_EXACT_LEN;
        units /= 2u;
    }
    if (units < r->min_len || units > r->max_len) return HPS_ERR_OUT_OF_RANGE;
    if (r->length == HPS_ISO_FIXED && units != r->max_len) {
        if (r->pad == HPS_ISO_EXACT || r->content == HPS_ISO_C_XN)
            return HPS_ERR_EXACT_LEN;
        units = r->max_len;
    }
    symbols = units;
    if (packed(r) && r->unit == HPS_ISO_OCTETS) symbols *= 2u;
    bytes = packed(r) ? symbols / 2u + symbols % 2u : symbols;
    if (bytes > room) return HPS_ERR_OVERFLOW;
    if (packed(r)) {
        st = write_packed(p, r, f, symbols);
        if (st != HPS_OK) return st;
    } else if (r->format != HPS_ISO_CUSTOM) {
        if (r->format == HPS_ISO_DIGITS && !iso_digits(f->value, f->len))
            return HPS_ERR_INVALID_ARG;
        hps_memset(p, fill_symbol(r), bytes);
        hps_memcpy(p + (left_pad(r) ? bytes - f->len : 0u), f->value, f->len);
    }
    write_length(r, base, units);
    out->length += prefix + bytes;
    return HPS_OK;
}

static hps_status_t read_packed(const uint8_t *p, const hps_iso8583_rule_t *r,
                                 uint8_t *dst, size_t symbols)
{
    size_t i;
    size_t start = 0u;
    if (symbols & 1u) {
        uint8_t spare;
        if (r->pad == HPS_ISO_EXACT) return HPS_ERR_EXACT_LEN;
        start = left_pad(r) ? 1u : 0u;
        spare = (uint8_t)(start ? (unsigned int)p[0] >> 4 : p[symbols / 2u] & 15u);
        if (spare != fill_symbol(r)) return HPS_ERR_INVALID_ARG;
    }
    for (i = 0u; i < symbols; ++i) {
        size_t k = start + i;
        uint8_t b = p[k / 2u];
        uint8_t v = (uint8_t)((k & 1u) ? b & 15u : (unsigned int)b >> 4);
        if (v <= 9u) dst[i] = (uint8_t)('0' + v);
        else if (r->content == HPS_ISO_C_Z) dst[i] = (uint8_t)(':' + v - 10u);
        else if (r->format == HPS_ISO_BCD_HEX || r->content == HPS_ISO_C_XN)
            dst[i] = (uint8_t)('A' + v - 10u);
        else if (v == 13u && r->format == HPS_ISO_TRACK2) dst[i] = '=';
        else return HPS_ERR_INVALID_ARG;
    }
    return HPS_OK;
}

hps_status_t hps_iso_read_field(hps_iso_reader_t *in, const hps_iso8583_rule_t *r,
                                hps_iso8583_dto_t *dto)
{
    size_t n;
    size_t room = dto->storage.capacity - dto->storage.length;
    uint8_t *dst = dto->storage.data + dto->storage.length;
    hps_iso8583_field_t *f = &dto->field[iso_slot(r) - 1u];
    const uint8_t *p;
    hps_status_t st = read_length(in, r, &n);
    if (st != HPS_OK) return st;
    if (packed(r) && r->unit == HPS_ISO_OCTETS) n *= 2u;
    p = iso_take(in, packed(r) ? n / 2u + n % 2u : n);
    if (!p) return HPS_ERR_UNDERFLOW;
    if (r->format == HPS_ISO_CUSTOM) {
        if (room > UINT16_MAX) room = UINT16_MAX;
        st = transform(r->transform->decode, p, n, dst, room, &n);
    } else if (n > room) return HPS_ERR_OVERFLOW;
    else if (packed(r)) st = read_packed(p, r, dst, n);
    else {
        if (r->format == HPS_ISO_DIGITS && !iso_digits(p, n)) return HPS_ERR_INVALID_ARG;
        hps_memcpy(dst, p, n);
    }
    if (st != HPS_OK) return st;
    if (!field_content_valid(r, dst, n)) return HPS_ERR_POLICY_VIOLATION;
    f->value = dst;
    f->len = (uint16_t)n;
    dto->storage.length += n;
    return HPS_OK;
}
