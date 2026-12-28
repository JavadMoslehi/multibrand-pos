#include "hps_iso8583_internal.h"

hps_status_t hps_iso8583_enter(const hps_iso8583_dto_t *dto)
{
    if (!dto) return HPS_ERR_NULL_ARG;
    if (!dto->pool) return HPS_ERR_INVALID_STATE;
    return hps_lock_acquire(&dto->lock);
}

hps_status_t hps_iso8583_leave(const hps_iso8583_dto_t *dto, hps_status_t status)
{
    return hps_lock_release(&dto->lock) == HPS_OK ? status : HPS_ERR_FAULTED;
}

static void reset_fields(hps_iso8583_dto_t *dto)
{
    size_t i;
    dto->storage.length = 0u;
    hps_memset(dto->mti, 0, sizeof(dto->mti));
    for (i = 0u; i < HPS_ISO8583_FIELDS; ++i) {
        dto->field[i].value = NULL;
        dto->field[i].len = 0u;
    }
}

void hps_iso8583_reset(hps_iso8583_dto_t *dto)
{
    hps_secure_zero(dto->storage.data, dto->storage.capacity);
    reset_fields(dto);
}

hps_status_t hps_iso8583_dto_init(hps_iso8583_dto_t *dto, hps_mempool_t *pool, hps_lock_t lock)
{
    uint8_t *block;
    hps_status_t st;
    if (!dto || !pool) return HPS_ERR_NULL_ARG;
    dto->pool = NULL;
    st = hps_lock_validate(&lock);
    if (st != HPS_OK) return st;
    if (!pool->initialized || !pool->block_size) return HPS_ERR_INVALID_STATE;
    block = (uint8_t *)hps_mempool_alloc(pool);
    if (!block) return HPS_ERR_BUSY;
    /* The menu pool has already cleared the entire block. */
    dto->storage.data = block;
    dto->storage.capacity = pool->block_size;
    dto->lock = lock;
    dto->pool = pool;
    reset_fields(dto);
    return HPS_OK;
}

hps_status_t hps_iso8583_dto_release(hps_iso8583_dto_t *dto)
{
    hps_status_t st;
    if (!dto) return HPS_ERR_NULL_ARG;
    if (!dto->pool) return HPS_ERR_INVALID_STATE;
    hps_iso8583_reset(dto);
    st = hps_mempool_free(dto->pool, dto->storage.data);
    if (st == HPS_OK || st == HPS_ERR_FAULTED) {
        dto->pool = NULL;
        dto->storage.data = NULL;
        dto->storage.capacity = 0u;
    }
    return st;
}

hps_status_t hps_iso8583_dto_clear(hps_iso8583_dto_t *dto)
{
    hps_status_t st = hps_iso8583_enter(dto);
    if (st != HPS_OK) return st;
    hps_iso8583_reset(dto);
    return hps_iso8583_leave(dto, HPS_OK);
}

hps_status_t hps_iso8583_dto_set_mti(hps_iso8583_dto_t *dto, const uint8_t mti[4])
{
    hps_status_t st;
    if (!mti) return HPS_ERR_NULL_ARG;
    if (!hps_iso8583_digits(mti, 4u)) return HPS_ERR_INVALID_ARG;
    st = hps_iso8583_enter(dto);
    if (st != HPS_OK) return st;
    hps_memcpy(dto->mti, mti, 4u);
    return hps_iso8583_leave(dto, HPS_OK);
}

hps_status_t hps_iso8583_dto_get_mti(const hps_iso8583_dto_t *dto, uint8_t mti[4])
{
    hps_status_t st;
    if (!mti) return HPS_ERR_NULL_ARG;
    st = hps_iso8583_enter(dto);
    if (st != HPS_OK) return st;
    if (!hps_iso8583_digits(dto->mti, 4u)) st = HPS_ERR_INVALID_STATE;
    else hps_memcpy(mti, dto->mti, 4u);
    return hps_iso8583_leave(dto, st);
}

static hps_status_t remove_slot(hps_iso8583_dto_t *dto, hps_iso8583_field_t *field)
{
    size_t i;
    hps_byte_buffer_t *b = &dto->storage;
    if (field->len != 0u) {
        size_t offset = (size_t)(field->value - b->data);
        hps_status_t st = hps_byte_buffer_erase(b, offset, field->len);
        if (st != HPS_OK) return st;
        hps_secure_zero(b->data + b->length, field->len);
        for (i = 0u; i < HPS_ISO8583_FIELDS; ++i) {
            hps_iso8583_field_t *f = &dto->field[i];
            if (f->value && f->value > field->value) f->value -= field->len;
        }
    }
    field->value = NULL;
    field->len = 0u;
    return HPS_OK;
}

hps_status_t hps_iso8583_dto_remove(hps_iso8583_dto_t *dto, uint16_t slot)
{
    hps_status_t st;
    if (!slot || slot > HPS_ISO8583_FIELDS) return HPS_ERR_OUT_OF_RANGE;
    st = hps_iso8583_enter(dto);
    if (st != HPS_OK) return st;
    st = remove_slot(dto, &dto->field[slot - 1u]);
    return hps_iso8583_leave(dto, st);
}

hps_status_t hps_iso8583_dto_set(hps_iso8583_dto_t *dto, uint16_t slot,
                                  const uint8_t *bytes, size_t length)
{
    hps_status_t st;
    hps_iso8583_field_t *field;
    hps_byte_buffer_t *b;
    if (!slot || slot > HPS_ISO8583_FIELDS) return HPS_ERR_OUT_OF_RANGE;
    if (length && !bytes) return HPS_ERR_NULL_ARG;
    st = hps_iso8583_enter(dto);
    if (st != HPS_OK) return st;
    field = &dto->field[slot - 1u];
    b = &dto->storage;
    if (length > UINT16_MAX || length > b->capacity - (b->length - field->len))
        return hps_iso8583_leave(dto, HPS_ERR_OVERFLOW);
    st = remove_slot(dto, field);
    if (st == HPS_OK) {
        const uint8_t *start = b->data + b->length;
        st = hps_byte_buffer_append(b, bytes, length);
        if (st == HPS_OK) {
            field->value = start;
            field->len = (uint16_t)length;
        }
    }
    return hps_iso8583_leave(dto, st);
}

hps_status_t hps_iso8583_dto_get(const hps_iso8583_dto_t *dto, uint16_t slot,
                                  uint8_t *out, size_t capacity, size_t *length)
{
    hps_status_t st;
    const hps_iso8583_field_t *f;
    if (!length || (capacity && !out)) return HPS_ERR_NULL_ARG;
    *length = 0u;
    if (!slot || slot > HPS_ISO8583_FIELDS) return HPS_ERR_OUT_OF_RANGE;
    st = hps_iso8583_enter(dto);
    if (st != HPS_OK) return st;
    f = &dto->field[slot - 1u];
    *length = f->len;
    if (!f->value) st = HPS_ERR_OUT_OF_RANGE;
    else if (capacity < f->len) st = HPS_ERR_OVERFLOW;
    else if (f->len) hps_memcpy(out, f->value, f->len);
    return hps_iso8583_leave(dto, st);
}

hps_status_t hps_iso8583_dto_has(const hps_iso8583_dto_t *dto, uint16_t slot, bool *present)
{
    hps_status_t st;
    if (!present) return HPS_ERR_NULL_ARG;
    *present = false;
    if (!slot || slot > HPS_ISO8583_FIELDS) return HPS_ERR_OUT_OF_RANGE;
    st = hps_iso8583_enter(dto);
    if (st != HPS_OK) return st;
    *present = dto->field[slot - 1u].value != NULL;
    return hps_iso8583_leave(dto, HPS_OK);
}
