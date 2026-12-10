#include "../misc/debug_unit.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "debug_fix.h"
#include "../sound/music_resume.h"
#include "model_add.h"
#include "../view/view.h"
#include "../sound/gdi_set.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "debug_slot.h"
#include "../ai/radio_expire.h"
#include "unit_handle.h"
#include "../ai/audio_get.h"
#include "../ai/game_shutdown.h"
#include "../misc/filerec_copy.h"
#include "../ai/ai_order.h"
#include "../sound/sdl_sound.h"
#include "../data/mono.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../ai/unit_handle.h"
#include "debug_unit.h"
#include "../menu/menu_fill.h"
#include "../ai/unit_slot.h"

// FUNCTION: HGSIM 0x10010aa0
void __cdecl Debug_UnitMode5(void)
{
    int v = Debug_FixUnitMode((int)g_debugUnitMode);

    if (v >= 0)
        Debug_SlotState5(v, 0);
}

// FUNCTION: HGSIM 0x10010aec
void __cdecl Debug_SelectSlot4(void)
{
    if (Unit_SlotUsable(4) != 0)
        Unit_HandleSelection(4, (int16_t)(5));
}

// FUNCTION: HGSIM 0x10010b65
void __cdecl Debug_UnitMode1(void)
{
    int v = Debug_FixUnitMode((int)g_debugUnitMode);

    if (v >= 0)
        Debug_SlotState1(v, 0);
}
