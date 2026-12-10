#include "audio_mission.h"
#include "../data/units.h"
#include "hudobj_fill.h"
#include "../debug/debug_fix.h"
#include "../sound/music_resume.h"
#include "../gear/model_set.h"
#include "../world/model_get.h"
#include "../misc/fx_spawn.h"
#include "../util/access.h"
#include "menu_set.h"
#include "../sound/menu_set.h"
#include "radio_expire.h"
#include "ai_state_2.h"
#include "../misc/menu_key.h"
#include "../data/mono.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x1001403a
int __cdecl Unit_SetTargetKey(UnitPtr obj, short value)
{
    obj->selection.s32 = value;
    return Unit_ApplySelection(obj) > 0;
}
