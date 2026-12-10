#include "../net/net_send.h"
#include "../util/hudobj_init.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../crt/str_compare.h"
#include "effectslot_clear.h"

// FUNCTION: HGSIM 0x10021be0
void __cdecl EffectSlot_Clear(int index)
{
    EffectSlot *rec = &g_effectSlots[index];

    rec->pos[2].u = 0;
    rec->pos[1].u = 0;
    rec->pos[0].u = 0;
    rec->timer = 0;
    rec->active = 0;
    rec->movedCamera = 0;
    rec->follow = 0;
}
