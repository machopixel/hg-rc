#ifndef HG_SIM_UTIL_RECT_TO_H
#define HG_SIM_UTIL_RECT_TO_H
#include <stdint.h>
#include "../files/rect_to.h"
#include "../view/screen_types.h"

/*
 * dst[1..4] = (src[1..4] << 16) / d with a signed 64-bit dividend, where d is
 * 319 for the fields +4 and +0xc and 199 for +8 and +0x10. Field 0 of dst is
 * not touched. Returns dst. The
 * original faults (divide overflow) when a quotient does not fit in 32 bits,
 * i.e. for |x| >= 319 * 32768 or |y| >= 199 * 32768; the C version then wraps.
 */
ScreenRect *__cdecl Rect_ToFraction(const ScreenRect *src, ScreenRect *dst);

#endif
