#include "hps/geometry/rectangle.h"
#include "hps/base/hps_object_text.h"

hps_rectangle_t *hps_rectangle_init(hps_rectangle_t *self, int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    if (!self) return NULL;
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
    return self;
}

hps_rectangle_t hps_rectangle_value(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    hps_rectangle_t rect;
    (void)hps_rectangle_init(&rect, left, top, right, bottom);
    return rect;
}

hps_rectangle_t *hps_rectangle_default(hps_rectangle_t *self)
{
    return hps_rectangle_init(self, 0, 0, 0, 0);
}

void hps_rectangle_clear(hps_rectangle_t *self)
{
    (void)hps_rectangle_default(self);
}

hps_rectangle_t *hps_rectangle_copy(hps_rectangle_t *self, const hps_rectangle_t *other)
{
    if (!self || !other) return NULL;
    *self = *other;
    return self;
}

hps_rectangle_t *hps_rectangle_move(hps_rectangle_t *self, hps_rectangle_t *other)
{
    if (!hps_rectangle_copy(self, other)) return NULL;
    if (self != other) hps_rectangle_clear(other);
    return self;
}

void hps_rectangle_swap(hps_rectangle_t *a, hps_rectangle_t *b)
{
    hps_rectangle_t tmp;
    if (!a || !b || a == b) return;
    tmp = *a;
    *a = *b;
    *b = tmp;
}

bool hps_rectangle_is_valid(const hps_rectangle_t *self)
{
    return self && self->left <= self->right && self->top <= self->bottom;
}

bool hps_rectangle_is_default(const hps_rectangle_t *self)
{
    return self && !self->left && !self->top && !self->right && !self->bottom;
}

bool hps_rectangle_equals(const hps_rectangle_t *a, const hps_rectangle_t *b)
{
    return a == b || (a && b && a->left == b->left && a->top == b->top &&
                      a->right == b->right && a->bottom == b->bottom);
}

void hps_rectangle_set_left(hps_rectangle_t *self, int32_t value)
{
    if (self) self->left = value;
}

int32_t hps_rectangle_get_left(const hps_rectangle_t *self)
{
    return self ? self->left : 0;
}

void hps_rectangle_set_top(hps_rectangle_t *self, int32_t value)
{
    if (self) self->top = value;
}

int32_t hps_rectangle_get_top(const hps_rectangle_t *self)
{
    return self ? self->top : 0;
}

void hps_rectangle_set_right(hps_rectangle_t *self, int32_t value)
{
    if (self) self->right = value;
}

int32_t hps_rectangle_get_right(const hps_rectangle_t *self)
{
    return self ? self->right : 0;
}

void hps_rectangle_set_bottom(hps_rectangle_t *self, int32_t value)
{
    if (self) self->bottom = value;
}

int32_t hps_rectangle_get_bottom(const hps_rectangle_t *self)
{
    return self ? self->bottom : 0;
}

uint8_t *hps_rectangle_to_string(const hps_rectangle_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "rectangle");
    hps_object_text_signed(&out, "left=", self->left);
    hps_object_text_signed(&out, ", top=", self->top);
    hps_object_text_signed(&out, ", right=", self->right);
    hps_object_text_signed(&out, ", bottom=", self->bottom);
    return hps_object_text_finish(&out);
}
