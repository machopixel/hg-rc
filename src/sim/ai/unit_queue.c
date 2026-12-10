#include "image_free.h"
#include "../data/units.h"
#include "image_load.h"
#include "../world/str_compare.h"
#include "../crt/heap_free.h"
#include "../util/access.h"
#include "anim_record.h"
#include "unit_pick.h"
#include "unit_anim.h"
#include "../hud/ai_choose.h"
#include "../world/keyboard_flush.h"
#include "target_step.h"
#include "../data/radio.h"
#include "../data/strings9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x1001555c
void __cdecl Unit_QueueAction(UnitPtr obj, int16_t a, int16_t b)
{
    if (obj->at198 == 0) {
        Unit_StartAction(obj, a, b, 0);
    } else {
        obj->at180[obj->at198] = (uint32_t)(uint16_t)a | ((uint32_t)(uint16_t)b << 16);
    }
}

// FUNCTION: HGSIM 0x100159cf
void __cdecl Unit_SetTargetStep(UnitPtr obj, int16_t value)
{
    int has_bit8 = 0;

    if ((value & 0x100) != 0)
        has_bit8 = 1;
    obj->selection.s32 = value;
    Target_Step(obj, 1, 1);
    if (obj->selection.s32 == obj->navMark.s32)
        Target_Step(obj, 1, 1);
    if (has_bit8 == 1)
        obj->orderKey.u16 = obj->navSelection.u16;
    else
        obj->orderKey.u16 = obj->selection.u16;
}
