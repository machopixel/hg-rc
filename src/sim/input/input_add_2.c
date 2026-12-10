#include "../hud/hud_draw_8.h"
#include "../data/crtstream.h"
#include "input_add.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../world/keyboard_flush.h"
#include "../data/input.h"
#include "../data/crt9.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "input_add_2.h"
#include "input_read.h"
static const char g_inputTextTooManyAnalog[36] = "Too many analog controls: line %d";  /* "Too many analog controls: line %d" (was 0x10141a74) */
static const char g_inputTextReadErrorA[48] = "input mapping error: line %d, read error - \042%s\042";  /* "input mapping error: line %d, read error - \042%s\042" (was 0x10141ab0) */
static const char g_inputTextChordTooBig[52] = "input mapping error: line %d, chord too big - \042%s\042";  /* "input mapping error: line %d, chord too big - \042%s\042" (was 0x10141ae0) */
static const char g_inputTextCantOpen[32] = "Can't open input mapping file";  /* "Can't open input mapping file" (was 0x10141c64) */
static const char g_inputTextBackslash[4] = "\134";  /* "\134" (was 0x10141c90) */
static const char g_inputPrefixMenuA[8] = "menu_";  /* "menu_" (was 0x10141a98) */
static const char g_inputNameTorsoTilt[12] = "torso_tilt";  /* "torso_tilt" (was 0x10141a68) */
static const char g_inputNameTorsoPan[12] = "torso_pan";  /* "torso_pan" (was 0x10141a5c) */
static const char g_inputModeReadB[4] = "r";  /* "r" (was 0x10141c9c) */
static const char g_inputModeReadA[4] = "r";  /* "r" (was 0x10141c54) */
static const char g_inputMapName[12] = "inputw.map";  /* "inputw.map" (was 0x10141c58) */
static const char g_inputFormatChordA[16] = " %1[+-] %s %s";  /* " %1[+-] %s %s" (was 0x10141aa0) */
static const char g_inputExtStd[8] = ".std";  /* ".std" (was 0x10141c94) */
static const char g_inputDirGiddiwin[12] = "giddiwin";  /* "giddiwin" (was 0x10141c84) */

/* The analog control slots: 0x80 bytes each from 0x1015fe00, count at 0x1015fde8 (at most 0x32). */
#define LINE_NO g_inputLineNo

/*
 * Finds or adds the analog control for the source src (its name at +0, its id at +4): an existing slot with the
 * same source is returned (and bound to device/index when it has no binding yet; "torso_pan"/"torso_tilt" also
 * set 0x1013f148/0x1013f14c), else a new slot is made (device NULL: unbound). Returns the slot or -1 when full.
 */
// FUNCTION: HGSIM 0x10053fe1
int __cdecl Input_AddAnalog(const InputBinding *src, const char *device, int32_t index)
{
    int32_t i, n, dev;

    for (i = 0; i < g_inputMaps.analogCount; i++) {
        if (g_inputMaps.analogs[i].sink == 0)
            continue;
        if (((const InputSink *)(const void *)g_inputMaps.analogs[i].sink)->id != src->target)
            continue;
        if (device == 0)
            return i;
        if (g_inputMaps.analogs[i].source != 0)
            continue;
        dev = Input_GetDevice(device);
        g_inputMaps.analogs[i].source = &g_inputMaps.devices.buffer[dev].axes[index];
        g_inputMaps.analogs[i].device = (uint32_t)dev;
        g_inputMaps.analogs[i].channel = (uint32_t)index;
        if (Str_CompareN(src->name, g_inputNameTorsoPan, 0xf) == 0)
            g_inputMaps.joystickPan = index;
        else if (Str_CompareN(src->name, g_inputNameTorsoTilt, 0xf) == 0)
            g_inputMaps.joystickTilt = index;
        return i;
    }
    n = g_inputMaps.analogCount;
    g_inputMaps.analogCount = n + 1;
    if (g_inputMaps.analogCount > 0x32) {
        Error_System(0x11, g_inputTextTooManyAnalog, LINE_NO, 0);
        return -1;
    }
    dev = device != 0 ? Input_GetDevice(device) : -1;
    g_inputMaps.analogs[n].device = (uint32_t)dev;
    g_inputMaps.analogs[n].channel = (uint32_t)index;
    g_inputMaps.analogs[n].sink = Input_AddAnalogSink(src);
    g_inputMaps.analogs[n].source = dev < 0 ? 0 : &g_inputMaps.devices.buffer[dev].axes[index];
    g_inputMaps.analogs[n].menu = Str_CompareN(src->name, g_inputPrefixMenuA, 5) == 0;
    return n;
}

/*
 * Reads the keys of one chord up to the line "}": each line is " [+-] device key"; the entries (pointer to the
 * device's key bit word, the bit, 1 for '-') are 12 bytes each in out, at most 8. Returns 1 when the last key
 * was found, 0 otherwise or after a syntax error (reported with SystemError).
 * The locals are laid out in one block like the original's frame, because sscanf may write a long word past
 * the end of its buffer into the next one; the error reports pass the bottom of that block (never written) for
 * their "%s".
 */
// FUNCTION: HGSIM 0x100541e9
int __cdecl Input_ReadChord(CrtStream *stream, int32_t *count, InputChordKey *out)
{
    char frame[0x16c];
    char *const sign = frame + 0x2c, *const device = frame + 0x30, *const key = frame + 0x58, *const line = frame + 0x6c;
    int32_t found = 0, dev;
    InputChordKey *e;

    *count = 0;
    for (;;) {
        if (Input_ReadLine(line, 0xff, stream) == 0)
            break;
        if (line[0] == '}')
            break;
        if (Crt_SScanF(line, g_inputFormatChordA, sign, device, key) != 3) {
            Error_System(0x11, g_inputTextReadErrorA, LINE_NO, frame, 0);
            return 0;
        }
        if (*count >= 8) {
            Error_System(0x11, g_inputTextChordTooBig, LINE_NO, frame, 0);
            return 0;
        }
        dev = Input_GetDevice(device);
        found = Input_ButtonIndex(dev, key);
        if (found == -1)
            continue;
        e = &((InputChordKey *)out)[*count];
        e->up = sign[0] == '-';
        e->word = &g_inputMaps.devices.buffer[dev].keyBits[found >> 5];
        e->mask = 1u << (found & 0x1f);
        *count = *count + 1;
    }
    return found != -1;
}

/*
 * Reads inputw.map, then for every device (0x10164bc0 of them) that is present (0x1015f868) its own map
 * "giddiwin\<device name without trailing digits>.std" when it exists.
 */
// FUNCTION: HGSIM 0x100548aa
int __cdecl Input_LoadMaps(void)
{
    char name[0x100];
    int32_t i, c, digit;
    CrtStream *f;

    f = Crt_FOpen(g_inputMapName, g_inputModeReadA);
    if (f == 0) {
        Error_System(0x11, g_inputTextCantOpen, 0);
        return 0;
    }
    Input_ReadMap(f);
    Crt_FClose(f);
    for (i = 0; i < g_inputMaps.deviceCount; i++) {
        if (g_inputMaps.devices.open[i] == 0)
            continue;
        Str_Copy(name, g_inputDirGiddiwin);
        Str_Cat(name, g_inputTextBackslash);
        Str_Cat(name, g_inputMaps.devices.name[i]);
        for (;;) {
            if (g_crtMbCurMax > 1) {
                digit = Crt_IsCType(name[Str_Length(name) - 1], 4);
            } else {
                c = name[Str_Length(name) - 1];
                digit = U16(((const uint8_t *)g_crtCtypeAt[0]), (uint8_t)c * 2) & 4; /* unsigned index: 1.2 used the signed character */
            }
            if (digit == 0)
                break;
            name[Str_Length(name) - 1] = 0;
        }
        Str_Cat(name, g_inputExtStd);
        f = Crt_FOpen(name, g_inputModeReadB);
        if (f != 0) {
            Input_ReadMap(f);
            Crt_FClose(f);
        }
    }
    return 1;
}
