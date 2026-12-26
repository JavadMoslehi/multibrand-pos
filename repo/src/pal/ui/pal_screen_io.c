#include "hps/string/hps_fixed_str.h"
#include "pal/ui/pal_font_internal.h"
#include <posapi.h>
#include "pal/ui/pal_screen_io.h"
#include "pal/sdk/arabic_farsi_api.h"
#include "hps/memory/hps_memory.h"
#include "pal/ui/pal_font.h"

void pal_screen_clear(void)
{
    ScrCls();
}

void pal_screen_backlight(u8 mode)
{
    ScrBackLight(mode);
}

void pal_screen_cursor(hps_coordinate_t crd)
{
    ScrGotoxy(crd.x, crd.y);
}

u8 pal_screen_select_font(u8 size)
{
    return ScrFontSet(size);
}

void pal_screen_draw_logo(u8 *image)
{
    ScrDrLogo(image);
}

void pal_screen_clear_rect(hps_rectangle_t rect)
{
    if (hps_rectangle_is_valid(&rect))
        ScrClrRect(rect.left, rect.top, rect.right, rect.bottom);
}

hps_size_t pal_screen_size(void)
{
    i32 width = 0, height = 0;
    ScrGetLcdSize(&width, &height);
    return hps_size_value(width > 0 ? (size_t)width : 0u, height > 0 ? (size_t)height : 0u);
}

i32 pal_screen_set_foreground(hps_rgb_t color)
{
    return CLcdSetFgColor(color);
}

i32 pal_screen_set_background(hps_rgb_t color)
{
    return CLcdSetBgColor(color);
}

i32 pal_screen_clear_rows(u32 first, u32 last)
{
    return CLcdClrLine(first, last);
}

i32 pal_screen_start_animation(hps_coordinate_t crd, const char *path)
{
    return CLcdBgDrawGif(crd.x, crd.y, path);
}

i32 pal_screen_stop_animation(u32 animation)
{
    return CLcdBgClrGif(animation);
}

u8 pal_screen_write_at(hps_coordinate_t crd, const char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrintAtXY(crd.x, crd.y, (u8 *)encoded);
}

u8 pal_screen_write(const char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrint((u8 *)encoded);
}

u8 pal_screen_write_at_x(u16 x, const char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrintAtX(x, (u8 *)encoded);
}

u8 pal_screen_write_at_y(u16 y, const char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrintAtY(y, (u8 *)encoded);
}

u16 pal_screen_set_left_indent(u16 indent)
{
    return ArScrLeftIndent(indent);
}

u16 pal_screen_set_right_indent(u16 indent)
{
    return ArScrRightIndent(indent);
}

u16 pal_screen_set_line_spacing(u16 spacing)
{
    return ArScrLineSpacing(spacing);
}

void pal_screen_set_double_width(u8 enabled)
{
    ArScrDoubleWidth(enabled);
}

void pal_screen_set_double_height(u8 enabled)
{
    ArScrDoubleHeight(enabled);
}

void pal_screen_optimize_line_height(u8 enabled, u8 max_blank)
{
    ArScrLineHeightOptimize(enabled, max_blank);
}

void pal_screen_set_reverse(u8 enabled, u8 fill)
{
    ArScrReverse(enabled, fill);
}

i32 pal_screen_text_width(const char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrGetStrWidth((u8 *)encoded);
}

void pal_screen_align(u8 align)
{
    switch (align) {
    case PAL_TEXT_ALIGN_LEFT: ArScrAlign(AR_ALIGN_LEFT); break;
    case PAL_TEXT_ALIGN_CENTER: ArScrAlign(AR_ALIGN_CENTER); break;
    default: ArScrAlign(AR_ALIGN_RIGHT); break;
    }
}

void pal_screen_set_icon(u8 icon, u8 mode)
{
    ScrSetIcon(icon, mode);
}

i32 pal_screen_query_dimensions(hps_size_t *size)
{
    ST_LCD_INFO info;
    i32 status;
    if (!size) return -1;
    hps_zero_obj(info);
    status = CLcdGetInfo(&info);
    *size = hps_size_value(info.width, info.height);
    return status;
}

hps_size_t pal_screen_dimensions(void)
{
    hps_size_t size;
    (void)pal_screen_query_dimensions(&size);
    return size;
}

i32 pal_screen_draw_text(hps_coordinate_t crd, const char *text)
{
    return CLcdTextOut(crd.x, crd.y, "%s", text);
}

i32 pal_screen_print_text(const char *text)
{
    return Lcdprintf("%s", text);
}
