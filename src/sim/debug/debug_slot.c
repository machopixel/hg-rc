#include "debug_slot.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../render/model_get.h"
#include "mono_clear.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../ai/ai_pick.h"
#include "../ai/unit_pick.h"
#include "unit_handle.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../ai/unit_find.h"
#include "../ai/unit_handle.h"
#include "../crt/crt_f_4.h"
#include "../gear/model_get.h"
#include "../world/obj_byte.h"
static const char g_monoFmtFmtFmtFmtDFmtDs[12] = "%%%d.%ds";  /* %%%d.%ds (was 0x1012dd94) */

// FUNCTION: HGSIM 0x10007ed5
void __cdecl Mono_ShowBlankWide(void)
{
    char width[0x2c];
    char line[0x2c];

    Crt_SPrintf(width, (g_monoFmtFmtFmtFmtDFmtDs), 0x28, 0x28);
    /* the first result is the format of the second */
    Crt_SPrintf(line, width, (g_strEmptyB));
    if (g_monoEnabled != 0)
        Mono_PutText(line, 0, 1, 0xf);
    if (g_monoEnabled != 0)
        Mono_PutText(line, 0, 2, 0xf);
    g_mono.countsSummary = 0;
}

// FUNCTION: HGSIM 0x10007f49
void __cdecl Mono_AddObjectTotals(MdlPtr obj)
{
    int32_t a = 0;
    int32_t b = 0;
    int n;

    Model_GetBlockOffsets(obj, &a, &b);
    g_mono.countObjects += 1;
    g_mono.countVertices += (uint32_t)a;
    g_mono.countPolygons += (uint32_t)b;
    n = Obj_ByteSize(obj);
    g_mono.countCurpolys += (uint32_t)n;
}

// FUNCTION: HGSIM 0x10010496
void __cdecl Debug_SlotAttack(int slot, int unused)
{
    int idx;
    (void)unused;
    if (slot >= 8)
        return;
    idx = Unit_FindBySlot(slot);
    if (idx == -1)
        return;
    if ((UNIT(idx)->gearRec)->mode.s32 != 2)
        return;
    g_callSlotStates[slot] = 2;
    Unit_HandleSelection(slot, (int16_t)(0xe));
}

// FUNCTION: HGSIM 0x100105cb
void __cdecl Debug_SlotState1(int slot, int unused)
{
    int idx;
    (void)unused;
    if (slot >= 8)
        return;
    idx = Unit_FindBySlot(slot);
    if (idx == -1)
        return;
    if ((UNIT(idx)->gearRec)->mode.s32 != 2)
        return;
    g_callSlotStates[slot] = 1;
    Unit_HandleSelection(slot, (int16_t)(3));
}

// FUNCTION: HGSIM 0x10010700
void __cdecl Debug_SlotState5(int slot, int unused)
{
    int idx;
    (void)unused;
    if (slot >= 8)
        return;
    idx = Unit_FindBySlot(slot);
    if (idx == -1)
        return;
    if ((UNIT(idx)->gearRec)->mode.s32 != 2)
        return;
    g_callSlotStates[slot] = 5;
    Unit_HandleSelection(slot, (int16_t)(8));
}
