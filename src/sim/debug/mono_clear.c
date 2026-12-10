#include "../sound/mono_clear.h"
#include "mono_clear.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/menu.h"
#include "../crt/str_compare.h"

#define MONO_ENABLED g_monoEnabled
#define SPACES_LINE g_monoSpaces

// FUNCTION: HGSIM 0x10007a8e
void __cdecl Mono_Enable(void)
{
    int i;

    MONO_ENABLED = 1;
    Mono_Clear();
    g_monoPresent = 1;
    for (i = 0; i < 0x50; i++)
        SPACES_LINE[i] = 0x20;
    SPACES_LINE[0x50] = 0;
}

// FUNCTION: HGSIM 0x10008317
void __cdecl Mono_TickSpinner(void)
{
    g_mono.spinnerDelay = g_mono.spinnerDelay - 1;
    if (g_mono.spinnerDelay == 0) {
        char glyph[2];
        uint32_t index;

        g_mono.spinnerDelay = 4;
        glyph[0] = (char)g_monoSpinnerGlyphs[g_mono.spinnerGlyph];
        glyph[1] = 0;
        if (MONO_ENABLED != 0)
            Mono_PutText(glyph, 0x4f, 0, 0x78);
        index = g_mono.spinnerGlyph;
        g_mono.spinnerGlyph = index - 1;
        if (index == 0)
            g_mono.spinnerGlyph = 3;
    }
}

// FUNCTION: HGSIM 0x10008390
void __cdecl Mono_PutTopLine(const char *s)
{
    char line[0x50];
    int i;

    for (i = 0; i < 0x50; i++)
        line[i] = 0;
    line[0] = 0x20;
    Str_CopyN(line + 1, s, 0x4e);
    for (i = 0; i < 0x4f; i++) {
        if (line[i] == 0)
            line[i] = 0x20;
    }
    if (MONO_ENABLED != 0)
        Mono_PutText(line, 0, 0, 0x78);
}

// FUNCTION: HGSIM 0x10008421
void __cdecl Mono_ClearLog(void)
{
    int row;

    for (row = 3; row <= 0x17; row++) {
        if (MONO_ENABLED != 0)
            Mono_PutText(SPACES_LINE, 0, (short)row, 7);
    }
    g_mono.clearMark = 0;
    g_mono.firstRow = 3;
    g_mono.lastRow = 3;
}

// FUNCTION: HGSIM 0x1000847d
void __cdecl Mono_PrintText(const char *s)
{
    int newline = 0;
    int len = (int)Str_Length(s);
    int i;

    for (i = 0; i < len; i++) {
        if (s[i] == '\n') {
            newline = 1;
        } else {
            char ch[2];

            ch[0] = s[i];
            ch[1] = 0;
            if (MONO_ENABLED != 0)
                Mono_PutText(ch, (short)g_mono.column, (short)g_mono.row, 7);
        }
        g_mono.column = g_mono.column + 1;
        if (((int32_t)g_mono.column) > 0x4f || newline) {
            g_mono.column = 0;
            g_mono.row = g_mono.row + 1;
            if (((int32_t)g_mono.row) > 0x17) {
                Mono_ClearLog();
                g_mono.row = 3;
            }
            newline = 0;
        }
    }
    g_mono.lastRow = g_mono.row;
}
