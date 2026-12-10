#include "../mission/panel_close.h"
#include "../menu/input_key.h"
#include "access.h"
#include "../files/crt_str.h"
#include "../hud/ai_choose.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/crt9.h"
#include "../crt/crt_str_2.h"
#include "str_collapse.h"

/* The C library isspace test of the original: _isctype for multi-byte locales, else the class table [0x10159450]. */
static int IsSpace(char c)
{
    if (g_crtMbCurMax > 1)
        return Crt_IsCType((int)(int8_t)c, 8);
    return U16(((const uint8_t *)g_crtCtypeAt[0]), (uint32_t)((int32_t)(uint8_t)c * 2)) & 8; /* unsigned index: 1.2 used the signed character */
}

// FUNCTION: HGSIM 0x10079a80
void __cdecl Str_CollapseSpaces(char *s)
{
    char *src = s;
    char *dst = s;

    while (*src != 0) {
        *dst++ = *src++;
        if (IsSpace(*src)) {
            while (*src != 0 && IsSpace(*src))
                src++;
            *dst++ = ' ';
        }
    }
    *dst = 0;
}
