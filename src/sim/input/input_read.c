#include "input_binding.h"
#include "input_add.h"
#include "../hud/hud_draw_8.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../files/crt_str.h"
#include "../util/access.h"
#include "../world/keyboard_flush.h"
#include "../data/input.h"
#include "../data/state9.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "input_add_2.h"
#include "input_read.h"
static const char g_inputTextUnexpectedEof[48] = "input mapping error: line %d, unexpected EOF";  /* "input mapping error: line %d, unexpected EOF" (was 0x10141b98) */
static const char g_inputTextTooManyDiscrete[36] = "Too many discrete controls: line %d";  /* "Too many discrete controls: line %d" (was 0x10141c08) */
static const char g_inputTextReadErrorC[48] = "input mapping error: line %d, read error - \042%s\042";  /* "input mapping error: line %d, read error - \042%s\042" (was 0x10141bd8) */
static const char g_inputTextReadErrorB[44] = "input mapping error: line %d, read error";  /* "input mapping error: line %d, read error" (was 0x10141b1c) */
static const char g_inputTextBadField[48] = "input mapping error: line %d, bad field \042%s\042";  /* "input mapping error: line %d, bad field \042%s\042" (was 0x10141b68) */
static const char g_inputSuffixPlusB[8] = "_plus";  /* "_plus" (was 0x10141c34) */
static const char g_inputSuffixMinusB[8] = "_minus";  /* "_minus" (was 0x10141c3c) */
static const char g_inputSuffixDeltaD[8] = "_delta";  /* "_delta" (was 0x10141c44) */
static const char g_inputPrefixMenuC[8] = "menu_";  /* "menu_" (was 0x10141c4c) */
static const char g_inputPrefixMenuB[8] = "menu_";  /* "menu_" (was 0x10141c2c) */
static const char g_inputNameWalkForward[16] = "walk_forward";  /* "walk_forward" (was 0x10141b58) */
static const char g_inputNameWalkBackward[16] = "walk_backward";  /* "walk_backward" (was 0x10141b48) */
static const char g_inputFormatChordB[16] = " %1[+-] %s %s";  /* " %1[+-] %s %s" (was 0x10141bc8) */
static const char g_inputFormatBlock[8] = "%s {";  /* "%s {" (was 0x10141b14) */

/* The discrete control slots: 0x6e bytes each from 0x101620c0, count at 0x1015fdf0. */
/* The analog control slots: 0x80 bytes each from 0x1015fe00. */
#define LINE_NO g_inputLineNo

// FUNCTION: HGSIM 0x100543ee
int __cdecl Input_ReadMap(struct CrtStream *stream)
{
    char line[0x100], name[0x28], device[0x28], key[0x14], sign[4];
    char *cut;
    uint8_t *entry;
    InputDiscrete *disc;
    int32_t idx, channel;

    for (;;) {
        if (Input_ReadLine(line, 0xff, stream) == 0)
            return 1;
        if (Crt_SScanF(line, g_inputFormatBlock, name) != 1) {
            Error_System(0x11, g_inputTextReadErrorB, LINE_NO, 0);
            return 0;
        }
        if (Str_Compare(name, g_inputNameWalkBackward) == 0 || Str_Compare(name, g_inputNameWalkForward) == 0)
            g_analogSeen = 1;
        entry = Input_BindingByName(name);
        if (entry == 0) {
            Error_System(0x11, g_inputTextBadField, LINE_NO, name, 0);
            return 0;
        }
        if ((int32_t)((const InputBinding *)entry)->kind == 0) {
            if (Input_ReadLine(line, 0xff, stream) == 0) {
                Error_System(0x11, g_inputTextUnexpectedEof, LINE_NO, 0);
                return 0;
            }
            if (Crt_SScanF(line, g_inputFormatChordB, sign, device, key) != 3) {
                Error_System(0x11, g_inputTextReadErrorC, LINE_NO, name, 0);
                return 0;
            }
            channel = Input_ChannelIndex(Input_GetDevice(device), key);
            if (channel != -1) {
                idx = Input_AddAnalog((const InputBinding *)entry, device, channel);
                if (idx < 0)
                    return 0;
                g_inputMaps.analogs[idx].sign.s32 = sign[0] != '-' ? 1 : -1;
                if (Input_ReadChord(stream, &g_inputMaps.analogs[idx].chordCount, g_inputMaps.analogs[idx].chord) == 0)
                    return 0;
            } else {
                while (Input_ReadLine(line, 0xff, stream) != 0 && line[0] != '}') {
                }
            }
        } else if ((int32_t)((const InputBinding *)entry)->kind == 1) {
            idx = g_inputMaps.discreteCount;
            disc = &g_inputMaps.discretes[idx];
            if (Input_ReadChord(stream, &disc->chordCount, disc->chord) != 0) {
                g_inputMaps.discreteCount = g_inputMaps.discreteCount + 1;
                if (g_inputMaps.discreteCount > 100) {
                    Error_System(0x11, g_inputTextTooManyDiscrete, LINE_NO, 0);
                    return 0;
                }
                disc->target = ((const InputBinding *)entry)->target;
                disc->mode = 0;
                disc->menu = Str_CompareN(((const InputBinding *)entry)->name, g_inputPrefixMenuB, 5) == 0;
                cut = Crt_StrStr(name, g_inputSuffixPlusB);
                if (cut == 0)
                    cut = Crt_StrStr(name, g_inputSuffixMinusB);
                if (cut != 0) {
                    *cut = 0;
                    entry = Input_BindingByName(name);
                    if (entry == 0) {
                        Str_Cat(name, g_inputSuffixDeltaD);
                        entry = Input_BindingByName(name);
                    }
                    if (entry != 0 && Input_AddAnalog((const InputBinding *)entry, 0, 0) < 0)
                        return 0;
                }
            }
        } else {
            idx = g_inputMaps.discreteCount;
            disc = &g_inputMaps.discretes[idx];
            if (Input_ReadChord(stream, &disc->chordCount, disc->chord) != 0) {
                g_inputMaps.discreteCount = g_inputMaps.discreteCount + 1;
                disc->target = ((const InputBinding *)entry)->target;
                disc->mode = 1;
                disc->menu = Str_CompareN(((const InputBinding *)entry)->name, g_inputPrefixMenuC, 5) == 0;
            }
        }
    }
}
