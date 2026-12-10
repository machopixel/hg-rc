#include "input_add.h"
#include <stddef.h>
#include "../data/crtstream.h"
#include "../debug/replay.h"
#include "input_binding.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../menu/rect_scale.h"
#include "../util/access.h"
#include "../../platform/plat.h"
#include "../crt/crt_to.h"
#include "../debug/error_fatal.h"
#include "../world/keyboard_flush.h"
#include "../data/input.h"
#include "../platform/drivers.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
static const char g_inputTextTooManySinks[32] = "Too many analog sinks: line %d";  /* "Too many analog sinks: line %d" (was 0x10141a04) */
static const char g_inputTextTooManyDevices[36] = "Too many input devices specified";  /* "Too many input devices specified" (was 0x10141968) */
static const char g_inputTextKeyboardError[32] = "\nKeyboard initialization error";  /* "\nKeyboard initialization error" (was 0x101419a4) */
static const char g_inputSuffixSet[8] = "_set";  /* "_set" (was 0x10141a4c) */
static const char g_inputSuffixReset[8] = "_reset";  /* "_reset" (was 0x10141a54) */
static const char g_inputSuffixPlusA[8] = "_plus";  /* "_plus" (was 0x10141a34) */
static const char g_inputSuffixMinusA[8] = "_minus";  /* "_minus" (was 0x10141a44) */
static const char g_inputSuffixDeltaC[8] = "_delta";  /* "_delta" (was 0x10141a3c) */
static const char g_inputSuffixDeltaB[8] = "_delta";  /* "_delta" (was 0x10141a2c) */
static const char g_inputSuffixDeltaA[8] = "_delta";  /* "_delta" (was 0x10141a24) */
static const char g_inputNameKeyboard[12] = "keyboard";  /* "keyboard" (was 0x10141998) */
static const char g_inputNameJoystick1[12] = "joystick1";  /* "joystick1" (was 0x1014198c) */
static const char g_inputFormatNoChannelB[32] = "No input channel \042%s\042. Line %d";  /* "No input channel \042%s\042. Line %d" (was 0x101419e4) */
static const char g_inputFormatNoChannelA[32] = "No input channel \042%s\042. Line %d";  /* "No input channel \042%s\042. Line %d" (was 0x101419c4) */

typedef int(__cdecl *W7nCountFn)(void);
typedef int(__cdecl *W7nNameFn)(int index, uint8_t *record);
typedef int(__cdecl *W7nRecordFn)(uint8_t *record);


#define DRIVER(i) Input_DriverOf(i)                        /* the drivers' kinds */
#define DEVICE(i) ((uint8_t *)&g_inputMaps.devices.record[(i)])
#define DEVICE_NAME(i) (g_inputMaps.devices.name[(i)])
#define DEVICE_DRIVER(i) (g_inputMaps.devices.driver[(i)])
#define DEVICE_OPEN(i) (g_inputMaps.devices.open[(i)])

/* The class bits of a character as the C library's isctype tests them (the table at [0x10159450] unless the
 * code page has multibyte characters). */
static uint32_t W7n_CharClass(char c, int mask)
{
    if (g_crtMbCurMax > 1)
        return (uint32_t)Crt_IsCType(c, mask);
    return (uint32_t)*(u16a *)(BYTES(((const uint8_t *)g_crtCtypeAt[0])) + (int)(uint8_t)c * 2) & (uint32_t)mask; /* unsigned index: 1.2 used the signed character */
}

// FUNCTION: HGSIM 0x1005366e
int __cdecl Input_AddDevice(const char *name)
{
    int d, i, count, slot;

    for (d = 0; d < 3; d++) {
        if (DRIVER(d) == 0)
            continue;
        count = Input_DriverCount(DRIVER(d));
        if (count == 0)
            continue;
        for (i = 0; i < count; i++) {
            slot = g_inputMaps.deviceCount;
            if (g_inputMaps.deviceCount >= 5) {
                Error_System(0x11, g_inputTextTooManyDevices, 0);
                return -1;
            }
            if (Input_DriverName(DRIVER(d), (uint32_t)i, DEVICE(slot)) != 0)
                continue;
            if (Str_CompareNoCase(g_inputMaps.devices.record[slot].name, name) != 0) {
                Input_DriverClose(DRIVER(d), DEVICE(slot));
                continue;
            }
            Str_Copy(DEVICE_NAME(slot), name);
            DEVICE_DRIVER(slot) = DRIVER(d);
            if (Str_CompareNoCase(g_inputMaps.devices.record[slot].name, g_inputNameJoystick1) == 0)
                g_inputMaps.joystick = g_inputMaps.deviceCount;
            g_inputMaps.deviceCount = g_inputMaps.deviceCount + 1;
            if (Input_DriverOpen(DEVICE_DRIVER(slot), DEVICE(slot)) != 0) {
                Error_FatalBox(0x70, 0, g_inputMaps.devices.record[slot].longName);
                DEVICE_OPEN(slot) = 0;
                return -1;
            }
            DEVICE_OPEN(slot) = 1;
            return slot;
        }
    }
    slot = g_inputMaps.deviceCount;
    g_inputMaps.deviceCount = g_inputMaps.deviceCount + 1;
    Str_Copy(DEVICE_NAME(slot), name);
    DEVICE_OPEN(slot) = 0;
    Error_FatalBox(0x6e, 0, (const char *)(name));
    return -1;
}

// FUNCTION: HGSIM 0x1005388b
int __cdecl Input_GetDevice(const char *name)
{
    int i, result;

    for (i = 0; i < g_inputMaps.deviceCount; i++) {
        if (Str_CompareNoCase(DEVICE_NAME(i), name) == 0)
            return DEVICE_OPEN(i) != 0 ? i : -1;
    }
    result = Input_AddDevice(name);
    if (Str_CompareNoCase(name, g_inputNameKeyboard) == 0) {
        if (result != -1)
            g_inputMaps.keyboard = result;
        else
            Error_System(0x11, g_inputTextKeyboardError, 0);
    }
    return result;
}

/* Input_ChannelIndex and Input_ButtonIndex: the device's channel (or button) name list and its count. */
static int W7n_FindChannel(int device, const char *name, int buttons, const char *format)
{
    const InputDevice *d;
    void **list;
    int i;

    if (W7n_CharClass(*name, 4) != 0)
        return Crt_AToI(name);
    if (device == -1)
        return -1;
    d = &g_inputMaps.devices.record[device];
    list = buttons ? d->buttonShort : d->channelShort;
    if (list == 0) {
        Error_System(0x11, (char *)format, name, g_inputLineNo, 0);
        return -1;
    }
    for (i = 0; i < (int32_t)(buttons ? d->buttonCount : d->channelCount); i++) {
        const char *entry = (const char *)list[i];

        if (entry != 0 && Str_CompareNoCase(entry, name) == 0)
            return i;
    }
    Error_FatalBox(0x6f, name, d->longName);
    return -1;
}

// FUNCTION: HGSIM 0x1005393a
int __cdecl Input_ChannelIndex(int device, const char *name)
{
    return W7n_FindChannel(device, name, 0, g_inputFormatNoChannelA);
}

// FUNCTION: HGSIM 0x10053a4f
int __cdecl Input_ButtonIndex(int device, const char *name)
{
    return W7n_FindChannel(device, name, 1, g_inputFormatNoChannelB);
}

// FUNCTION: HGSIM 0x10053b64
int __cdecl Input_ReadLine(char *buf, int n, CrtStream *stream)
{
    int content = 0;
    char *p;

    for (;;) {
        if (Stream_ReadLine(buf, n, stream) == 0)
            return 0;
        g_inputLineNo = g_inputLineNo + 1;
        for (p = buf; *p != 0; p++) {
            if (*p == '\n' || *p == '#') {
                *p = 0;
                break;
            }
            if (W7n_CharClass(*p, 8) == 0)
                content = 1;
        }
        if (content != 0)
            return 1;
    }
}

/* The dword at +4 of the channel table entry for `name` (Input_BindingByName), 0 when there is none. */
static const uint8_t *W7n_ChannelValue(const char *name)
{
    const InputBinding *entry = Input_BindingByName(name);

    return entry != 0 ? (const uint8_t *)entry->target : 0;
}

// FUNCTION: HGSIM 0x10053c40
uint8_t *__cdecl Input_AddAnalogSink(const InputBinding *src)
{
    char text[0x28];
    char *cut;
    InputSink *rec;
    int i;

    for (i = 0; i < g_inputMaps.sinkCount; i++) {
        if (g_inputMaps.sinks[i].id == src->target)
            return (uint8_t *)&g_inputMaps.sinks[i];
    }
    i = g_inputMaps.sinkCount;
    g_inputMaps.sinkCount = g_inputMaps.sinkCount + 1;
    if (g_inputMaps.sinkCount > 0x32) {
        Error_System(0x11, g_inputTextTooManySinks, g_inputLineNo, 0);
        return 0;
    }
    rec = &g_inputMaps.sinks[i];
    if (Crt_StrStr(src->name, g_inputSuffixDeltaA) != 0)
        rec->value = &rec->current;
    else
        rec->value = &rec->delta;
    rec->id = src->target;
    rec->range.u32 = (uint32_t)src->high - (uint32_t)src->low;
    rec->low.u32 = (uint32_t)src->low << 16;
    rec->shift = (uint8_t)src->flags;
    rec->scale.u32 = src->start << 16;
    rec->scale.u32 = rec->scale.u32 - rec->low.u32;
    rec->scale.u32 = rec->scale.u32 << 1;
    rec->scale.s32 = rec->scale.s32 / rec->range.s32;
    rec->scale.u32 = rec->scale.u32 - 0x10000u;
    rec->start = src->shift;
    rec->current.u32 = rec->scale.u32;

    Str_Copy(text, src->name);
    cut = Crt_StrStr(text, g_inputSuffixDeltaB);
    if (cut != 0)
        *cut = 0;
    Str_Cat(text, g_inputSuffixPlusA);
    rec->plus = W7n_ChannelValue(text);

    Str_Copy(text, src->name);
    cut = Crt_StrStr(text, g_inputSuffixDeltaC);
    if (cut != 0)
        *cut = 0;
    Str_Cat(text, g_inputSuffixMinusA);
    rec->minus = W7n_ChannelValue(text);

    Str_Copy(text, src->name);
    Str_Cat(text, g_inputSuffixSet);
    rec->set = W7n_ChannelValue(text);

    Str_Copy(text, src->name);
    Str_Cat(text, g_inputSuffixReset);
    rec->reset = W7n_ChannelValue(text);
    return (uint8_t *)rec;
}

// FUNCTION: HGSIM 0x10057c1a
void __cdecl Input_QueueKey(int key)
{
    uint16_t c = g_keyTable[key];

    if ((int16_t)c == 0) {
        c = (uint16_t)(int16_t)(int8_t)Replay_Value('Y', (uint32_t)Plat_KeyChar((uint32_t)key));   /* the replay test */
        c = (uint16_t)Crt_ToLower((int16_t)c);
    }
    if ((int16_t)c == 0)
        return;
    if ((Replay_Value('X', (uint32_t)Plat_KeyState(0x11)) & 0x1000) != 0)
        c |= 0x100;
    if ((Replay_Value('X', (uint32_t)Plat_KeyState(0x12)) & 0x1000) != 0)
        c |= 0x400;
    if ((Replay_Value('X', (uint32_t)Plat_KeyState(0x10)) & 0x1000) != 0)
        c |= 0x200;
    g_keyQueue[g_keyRing.tail] = c;
    g_keyRing.tail = g_keyRing.tail + 1;
    if (g_keyRing.tail == 0x40) {
        g_keyRing.tail = 0;
    } else if (g_keyRing.tail == g_keyRing.head) {
        g_keyRing.head = g_keyRing.head + 1;
        if (g_keyRing.head == 0x40)
            g_keyRing.head = 0;
    }
}
