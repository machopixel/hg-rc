#include "../net/hud_save.h"
#include "../data/panelslot.h"
#include "../ai/clock_aux.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../core/clock_aux.h"
#include "../crt/str_compare.h"
#include "hud_save.h"

static void SaveAndReset(void *dst)
{
    Mem_Move(dst, (uint8_t *)&g_renderOptions, sizeof(g_renderOptions));
    g_renderOptions.pointsDrawn = 0;
    g_renderOptions.word08 = 0;
    g_renderOptions.submitOn = 1;
    g_renderOptions.lightLevel = 0xb00;
    g_renderOptions.forceSubmit = 1;
    g_renderOptions.flags = g_renderOptions.flags & 0xfffffffbu;
}

// FUNCTION: HGSIM 0x100787f4
void __cdecl Hud_SavePaneA(void *dst)
{
    SaveAndReset(dst);
}

// FUNCTION: HGSIM 0x10078857
void __cdecl Hud_SavePaneB(void *dst)
{
    SaveAndReset(dst);
}

#define SLOT(i) PSLOT(i)

// FUNCTION: HGSIM 0x1007df6c
int __cdecl Hud_ShowMessage(const char *text, const char *label, int ticks, int limit)
{
    int found = 0;
    int result = 0;
    int best = -1;
    int best_priority = 0x29a;
    int best_expiry = 0;
    int i = 0;

    while (!found) {
        if (SLOT(i)->inUse == 0) {
            best = i;
            found = 1;
            continue;
        }
        if (SLOT(i)->priority <= limit) {
            if (SLOT(i)->priority < best_priority) {
                best = i;
                best_priority = SLOT(i)->priority;
                best_expiry = SLOT(i)->expiry;
            } else if (SLOT(i)->priority == best_priority && best_expiry < SLOT(i)->expiry) {
                best = i;
                best_expiry = SLOT(i)->expiry;
            }
        }
        i++;
        if (i == 2)
            found = 1;
    }
    if (best != -1) {
        PanelSlot *slot = SLOT(best);

        result = 1;
        Str_CopyN(slot->text, text, 0xff);
        slot->text[0xff] = 0;
        slot->inUse = 1;
        slot->priority = limit;
        slot->expiry = (int32_t)(Clock_GameElapsed() + ticks);
        if (label != 0 && *label != 0)
            Str_Copy(slot->font, label);
        else
            Str_Copy(slot->font, g_statusText);
    }
    return result;
}
