#include "crt_to.h"
#include "../files/crt_str.h"
#include "../util/access.h"
#include "crt_c.h"
#include "crt_f.h"
#include "crt_get_2.h"
#include <string.h>
#include "../data/crt.h"
#include "../data/crt9.h"


/* The "C" locale only. The original mapped other characters through LCMapString (0x101053c0) when a locale was set
   (g_crtLocaleCtype non-zero), which nothing in the game ever sets. */
// FUNCTION: HGSIM 0x100ff280
int __cdecl Crt_ToLower(int c)
{
    if (c >= 0x41 && c <= 0x5a)
        return c + 0x20;
    return c;
}

/* 1.2's _strlwr (new in its C library). With a locale handle the original maps the string through 0x101053c0 into a
   malloc'ed copy and copies that back; 1.2 passes its changed mapper one more argument (1), which 1.0's has not:
   that path runs only with a locale set, which the game never does. */
// FUNCTION: HGSIM12 0x100ea880
char *__cdecl Crt12_StrLwr(char *s)
{
    char *p;

    /* the "C" locale only (the locale path through LCMapString, 0x101053c0, is gone: no locale is set) */
    if (*s != 0) {
        for (p = s; *p != 0; p++) {
            if (*p > '@' && *p < '[')
                *p = (char)(*p + ' ');
        }
    }
    return s;
}
