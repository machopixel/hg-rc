#include "mono_clear.h"
#include "../world/str_compare.h"
#include "../crt/str_compare.h"

/* The debug text screen, in place of the monochrome adapter's memory at 0xB0000
   that the original wrote (not mapped on Windows: the first write crashed). 26 rows of 80 character / attribute
   pairs: the 25 of the adapter and the one past them that Mono_PutHex reaches. The frame loop logs its changed
   rows to debug.log (Debug_MonoScreen) while the screen is on (/M or /X, Mono_Enable). */
uint8_t g_monoScreen[MONO_SCREEN_BYTES];

#define MONO_SCREEN g_monoScreen

// FUNCTION: HGSIM 0x100346ad
void __cdecl Mono_PutText(const char *s, short col, short row, short attr)
{
    uint8_t *cell = MONO_SCREEN;
    int len = (int)Str_Length(s);
    int i;

    if (col >= 0x50 || col < 0 || row >= 0x19 || row < 0 || len <= 0)
        return;
    cell += (uint32_t)(int)row * 0xA0u + (uint32_t)(int)col * 2u;
    if (len > 0x50)
        len = 0x50;
    for (i = 0; i < len; i++) {
        *cell++ = (uint8_t)s[i];
        *cell++ = (uint8_t)attr;
    }
}

// FUNCTION: HGSIM 0x1003483c
void __cdecl Mono_Clear(void)
{
    Mem_Fill(MONO_SCREEN, 0x20, 0xFA0);
}
