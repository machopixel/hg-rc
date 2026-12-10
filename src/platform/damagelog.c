/*
 * Damage log (always on; observation only). The game's own debug print 0x10083495 was empty in the shipped DLL.
 * The damage routine (Damage_Apply) still calls it after every hit with
 * "ARMOR:%f INTERNAL:%f POWER:%d DAMAGE:%ld TYPE:%d GP_ID:%d" (0x10145344): the hit part's armour and internal points left, the shot's power, the damage done, the part number and the target
 * unit's id. This writes exactly that message to debug.log and ignores every other one, so the log stays small.
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "damagelog.h"
#include "../launcher/debug.h"

static const char *g_damageFormat;
unsigned long g_damageLines;

void Debug_DamageLogSetFormat(const char *format)
{
    g_damageFormat = format;
}

void __cdecl Debug_DamageLogPrint(const char *fmt, ...)
{
    char line[256];
    va_list ap;

    if (fmt == NULL || fmt != g_damageFormat)
        return;
    va_start(ap, fmt);
    vsnprintf(line, sizeof(line) - 1, fmt, ap);
    va_end(ap);
    line[sizeof(line) - 1] = 0;
    g_damageLines++;
    DebugPrintf("damage: %s\n", line);
}

/* the characters of the rows last logged (26 rows at most: Mono_PutHex writes one row past the 25) */
static unsigned char g_monoShown[26][80];

void Debug_MonoScreen(const unsigned char *cells, int rows)
{
    char line[81];
    static int ready;
    int r, c, n;

    if (!ready) {
        memset(g_monoShown, ' ', sizeof(g_monoShown));    /* an empty screen logs nothing */
        ready = 1;
    }

    if (rows > 26)
        rows = 26;
    for (r = 0; r < rows; r++) {
        int changed = 0;

        for (c = 0; c < 80; c++) {
            unsigned char ch = cells[(r * 80 + c) * 2];

            if (ch == 0)
                ch = ' ';      /* never written: as a blank */

            if (g_monoShown[r][c] != ch) {
                g_monoShown[r][c] = ch;
                changed = 1;
            }
        }
        if (!changed)
            continue;
        for (n = 0, c = 0; c < 80; c++)
            line[c] = (char)(g_monoShown[r][c] >= 0x20 && g_monoShown[r][c] < 0x7f ? g_monoShown[r][c] : ' ');
        for (n = 80; n > 0 && line[n - 1] == ' '; n--)
            ;
        line[n] = 0;
        DebugPrintf("MONO %02d: %s\n", r, line);
    }
}
