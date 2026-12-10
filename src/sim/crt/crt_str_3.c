#include <string.h>
#include "crt_str_2.h"
#include "../util/access.h"
#include "crt_to.h"
#include "crt_c.h"
#include "crt_get_2.h"
#include "../data/crt.h"

#define MBFLAGS(c) ((g_crtMbType + 1)[(c)])   /* flag 4: first byte of a two-byte character */

// FUNCTION: HGSIM 0x1010c9f0
char *__cdecl Crt_StrDup(const char *s)
{
    char *d;

    if (s == 0)
        return 0;
    d = Heap_Malloc((uint32_t)strlen(s) + 1);
    if (d == 0)
        return 0;
    memcpy(d, s, strlen(s) + 1);
    return d;
}

// FUNCTION: HGSIM 0x1010d240
int32_t __cdecl Crt_StrNICmp(const uint8_t *a, const uint8_t *b, uint32_t n)
{
    if (n == 0)
        return 0;
    if (g_crtLocaleCtype == 0) {
        uint8_t ca, cb;

        do {
            ca = *a;
            cb = *b;
            if (ca == 0 || cb == 0)
                break;
            a++;
            b++;
            if (ca >= 'A' && ca <= 'Z')
                ca += 0x20;
            if (cb >= 'A' && cb <= 'Z')
                cb += 0x20;
            if (ca != cb)
                return ca < cb ? -1 : 1;
        } while (--n != 0);
        if (ca == cb)
            return 0;
        return ca < cb ? -1 : 1;
    } else {
        /* the original loads only the low byte of each character into the registers that hold the converted
         * values, so the upper 24 bits of the previous results go along to 0x100ff280 and into the compare */
        uint32_t ca = 0, cb = 0;

        do {
            ca = (ca & 0xffffff00u) | *a;
            cb = (cb & 0xffffff00u) | *b;
            if (ca == 0 || cb == 0)
                break;
            a++;
            b++;
            cb = Crt_ToLower(cb);
            ca = Crt_ToLower(ca);
            if (ca != cb)
                return ca < cb ? -1 : 1;
        } while (--n != 0);
        if (ca == cb)
            return 0;
        return ca < cb ? -1 : 1;
    }
}

// FUNCTION: HGSIM 0x10107b20
void __cdecl Crt_ParseCmdLine(const uint8_t *cmd, char **argv, uint8_t *args, int32_t *nargs, int32_t *nchars)
{
    const uint8_t *p = cmd;
    uint32_t c;
    uint32_t inquote;
    uint32_t copy;
    uint32_t nbs;

    *nchars = 0;
    *nargs = 1;
    if (argv != 0)
        *argv++ = (char *)args;
    /* the program name: up to the closing quote, or up to a blank */
    if (*p == '"') {
        p++;
        c = *p;
        while (c != '"' && c != 0) {
            if ((MBFLAGS(c) & 4) != 0) {
                ++*nchars;
                /* without a buffer the first byte is not stepped over (as in the original) */
                if (args != 0) {
                    *args++ = *p;
                    p++;
                }
            }
            ++*nchars;
            if (args != 0)
                *args++ = *p;
            p++;
            c = *p;
        }
        ++*nchars;
        if (args != 0)
            *args++ = 0;
        if (*p == '"')
            p++;
    } else {
        do {
            ++*nchars;
            if (args != 0)
                *args++ = *p;
            c = *p++;
            if ((MBFLAGS(c) & 4) != 0) {
                ++*nchars;
                if (args != 0)
                    *args++ = *p;
                p++;
            }
        } while (c != ' ' && c != 0 && c != '\t');
        if (c == 0)
            p--;
        else if (args != 0)
            args[-1] = 0;
    }
    /* the arguments */
    inquote = 0;
    for (;;) {
        if (*p == 0)
            break;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == 0)
            break;
        if (argv != 0)
            *argv++ = (char *)args;
        ++*nargs;
        for (;;) {
            copy = 1;
            nbs = 0;
            while (*p == '\\') {
                p++;
                nbs++;
            }
            if (*p == '"') {
                if ((nbs & 1) == 0) {
                    if (inquote != 0 && p[1] == '"')
                        p++;
                    else
                        copy = 0;
                    inquote = inquote == 0;
                }
                nbs >>= 1;
            }
            while (nbs != 0) {
                if (args != 0)
                    *args++ = '\\';
                ++*nchars;
                nbs--;
            }
            c = *p;
            if (c == 0 || (inquote == 0 && (c == ' ' || c == '\t')))
                break;
            if (copy != 0) {
                if (args != 0) {
                    if ((MBFLAGS(c) & 4) != 0) {
                        *args++ = (uint8_t)c;
                        p++;
                        ++*nchars;
                    }
                    *args++ = *p;
                    ++*nchars;
                } else {
                    if ((MBFLAGS(c) & 4) != 0) {
                        p++;
                        ++*nchars;
                    }
                    ++*nchars;
                }
            }
            p++;
        }
        if (args != 0)
            *args++ = 0;
        ++*nchars;
    }
    if (argv != 0)
        *argv = 0;
    ++*nargs;
}
