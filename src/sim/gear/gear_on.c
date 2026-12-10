#include "../hud/hud_draw_9.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "gear_close.h"
#include "sound_play.h"
#include "../ai/entry_collect.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../weapon/damage_part.h"
#include "gear_close_2.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/state9.h"
#include "../crt/str_compare.h"
#include "gear_on.h"
#include "../sound/sound_play.h"
#include "../world/part_find.h"
static const char g_soundAFXINFD1[12] = "AFXINFD1";  /* AFXINFD1 (was 0x10145314) */

void(__cdecl *g_simDestroyObserver)(uint32_t killer, int32_t unitId, int32_t code, int32_t power);
const struct ShotRecord *g_simDestroyShot;

// FUNCTION: HGSIM 0x1006abf6
void __cdecl Gear_OnPartEvent(uint32_t a, GearPtr s, int32_t code)
{
    NodePtr block = (s->unit)->node;
    UnitPtr obj;
    int digit;
    char name[12];

    if (g_simDestroyObserver != 0)
        g_simDestroyObserver(a, (s->unit)->number.s32, code, g_simDestroyShot != 0 ? g_simDestroyShot->value70.i : -1);
    if ((s->unit)->kind.u32 == 1 && s->atbdb.u32 != 5 && (code == 2 || code == 3) && block->firstChild != 0 &&
        (block->firstChild)->firstChild != 0) {
        Part_FindHardpoint(s, -1, 0);
        if (code == 3) {
            Gear_CloseJumpJets(s);
            s->atc45 = 1;
        }
    }
    if (code == 0xa || code == 9 || code == 0xb || code == 0xd || code == 0xe || code == 0xf || code == 0x10)
        Gear_CloseWeapon(a, code, s);
    if ((s->unit)->kind.u32 == 9) {
        s->stateFlags |= 0x400;
        (s->unit)->effectNumber.u32 |= a & 0xffff;
        digit = Rand_Mod(3);
        Str_Copy(name, (const char *)((uint8_t *)g_soundAFXINFD1));
        name[7] = (char)(digit + 0x31);
        obj = s->unit;
        Sound_PlayAtPoint50B(Bits_OfFloat((float)((double)obj->posX.f32 - (double)g_camera->x)),
                     Bits_OfFloat((float)((double)obj->posY.f32 - (double)g_camera->y)),
                     Bits_OfFloat((float)((double)obj->posZ.f32 - (double)g_camera->z)),
                     (const char *)name, g_ownMarkOn, s->unit);
    } else {
        Damage_PartDestroyed(a, s, code, 0);
    }
}
