#include "crt_c.h"
#include "../util/access.h"
#include "crt_cp.h"
#include "hg_rest.h"
#include "crt_f_2.h"
#include "crt_to.h"
#include "../data/crt.h"

static uint8_t W6i_FoldAscii(uint8_t c)
{
    return (uint8_t)(c - 0x41) < 0x1a ? (uint8_t)(c + 0x20) : c;
}

// FUNCTION: HGSIM 0x100ff1e0
int __cdecl Str_CompareNoCase(const char *a, const char *b)
{
    const uint8_t *s1 = (const uint8_t *)a;
    const uint8_t *s2 = (const uint8_t *)b;

    if (g_crtLocaleCtype == 0) {
        for (;;) {
            uint8_t cb = *s2++;
            uint8_t ca = *s1++;

            if (ca != cb) {
                cb = W6i_FoldAscii(cb);
                ca = W6i_FoldAscii(ca);
                if (ca != cb)
                    return ca < cb ? -1 : 1;
            }
            if (cb == 0)
                return 0;
        }
    } else {
        uint32_t vb = 0xff; /* b's character in the low byte of the last fold result */
        uint32_t va = 0;    /* the same for a */

        for (;;) {
            if ((uint8_t)vb == 0)
                return (int)vb;
            vb = (vb & 0xffffff00u) | *s2++;
            va = (va & 0xffffff00u) | *s1++;
            if ((uint8_t)vb == (uint8_t)va)
                continue;
            va = Crt_ToLower(va);
            vb = Crt_ToLower(vb);
            if ((uint8_t)va == (uint8_t)vb)
                continue;
            return (uint8_t)va < (uint8_t)vb ? -1 : 1;
        }
    }
}

// FUNCTION: HGSIM 0x100ff4e0
char *__cdecl Crt_CTime(void *value)
{
    int32_t *tm = hg_localtime((const int32_t *)value);     /* C runtime replacement, the rest */

    if (tm == 0)
        return 0;
    return Time_FormatTm(tm);
}

// FUNCTION: HGSIM 0x100ffde0
char *__cdecl Text_IntToRadix(int value, char *buf, int radix)
{
    if (radix == 10 && value < 0)
        Crt_NumToText((uint32_t)value, buf, 10, 1);
    else
        Crt_NumToText((uint32_t)value, buf, (uint32_t)radix, 0);
    return buf;
}
