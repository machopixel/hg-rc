#include "../hud/hud_draw_6.h"
#include "access.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../hud/gfx_draw.h"
#include "../data/hud.h"
#include "../data/crt9.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "str_trim_2.h"

static int IsSpace(char c)
{
    if (g_crtMbCurMax > 1)
        return Crt_IsCType(c, 8);
    return *(u16a *)(uintptr_t)(((const uint8_t *)g_crtCtypeAt[0]) + (uint32_t)(uint8_t)c * 2u) & 8; /* unsigned index: 1.2 used the signed character */
}

// FUNCTION: HGSIM 0x1005346f
char *__cdecl Str_TrimSpace(char *s)
{
    int32_t n, last;

    if (s == 0)
        return s;
    while (IsSpace(*s))
        s++;
    n = (int32_t)Str_Length(s);
    for (;;) {
        last = n;
        n--;
        if (last <= 0 || !IsSpace(s[n]))
            break;
    }
    s[n + 1] = 0;
    return s;
}
