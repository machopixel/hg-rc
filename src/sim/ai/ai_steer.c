#include "ai_steer.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "mono_show.h"
#include "../misc/group_for.h"
#include "image_load.h"
#include "menu_set.h"
#include "image_free.h"
#include "audio_mission.h"
#include "unit_anim.h"
#include "unit_pick.h"
#include "audio_get.h"
#include "../misc/fns.h"
#include "hud_draw.h"
#include "ai_state.h"
#include "ai_state_2.h"
#include "../libm/hg_math.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "entry_claim.h"
#include "group_for.h"
#include "target_flags.h"
static const double g_unitK180 = 180.0;  /* (was 0x10111130) */

/* The C library fmod of the DLL. */
#define W13_FMOD hg_fmod

/* Without a contact: block +8 = Ai_TurnStep(unit, limit) and the heading Ai_HeadingSpeed (its answer unused). */
static void W13_SteerFree(UnitPtr unit, float limit)
{
    if (Unit_ContactTest(unit) == 0) {
        unit->control->at008.f32 = Ai_TurnStep(unit, limit);
        (void)Ai_HeadingSpeed(unit);
    }
}

// FUNCTION: HGSIM 0x100139ff
void __cdecl Ai_SteerTo(UnitPtr unit, int16_t key)
{
    float limit, heading;
    int32_t order;

    Unit_SetTargetKey(unit, key);
    Unit_FallCheck(unit);
    limit = Unit_KeyRange(key);
    if (Unit_IsVehicleKind(unit->kind.s32) != 0) {
        order = unit->orderState.s16;
        if (order < 10 || order > 11)
            Unit_SetSpeed(unit, 0x457a0000u); /* 4000.0f */
        else
            Unit_RestoreSpeed(unit);
    }
    switch (unit->orderState.s16) {
    case 2:
        unit->control->at026 = 0;
        unit->control->at028 = 0;
        if (Unit_ContactTest(unit) == 0) {
            unit->control->at008.f32 = Ai_TurnStep(unit, limit);
            heading = Ai_HeadingSpeed(unit);
        } else {
            heading = Unit_HeadingError(unit);
        }
        Ai_FireTick(unit, Bits_OfFloat(heading));
        break;
    case 4:
        unit->at0e8.f32 = (float)W13_FMOD((double)unit->at0e8.f32 + g_unitK180, 360.0);
        if (unit->kind.s32 == 1 && (unit->gearRec->flags & 1) == 0) {
            unit->control->at056 = 1;
            unit->control->at008.u32 = 0x3c000000u; /* 1/128 */
            (void)Ai_HeadingSpeed(unit);
        } else if (Unit_ContactTest(unit) == 0) {
            unit->control->at008.u32 = 0x3c800000u; /* 1/64 */
            (void)Ai_HeadingSpeed(unit);
        }
        break;
    case 5:
        Unit_AnimTick(unit);
        W13_SteerFree(unit, limit);
        Nav_AddOwn(unit);
        break;
    case 6:
    case 7:
    case 8:
        Unit_AnimTick(unit);
        W13_SteerFree(unit, limit);
        break;
    case 13:
    case 14:
        W13_SteerFree(unit, limit);
        break;
    case 15:
        if (unit->coverEntry.s32 >= 0) {
            unsigned char *entry = Entry_Get(unit->coverEntry.s32);

            if (entry == 0 || Ai_CoverStep(unit, entry, (uint32_t *)(UADDR(unit, at228))) == 2)
                Unit_StartAction(unit, 5, 0x2201, 0);
        }
        break;
    default:
        if (unit->driver.s32 == 2 || (unit->driver.s32 == 3 && unit->owner.u32 == g_playerSelf))
            unit->control->at008.u32 = 0x3c4ccccdu; /* 0.0125f */
        break;
    }
}
