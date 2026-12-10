#include "../misc/debug_unit.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../debug/debug_fix.h"
#include "../sound/music_resume.h"
#include "../debug/model_add.h"
#include "../view/view.h"
#include "../sound/gdi_set.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "../debug/debug_slot.h"
#include "radio_expire.h"
#include "../debug/unit_handle.h"
#include "audio_get.h"
#include "game_shutdown.h"
#include "../misc/filerec_copy.h"
#include "ai_order.h"
#include "../sound/sdl_sound.h"
#include "../data/mono.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "target_flags.h"
#include "unit_aim.h"

// FUNCTION: HGSIM 0x100125a3
void __cdecl Unit_AimRayIf8(UnitPtr p)
{
    /* the original also tests for 5 and 2 first, which cannot change the outcome */
    if (p->kind.u32 == 8)
        Unit_AimRay(p);
}

// FUNCTION: HGSIM 0x10013dbd
void __cdecl Ai_StopAndAct(UnitPtr obj, int16_t value)
{
    if (Unit_IsVehicleKind((int32_t)obj->kind.u32) != 0)
        Unit_SetSpeed(obj, Bits_OfFloat(2000.0f));
    obj->control->at026 = 0;
    obj->control->at028 = 0;
    Ai_OrderStep(obj, (int16_t)(value));
}
