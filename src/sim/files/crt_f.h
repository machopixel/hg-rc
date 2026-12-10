/*
 * C runtime code of HGSIM.DLL at 0x100fc780..0x100fd820 (string formatting, closing and opening streams, fabs), and
 * float helpers that other files share.
 *
 * Stream records are used as offsets: +0 next byte, +4 bytes left, +8 buffer, +0xc flags,
 * +0x10 file handle, +0x1c name of a temporary file.
 *
 * Callees (called by name; the original addresses):
 *   0x10100fd0 (stream, format, pointer to the variable arguments)   the formatting engine
 *   0x100ff030 (character, stream)                                   stores a character when the buffer is full
 *   0x101049c0 (file handle)                                         closes a file handle
 *   0x10103ad0 (new, mask) -> old                                    sets the x87 control word
 *   0x10102e30 (operation, x, saved control word)                    math error for a quiet NaN, x87 result
 *   0x10102f00 (flags, operation, x, result, saved control word)     math error, x87 result
 */
#ifndef HG_SIM_UNSORTED_100F_W8Z_H
#define HG_SIM_UNSORTED_100F_W8Z_H

#include <stdint.h>
#include "../util/access.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- float helpers shared with other files ---- */
typedef float HG_MAY_ALIAS w8zf32;
typedef double HG_MAY_ALIAS w8zf64;


static inline float W8z_Float(uint32_t u)
{
    union {
        float f;
        uint32_t u;
    } x;

    x.u = u;
    return x.f;
}

static inline uint32_t W8z_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } x;

    x.f = f;
    return x.u;
}

/*
 * The runtime's float-to-int truncation 0x100fcb08 (x87 FISTP of a 64-bit integer with round toward zero, the
 * low 32 bits returned; out of range values and NaN give the 64-bit "integer indefinite", low half 0). Same as
 * Render_Ftol in hud/render_submit.h. Exact for the values this code hands it: they are doubles (the x87 runs with
 * 53-bit precision), not wider.
 */
static inline int32_t W8z_Ftol(double d)
{
    if (!(d >= -9223372036854775808.0 && d < 9223372036854775808.0))
        return 0;
    return (int32_t)(uint32_t)(uint64_t)(int64_t)d;
}

typedef int(__cdecl *W8zOutputFn)(void *stream, const char *format, void *args);
typedef int(__cdecl *W8zFlushCharFn)(int ch, void *stream);
typedef int(__cdecl *W8zCloseFn)(int fd);
typedef uint32_t(__cdecl *W8zControlFn)(uint32_t value, uint32_t mask);
typedef double(__cdecl *W8zQnanFn)(int operation, double x, uint32_t savedcw);
typedef double(__cdecl *W8zExceptFn)(int flags, int operation, double x, double result, uint32_t savedcw);

#endif
