#include <stdarg.h>
#include "../data/crtstream.h"
#include <string.h>
#include "../files/crt_str.h"
#include "crt_str.h"
#include "../util/access.h"
#include "hg_format.h"
#include "../files/crt_f.h"
#include "crt_f.h"
#include "crt_get_2.h"
#include "../data/crt9.h"
#include "crt_f_4.h"
#include "crt_str_2.h"

/* The character class table pointer. */
#define W6H_CTYPE() ((const uint8_t *)g_crtCtypeAt[0])

// FUNCTION: HGSIM 0x100fc970
char *__cdecl Crt_StrStr(const char *hay, const char *needle)
{
    if (needle[0] == 0)
        return (char *)hay;
    if (needle[1] == 0)
        return Crt_StrChr(hay, (uint8_t)needle[0]);     /* the original jumps into strchr */
    for (; *hay != 0; hay++) {
        uint32_t i = 0;

        while (needle[i] != 0 && hay[i] == needle[i])
            i++;
        if (needle[i] == 0)
            return (char *)hay;
    }
    return 0;
}

/* A character outside the table (-1..255) has no type (0). The original asked GetStringType (through 0x10104fd0)
   for it; every caller tests g_crtMbCurMax > 1 first, which in the game's "C" locale it never is. */
// FUNCTION: HGSIM 0x100fd9a0
int __cdecl Crt_IsCType(int c, int mask)
{
    if ((uint32_t)c + 1u <= 0x100u)
        return U16(W6H_CTYPE(), c * 2) & mask;
    return 0;
}

/* Class test of the two atol loops: the table byte, or Crt_IsCType when the dword 0x1015965c is above 1. */
static int W6h_Class(uint32_t c, int mask)
{
    if (g_crtMbCurMax > 1)
        return Crt_IsCType((int)c, mask);
    return U8(W6H_CTYPE(), c * 2) & mask;
}

// FUNCTION: HGSIM 0x100fd110
int32_t __cdecl Crt_AToL(const char *s)
{
    const uint8_t *p = (const uint8_t *)s;
    uint32_t c;
    uint32_t sign;
    uint32_t total = 0;

    while (W6h_Class(*p, 8) != 0)
        p++;
    c = *p++;
    sign = c;
    if (c == '-' || c == '+')
        c = *p++;
    while (W6h_Class(c, 4) != 0) {
        total = c + total * 10u - 0x30u;
        c = *p++;
    }
    return (int32_t)(sign == '-' ? 0u - total : total);
}

// FUNCTION: HGSIM 0x100fd1b0
int32_t __cdecl Crt_AToI(const char *s)
{
    return Crt_AToL(s);
}

// FUNCTION: HGSIM 0x100fd290
int32_t __cdecl Crt_StrToL(const char *s, char **end, int base)
{
    return Crt_StrToXL(s, (const char **)(end), base, 0);
}

// FUNCTION: HGSIM 0x100fd540
int32_t __cdecl Crt_StrToUL(const char *s, char **end, int base)
{
    return Crt_StrToXL(s, (const char **)(end), base, 1);
}

// FUNCTION: HGSIM 0x100fd710
int __cdecl Crt_SScanF(const char *s, const char *format, ...)
{
    va_list ap;
    int result;

    /* C runtime replacement, formatting: SDL_vsscanf (crt/hg_format.h) in place of the DLL's engine */
    va_start(ap, format);
    result = hg_vscan(s, format, ap);
    va_end(ap);
    return result;
}

// FUNCTION: HGSIM 0x100fd850
CrtStream *__cdecl Crt_FOpen(const char *name, const char *mode)
{
    return Crt_FSOpen(name, mode, 0x40);
}
