#ifndef HPS_GEOMETRY_RECTANGLE_H
#define HPS_GEOMETRY_RECTANGLE_H

#include "hps/base/hps_base.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Pixel boundaries passed through unchanged. Equal edges are allowed. */
typedef struct hps_rectangle_s {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} hps_rectangle_t;

#define HPS_RECTANGLE_INIT(l_, t_, r_, b_) { (l_), (t_), (r_), (b_) }


hps_rectangle_t *hps_rectangle_init(hps_rectangle_t *self, int32_t left, int32_t top, int32_t right, int32_t bottom);
hps_rectangle_t hps_rectangle_value(int32_t left, int32_t top, int32_t right, int32_t bottom);
hps_rectangle_t *hps_rectangle_default(hps_rectangle_t *self);
void hps_rectangle_clear(hps_rectangle_t *self);
hps_rectangle_t *hps_rectangle_copy(hps_rectangle_t *self, const hps_rectangle_t *other);
hps_rectangle_t *hps_rectangle_move(hps_rectangle_t *self, hps_rectangle_t *other);
void hps_rectangle_swap(hps_rectangle_t *a, hps_rectangle_t *b);
bool hps_rectangle_is_valid(const hps_rectangle_t *self);
bool hps_rectangle_is_default(const hps_rectangle_t *self);
bool hps_rectangle_equals(const hps_rectangle_t *a, const hps_rectangle_t *b);
void hps_rectangle_set_left(hps_rectangle_t *self, int32_t value);
int32_t hps_rectangle_get_left(const hps_rectangle_t *self);
void hps_rectangle_set_top(hps_rectangle_t *self, int32_t value);
int32_t hps_rectangle_get_top(const hps_rectangle_t *self);
void hps_rectangle_set_right(hps_rectangle_t *self, int32_t value);
int32_t hps_rectangle_get_right(const hps_rectangle_t *self);
void hps_rectangle_set_bottom(hps_rectangle_t *self, int32_t value);
int32_t hps_rectangle_get_bottom(const hps_rectangle_t *self);
uint8_t *hps_rectangle_to_string(const hps_rectangle_t *self, uint8_t *buffer, size_t capacity);


#if HPS_C_IS_C99
#define hps_rectangle_make(l_, t_, r_, b_) \
    HPS_LVALUE(hps_rectangle_t, .left = (l_), .top = (t_), .right = (r_), .bottom = (b_))
#else
#define hps_rectangle_make hps_rectangle_value
#endif

#ifdef __cplusplus
}
#endif

#endif
