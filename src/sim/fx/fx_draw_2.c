#include "../ai/segment_compute.h"
#include "../data/fxrecord.h"
#include "fx_new.h"
#include "fx_switch.h"
#include "../misc/fns_1004.h"
#include "fx_free.h"
#include "../world/bits_of.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "fx_draw_2.h"
#include "../view/state.h"

#define RECORD(index) FX_AT(index)

// FUNCTION: HGSIM 0x10090e23
void __cdecl Fx_UpdateAll(void)
{
    int removed = 0;
    FxPtr node;
    int i;

    if (g_fxPool.first == 0 || g_frameTime == 0 || g_simRunning != 0)
        return;
    g_fxPool.listCount = 0;
    for (node = g_fxPool.first; node != 0; node = node->next) {
        g_fxPool.list[g_fxPool.listCount] = node->index;
        g_fxPool.listCount = g_fxPool.listCount + 1;
    }
    for (i = 0; i < (int32_t)g_fxPool.listCount; i++) {
        FxPtr record = RECORD(g_fxPool.list[i]);
        uint32_t fn = record->update;

        if (fn != 0 && Fx_Update(FxUpdateRt_Of(fn), record) == 0) {
            removed++;
            Fx_Free((int)record->index);
        }
    }
    g_fxCount = g_fxCount - (uint32_t)removed;
}

// FUNCTION: HGSIM 0x10090f17
void __cdecl Fx_DrawOne(unsigned index)
{
    /* 1.2 (0x10079eee): first notes (Camera_Mode() == 1) for the particle draws */
    if (W32_PARTICLES())
        g_w32_1014b58c = Camera_Mode() == 1;
    if (g_fxCount != 0 && index < g_fxPool.capacity && ((RECORD(index))->flags & 1) != 0) {
        FxPtr record = RECORD(index);

        Fx_Draw(FxDrawRt_Of(record->draw), record);
        /* 1.2: a particle type with Lock set marks its system (bit 2 of +0x10) */
        if (W32_PARTICLES() && g_w32_1011e700[record->type.u32].lock != 0)
            record->flags = (uint16_t)(record->flags | 4);
    }
}
