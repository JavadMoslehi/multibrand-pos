#ifndef PAL_UI_PAL_SCREEN_IO_H
#define PAL_UI_PAL_SCREEN_IO_H


#include "base/types.h"
#include "hps/geometry/rectangle.h"
#include "hps/geometry/coordinate.h"
#include "hps/geometry/size.h"
#include "hps/ui/hps_rgb.h"

#ifdef __cplusplus
extern "C" {
#endif

void pal_screen_clear(void);
void pal_screen_backlight(u8 mode);
void pal_screen_cursor(hps_coordinate_t crd);
u8 pal_screen_select_font(u8 size);
void pal_screen_draw_logo(u8 *image);
void pal_screen_clear_rect(hps_rectangle_t rect);
hps_size_t pal_screen_size(void);
i32 pal_screen_set_foreground(hps_rgb_t color);
i32 pal_screen_set_background(hps_rgb_t color);
i32 pal_screen_clear_rows(u32 first, u32 last);
i32 pal_screen_start_animation(hps_coordinate_t crd, const char *path);
i32 pal_screen_stop_animation(u32 animation);
u8 pal_screen_write_at(hps_coordinate_t crd, const char *text);
u8 pal_screen_write(const char *text);
u8 pal_screen_write_at_x(u16 x, const char *text);
u8 pal_screen_write_at_y(u16 y, const char *text);
u16 pal_screen_set_left_indent(u16 indent);
u16 pal_screen_set_right_indent(u16 indent);
u16 pal_screen_set_line_spacing(u16 spacing);
void pal_screen_set_double_width(u8 enabled);
void pal_screen_set_double_height(u8 enabled);
void pal_screen_optimize_line_height(u8 enabled, u8 max_blank);
void pal_screen_set_reverse(u8 enabled, u8 fill);
i32 pal_screen_text_width(const char *text);
void pal_screen_align(u8 align);
void pal_screen_set_icon(u8 icon, u8 mode);
hps_size_t pal_screen_dimensions(void);
i32 pal_screen_query_dimensions(hps_size_t *size);
i32 pal_screen_draw_text(hps_coordinate_t crd, const char *text);
i32 pal_screen_print_text(const char *text);
enum { PAL_TEXT_ALIGN_RIGHT, PAL_TEXT_ALIGN_CENTER, PAL_TEXT_ALIGN_LEFT };
#ifdef __cplusplus
}
#endif

#endif
