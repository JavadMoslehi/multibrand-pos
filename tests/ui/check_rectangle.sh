#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cat > "$d/posapi.h" <<'END'
typedef struct { unsigned int width, height; } ST_LCD_INFO;
void ScrCls(void);
void ScrBackLight(unsigned char);
void ScrGotoxy(unsigned char, unsigned char);
unsigned char ScrFontSet(unsigned char);
void ScrDrLogo(unsigned char *);
void ScrClrRect(int, int, int, int);
void ScrGetLcdSize(int *, int *);
int CLcdSetFgColor(unsigned int);
int CLcdSetBgColor(unsigned int);
int CLcdClrLine(unsigned int, unsigned int);
int CLcdBgDrawGif(int, int, const char *);
int CLcdBgClrGif(unsigned int);
void ScrSetIcon(unsigned char, unsigned char);
int CLcdGetInfo(ST_LCD_INFO *);
int CLcdTextOut(unsigned int, unsigned int, const char *, ...);
int Lcdprintf(const char *, ...);
END
cat > "$d/test.c" <<'END'
#include "pal/ui/pal_screen_io.h"
#include <posapi.h>
#include <assert.h>
static int calls;
void ScrClrRect(int l, int t, int r, int b)
{
    assert(l == 0 && t == 16 && r == 320 && b == 31);
    ++calls;
}
void ScrGetLcdSize(int *w, int *h) { *w = 320; *h = 240; }
int CLcdGetInfo(ST_LCD_INFO *info) { info->width = 320; info->height = 240; return 7; }
int main(void)
{
    hps_size_t s = pal_screen_size();
    hps_size_t other = pal_screen_dimensions();
    assert(s.width == 320 && s.height == 240 && hps_size_equals(&s, &other));
    assert(pal_screen_query_dimensions(&s) == 7);
    pal_screen_clear_rect(hps_rectangle_make(0, 16, 320, 31));
    pal_screen_clear_rect(hps_rectangle_make(0, 31, 320, 16));
    assert(calls == 1);
    return 0;
}
END
for mode in -DRELEASE=1 -DPOS_DEBUG_FOLLOWUP=1; do
    ${CC:-gcc} -I"$d" -IInc -ISrc -std=c89 -pedantic-errors -Werror=implicit-function-declaration \
        -ffunction-sections -fdata-sections -Wl,--gc-sections "$mode" "$d/test.c" \
        Src/pal/ui/pal_screen_io.c Src/hps/geometry/rectangle.c Src/hps/geometry/size.c \
        Src/hps/memory/hps_mem.c -o "$d/rect"
    "$d/rect"
done
echo 'PASS PAL rectangle bounds, SDK arguments, dimensions and status'
