#include <stdarg.h>

#include "../world/keyboard_flush.h"
#include "../util/access.h"
#include "../hud/hud_draw_8.h"
#include "../hud/ai_choose.h"
#include "../files/ptrarray_create.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../files/crt_f.h"
#include "../crt/crt_ch.h"
#include "../data/platform.h"
#include "../data/texts.h"
#include "../core/game_shutdown_2.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "error_fatal_2.h"
#include "error_system.h"
#include "../misc/ini_find.h"
static const char g_errorTextSeparator[4] = ": ";  /* ": " (was 0x10151468) */
static const char g_errorFormatText[12] = "#%02X: %s";  /* "#%02X: %s" (was 0x1015145c) */
static char g_errorSection[12] = "SystemError";  /* "SystemError" (was 0x10151450); writable: Ini_FindSection trims it in place */
static const char g_errorFormatKey[8] = "%02X";  /* "%02X" (was 0x10151448) */

#define W28_TEXT g_errorText

/* What each error code 1..0x58 does (the original's switch table at 0x100bc3f9): 0 nothing more, 1 a warning
 * (Error_Text), 2 the game shut down (Game_ShutdownAll) then the fatal box (Error_Fatal), 3 the fatal box. */
static const uint8_t kW28ErrorKind[0x58] = {
    1, 2, 2, 2, 2, 2, 0, 1, 2, 1, 2, 0, 2, 2, 2, 3, 3, 1, 2, 2, 2, 1, 1, 2,
    2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2, 0, 1, 2, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 2, 1, 1, 1, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 3, 3, 1, 1, 2,
    2, 2, 1, 3, 2, 2, 2, 2, 2, 2, 2, 3, 2, 2, 1, 2};

void(__cdecl *g_w28ErrorTrace)(uint32_t code, const char *format);

// FUNCTION: HGSIM 0x100bc280
void __cdecl Error_System(uint32_t code, const char *format, ...)
{
    char key[12];
    va_list args;

    if (g_w28ErrorTrace != 0)
        g_w28ErrorTrace(code, format);
    Crt_SPrintf(key, g_errorFormatKey, code);
    Ini_FindSection(g_errorSection);
    Crt_SPrintf(W28_TEXT, g_errorFormatText, code, Ini_GetValue(key, 1));
    if (format != 0) {
        va_start(args, format);
        Str_Cat(W28_TEXT, g_errorTextSeparator);
        Crt_VSPrintf(W28_TEXT + Str_Length(W28_TEXT), format, (void *)args);
        va_end(args);
    }
    g_errorLastCode = code;
    if (code - 1 >= 0x58)
        return;
    switch (kW28ErrorKind[code - 1]) {
    case 1:
        Error_Text(W28_TEXT);
        break;
    case 2:
        Game_ShutdownAll();
        /* fall through */
    case 3:
        Error_Fatal(W28_TEXT);
        break;
    default:
        break;
    }
}
