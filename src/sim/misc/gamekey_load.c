#include "../input/input_add.h"
#include "../data/crtstream.h"
#include "../util/access.h"
#include "math_abs.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_to.h"
#include "../files/crt_f.h"
#include "../world/keyboard_flush.h"
#include "../data/gamekey.h"
#include "../data/input.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/math_abs.h"
#include "../debug/error_system.h"
#include "gamekey_load.h"
static const char g_gameKeyTextMultiple[56] = "gamekey mapping error: line %d, multiple defines '%s' ";  /* "gamekey mapping error: line %d, multiple defines '%s' " (was 0x10141d6c) */
static const char g_gameKeyTextNoGameKey[48] = "gamekey mapping error: line %d, no gamekey %s";  /* "gamekey mapping error: line %d, no gamekey %s" (was 0x10141d3c) */
static const char g_gameKeySeparatorB[4] = "+";  /* "+" (was 0x10141d38) */
static const char g_gameKeyTextBadSequence[48] = "gamekey mapping error: line %d, bad sequence";  /* "gamekey mapping error: line %d, bad sequence" (was 0x10141d08) */
static const char g_gameKeySeparatorA[4] = "+";  /* "+" (was 0x10141d04) */
static const char g_gameKeyTextReadError[44] = "gamekey mapping error: line %d, read error";  /* "gamekey mapping error: line %d, read error" (was 0x10141cd8) */
static const char g_gameKeyFormatLine[8] = "%s %s";  /* "%s %s" (was 0x10141cd0) */
static const char g_gameKeyTextCantOpen[32] = "Can't open gamekey mapping file";  /* "Can't open gamekey mapping file" (was 0x10141cb0) */
static const char g_gameKeyFileName[12] = "gamekey.map";  /* "gamekey.map" (was 0x10141ca4) */
static const char g_gameKeyModeRead[4] = "r";  /* "r" (was 0x10141ca0) */

// FUNCTION: HGSIM 0x10054a79
int __cdecl GameKey_LoadMap(void)
{
    char line[0x100];
    char action[0x28];
    char keys[0x28];
    CrtStream *f;
    char *token;
    int16_t sum;
    uint32_t i;
    int32_t code;
    uint8_t *slot;

    g_gameKeyMap[0x20] = 'k';
    g_gameKeyMap[0x171] = 'v';
    g_inputLineNo = 0;
    f = Crt_FOpen(g_gameKeyFileName, g_gameKeyModeRead);   /* "gamekey.map", "r" */
    if (f == 0) {
        Error_System(0x11, g_gameKeyTextCantOpen, 0);
        return 0;
    }
    while (Input_ReadLine(line, 0xff, f) != 0) {
        if (Crt_SScanF(line, g_gameKeyFormatLine, action, keys) != 2) {       /* "%s %s" */
            Error_System(0x11, g_gameKeyTextReadError, g_inputLineNo, 0);
            return 0;
        }
        token = Str_NextToken_100fd560(keys, g_gameKeySeparatorA);              /* "+" */
        if (token == 0) {
            Error_System(0x11, g_gameKeyTextBadSequence, g_inputLineNo, 0);
            return 0;
        }
        sum = 0;
        while (token != 0) {
            code = 0;
            for (i = 0; i < GAMEKEY_MODIFIERS; i++) {
                if (Str_CompareNoCase(g_gameKeyModifiers[i].name, token) == 0) {
                    code = g_gameKeyModifiers[i].value;
                    break;
                }
            }
            if (code != 0)
                sum = (int16_t)(sum + (int16_t)code);
            else if ((uint32_t)(int32_t)(int8_t)token[0] < 0x80u)
                sum = (int16_t)(sum + (int16_t)Crt_ToLower((int8_t)token[0]));
            else
                sum = (int16_t)(sum + (int16_t)(int8_t)token[0]);
            token = Str_NextToken_100fd560(0, g_gameKeySeparatorB);              /* "+" */
        }
        for (i = 0; i < GAMEKEY_ACTIONS; i++) {
            if (Str_CompareNoCase(g_gameKeyActions[i].name, action) == 0)
                break;
        }
        if (i >= GAMEKEY_ACTIONS) {
            Error_System(0x11, g_gameKeyTextNoGameKey, g_inputLineNo, action);
            return 0;
        }
        slot = g_gameKeyMap + (int32_t)sum;
        if (slot[0] != 0 && slot[0] != g_gameKeyActions[i].code) {
            Error_System(0x11, g_gameKeyTextMultiple, g_inputLineNo, line);
            return 0;
        }
        slot[0] = g_gameKeyActions[i].code;
    }
    Crt_FClose(f);
    return 1;
}
