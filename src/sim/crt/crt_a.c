#include "crt_f.h"
#include "../files/crt_str.h"
#include "../util/access.h"
#include "crt_get_2.h"
#include "../data/crt.h"
#include "../data/crt9.h"
#include "crt_str_2.h"

/* Class test of the parsers: the table word, or Crt_IsCType when the dword 0x1015965c is above 1. */
static int W7q_Class(uint32_t c, int mask)
{
    if (g_crtMbCurMax > 1)
        return Crt_IsCType((int)c, mask);
    return U16(((const uint8_t *)g_crtCtypeAt[0]), c * 2u) & mask;
}

// FUNCTION: HGSIM 0x100fd2b0
uint32_t __cdecl Crt_StrToXL(const char *s, const char **end, int base, uint32_t flags)
{
    const uint8_t *p = (const uint8_t *)s;
    uint32_t number = 0;
    uint32_t limit;
    uint32_t digit;
    uint8_t c;

    c = *p++;
    while (W7q_Class(c, 8) != 0)
        c = *p++;
    if (c == '-') {
        flags |= 2;
        c = *p++;
    } else if (c == '+') {
        c = *p++;
    }
    if (base < 0 || base == 1 || base > 36) {
        if (end != 0)
            *end = s;
        return 0;
    }
    if (base == 0) {
        if (c != '0')
            base = 10;
        else if (*p == 'x' || *p == 'X')
            base = 16;
        else
            base = 8;
    }
    if (base == 16 && c == '0' && (*p == 'x' || *p == 'X')) {
        c = p[1];
        p += 2;
    }
    limit = 0xffffffffu / (uint32_t)base;
    for (;;) {
        if (W7q_Class(c, 4) != 0)
            digit = (uint32_t)((int32_t)(int8_t)c - 0x30);
        else if (W7q_Class(c, 0x103) != 0)
            digit = (uint32_t)Crt_ToUpper((int8_t)c) - 0x37u;
        else
            break;
        if (digit >= (uint32_t)base)
            break;
        flags |= 8;
        if (number < limit || (number == limit && digit <= 0xffffffffu % (uint32_t)base))
            number = number * (uint32_t)base + digit;
        else
            flags |= 4;
        c = *p++;
    }
    p--;
    if ((flags & 8) == 0) {
        if (end != 0)
            p = (const uint8_t *)s;
        number = 0;
    } else if ((flags & 4) != 0 ||
               ((flags & 1) == 0 && (((flags & 2) != 0 && number > 0x80000000u) ||
                                     ((flags & 2) == 0 && number > 0x7fffffffu)))) {
        g_crtErrno = 0x22;
        if ((flags & 1) != 0)
            number = 0xffffffffu;
        else
            number = (flags & 2) != 0 ? 0x80000000u : 0x7fffffffu;
    }
    if (end != 0)
        *end = (const char *)p;
    if ((flags & 2) != 0)
        number = 0u - number;
    return number;
}

/* The "C" locale only. The original mapped other characters through LCMapString (0x101053c0) when a locale was set
   (g_crtLocaleCtype non-zero), which nothing in the game ever sets. */
// FUNCTION: HGSIM 0x100fdb80
int __cdecl Crt_ToUpper(int c)
{
    if (c >= 'a' && c <= 'z')
        return c - 0x20;
    return c;
}
