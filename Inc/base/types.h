#ifndef APP_BASE_TYPES_H
#define APP_BASE_TYPES_H

#include "hps/base/hps_stdint.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_static_assert.h"

/* Application aliases. Include explicitly where the short names are needed. */
typedef int8_t    i8;
typedef int16_t   i16;
typedef int32_t   i32;
typedef int64_t   i64;

typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef uint64_t  u64;

/* The PAX stdint provider exposes intptr_t even with a reduced stddef.h. */
typedef intptr_t  isize;
typedef size_t    usize;

typedef float     f32;
typedef double    f64;

HPS_STATIC_ASSERT(app_isize_width, sizeof(isize) == sizeof(void *));
HPS_STATIC_ASSERT(app_usize_width, sizeof(usize) == sizeof(void *));
HPS_STATIC_ASSERT(app_f32_width, sizeof(f32) == 4u);
HPS_STATIC_ASSERT(app_f64_width, sizeof(f64) == 8u);

#if defined(__GNUC__) && defined(__SIZEOF_INT128__) && __SIZEOF_INT128__ == 16
# define APP_HAS_INT128 1
__extension__ typedef __int128          i128;
__extension__ typedef unsigned __int128 u128;
#else
# define APP_HAS_INT128 0
#endif

#endif /* APP_BASE_TYPES_H */
