#include "hud_glitch_2.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"

#define TABLE(i) (g_hudShapeNames[(int32_t)(i)])

// FUNCTION: HGSIM 0x10062780
void __cdecl Hud_GlitchTick(void)
{
    UnitPtr object = PTRTAB(((s32a)g_playerSelf));
    /* Read up front like the original, even when no slot needs the value: a bad pointer faults here. */
    uint32_t kind = *(volatile u32a *)(GADDR(object->gearRec, cockpitLayout));
    int i;

    for (i = 0; i < 10; i++) {
        HudGlitchSlot *slot = &g_hudGlitch.slots[i];
        const uint32_t *pair = g_hudGlitchPairs[i];

        if (slot->active == 0) {
            if (slot->pending != 0) {
                slot->timer = (uint32_t)(Rand_Mod(3) + 1) * 0x5a;
                slot->active = 1;
                TABLE(pair[0]) = TABLE(pair[1] + slot->phase);
                slot->pending = 0;
            }
        } else {
            slot->timer = slot->timer - g_frameTime;
            if ((*(int32_t *)&slot->timer) <= 0) {
                slot->timer = 0;
                slot->active = 0;
                TABLE(pair[0]) = g_hudLabels[kind + g_language * 2u][pair[0]];
                slot->pending = 0;
            } else {
                (*(int32_t *)&slot->phase) = (int32_t)(slot->phase + 1u);
                (*(int32_t *)&slot->phase) = (*(int32_t *)&slot->phase) % 3;
                TABLE(pair[0]) = TABLE(pair[1] + slot->phase);
            }
        }
    }
}
