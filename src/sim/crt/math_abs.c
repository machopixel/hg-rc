#include "../misc/math_abs.h"
#include <string.h>
#include "../data/crt.h"
#include "math_abs.h"

// FUNCTION: HGSIM 0x100fd100
int __cdecl Math_AbsInt_100fd100(int value)
{
    return value < 0 ? (int)(0u - (unsigned)value) : value;
}

#define IN_MAP(map, c) (((map)[(unsigned char)(c) >> 3] & (1u << ((unsigned char)(c) & 7))) != 0)

// FUNCTION: HGSIM 0x100fd560
char *__cdecl Str_NextToken_100fd560(char *str, const char *delim)
{
    uint8_t map[32];
    char *s;
    char *start;

    memset(map, 0, sizeof map);
    do {
        map[(unsigned char)*delim >> 3] |= (uint8_t)(1u << ((unsigned char)*delim & 7));
    } while (*delim++ != 0);
    s = str != 0 ? str : g_crtTokenNext;
    while (*s != 0 && IN_MAP(map, *s))
        s++;
    start = s;
    if (*s != 0) {
        for (;;) {
            if (IN_MAP(map, *s)) {
                *s++ = 0;
                break;
            }
            s++;
            if (*s == 0)
                break;
        }
    }
    g_crtTokenNext = s;
    return start != s ? start : 0;
}
