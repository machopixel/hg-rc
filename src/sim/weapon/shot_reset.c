#include "../net/net_send.h"
#include "../world/bits_of.h"
#include "../util/hudobj_init.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/matchstats.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../crt/str_compare.h"
#include "../fx/effectslot_clear.h"
#include "shot_reset.h"

// FUNCTION: HGSIM 0x10021ac0
void __cdecl Shot_ResetAll(void)
{
    int i;

    for (i = 0; i < 0x200; i++) {
        ShotRecord *rec = &g_shots[i];

        rec->kind.u = 0xFFFFFFFFu;
        rec->node = 0;
        Shot_Reset(i);
    }
    for (i = 0; i < 0x100; i++) {
        EffectSlot *slot = &g_effectSlots[i];

        slot->object = 0;
        slot->follow = 0;
        slot->markIndex = 0xFFFFFFFFu;
        slot->code = 0xFFFFFFFFu;
        slot->owner = 0xFFFFFFFFu;
        EffectSlot_Clear(i);
    }
    g_missileView.from[2] = 0;
    g_missileView.from[1] = g_missileView.from[2];
    g_missileView.from[0] = g_missileView.from[1];
    g_missileView.word20 = 0;
    g_missileView.word24 = g_missileView.word20;
    g_missileView.angle = Float_OfBits((uint32_t)(u32a)(g_missileView.word24));
    g_missileView.started = 0;
    Mem_Fill(&g_matchStats, 0, sizeof(g_matchStats));
    Mem_Fill(g_w34Kills, 0, sizeof(g_w34Kills));   /* 1.2 (0x100186d0 / 0x1001cf11): its record holds the table */
}

// FUNCTION: HGSIM 0x10021c3c
void __cdecl Shot_Reset(int index)
{
    ShotRecord *rec = &g_shots[index];

    rec->vel[2].u = 0;
    rec->vel[1].u = 0;
    rec->vel[0].u = 0;
    rec->accel[2].u = 0;
    rec->accel[1].u = 0;
    rec->accel[0].u = 0;
    rec->value34.u = 0;
    rec->value30.u = 0;
    rec->value38.u = 0;
    rec->kindCopy.u = 0xFFFFFFFFu;
    rec->aim[0].u = 0;
    rec->aim[1].u = 0;
    rec->active.u = 0;
    rec->value4c.u = 0;
    rec->value5c.u = 0;
    rec->value58.u = 0;
    rec->watched.u = 0;
    rec->value64.u = 0xbf800000u;
    rec->weaponFlags.u = 0;
    rec->light.u = 0xFFFFFFFFu;
    rec->shade.u = 0xFFFFFFFFu;
    rec->value70.u = 0;
    rec->value74.u = 0;
    rec->value78.u = 0;
    rec->word7c = 0;
    rec->flags7e.u = 0;
    rec->value152.u = 0;
}
