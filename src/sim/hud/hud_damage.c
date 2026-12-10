#include "hud_damage_2.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "hud_glitch_2.h"
#include "hud_draw_9.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/bits_of.h"
#include "../weapon/damage_part.h"
#include "hud_draw_4.h"
#include "hud_draw_2.h"
#include "../data/hud.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "hud_draw_19.h"

// FUNCTION: HGSIM 0x100622f0
void __cdecl Hud_DrawMap(GearPtr obj, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5,
                          uint32_t a6)
{
    (void)a2;
    if (g_hudMap == 0)
        return;
    if (obj->damageFlash != 0)
        Hud_DamageFlicker();
    if (g_hudMarks.shot.active != 0)
        Hud_DrawTargetMark();
    if (g_hudMapToggle != 0)
        Hud_DrawCompass(Float_OfBits(a1), Float_OfBits(a3));
    if (g_hudObjectsA != 0) {
        Hud_DrawAimLabel(GPTR(obj), Float_OfBits(a4), Float_OfBits(a5), Float_OfBits(a6));
        if (g_hudMarks.targetMarks != 0)
            Hud_DrawWeaponArc(obj);
    }
    if (g_hudObjectsB != 0)
        Hud_DrawMarkers(obj);
}

// FUNCTION: HGSIM 0x10062956
void __cdecl Hud_DamageFlicker(void)
{
    GearPtr block = UNIT(g_playerSelf)->gearRec;
    uint32_t level = block->damageFlash;
    int32_t i;

    switch (level) {
    case 1:
        g_hudGlitch.chance = 0xa;
        g_hudGlitch.count = 2;
        break;
    case 2:
        g_hudGlitch.chance = 0x32;
        g_hudGlitch.count = 4;
        break;
    case 3:
        g_hudGlitch.chance = 0x64;
        g_hudGlitch.count = 0xa;
        break;
    default:
        return;
    }
    if (Rand_Mod(0x64) < (int32_t)g_hudGlitch.chance) {
        for (i = 0; i < (int32_t)g_hudGlitch.count; i++)
            g_hudGlitch.slots[Rand_Mod(0xa)].pending = 1;
    }
    Hud_GlitchTick();
}
