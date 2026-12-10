#include "../net/sky_set.h"
#include "../util/access.h"
#include "../world/node_free.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "palette_set_5.h"
#include "sky_set.h"

// FUNCTION: HGSIM 0x1003cb21
void __cdecl Sky_SetPhase(int index)
{
    int32_t second;

    if (((s32a)g_day.flag) != 1 || index == g_skyPhase)
        return;
    if ((*(s32a *)&g_entryBlock.word) == 1) {
        second = 0xb5;
        g_entryBlock.word = 0;
    } else {
        second = g_skyPhases[index].end;
    }
    if (g_day.phaseQuick == 2) {
        g_day.phaseQuick = (int32_t)(u32a)(((u32a)g_day.phaseQuick) + 1);
        second = 0x16a;
    }
    Palette_SetBase((uint32_t)g_skyPhases[index].start, second);
    g_skyPhase = (int32_t)(u32a)((uint32_t)index);
}
