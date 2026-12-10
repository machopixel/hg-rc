#include "weapon_fire.h"
#include "../data/scenenode.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../world/bits_of.h"
#include "../ai/weapon_select.h"
#include "weapon_set.h"
#include "weapon_check.h"
#include "../gear/sound_pan.h"
#include "../sound/mono_show.h"
#include "obj_box.h"
#include "../misc/fx_spawn.h"
#include "../ai/ai_state_2.h"
#include "../data/weapons.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../fx/fx_spawn_2.h"
#include "../sound/radio_send.h"
#include "../sound/sound_pan.h"
#include "weapon_select.h"
static const char g_strAFXWPMTYB[12] = "AFXWPMTY";  /* AFXWPMTY (was 0x1015244c) */
static const char g_strAFXWPMTY[12] = "AFXWPMTY";  /* AFXWPMTY (was 0x10152440) */

/* A weapon kind's firing routine (WeaponDef +4) by name: it fires one round of weapon from slot and returns the
   rounds used; 0 for the empty number (the original called the DLL's jump thunks). */
/* A weapon kind's per-frame routine (WeaponDef +0) by name. Every kind of the data has 0 there, so there is no
   routine to name yet; a number this does not know calls nothing. */
void __cdecl Weapon_Tick(WeaponTickRt routine, UnitPtr obj, const uint8_t *weapon, WSlotPtr slot)
{
    (void)obj, (void)weapon, (void)slot;
    switch (routine.id) {
    default:
        break;
    }
}

int __cdecl Weapon_Fire(WeaponFireRt routine, UnitPtr obj, const uint8_t *weapon, WSlotPtr slot)
{
    switch (routine.id) {
    case RT_Weapon_LaunchMissile:
        return Weapon_LaunchMissile(obj, weapon, slot);
    case RT_Weapon_FireShot:
        return Weapon_FireShot(obj, weapon, slot);
    }
    return 0;
}

#define W10D_OBJ(u) (u)->unit
#define W10D_CTL(u) (W10D_OBJ(u))->control
#define W10D_SLOT(u, i) WSLOT_AT((u)->slots, (uint32_t)(i))
#define W10D_NOW() ((s32a)g_simTime)

/* one of the trigger bytes +0x28..+0x2b of the controls held */
static int W10d_TriggerHeld(GearPtr u)
{
    return (W10D_CTL(u))->at028 != 0 || (W10D_CTL(u))->at029 != 0 || (W10D_CTL(u))->at02a != 0 ||
           (W10D_CTL(u))->at02b != 0;
}

/* the selected slot fired from trigger byte k (0x29..0x2b): flag 1 of +0x560 once, Weapon_SelectGroup and the fire sound */
static void W10d_Group(GearPtr u, int group)
{
    if ((u->stateFlags & 1) == 0) {
        u->stateFlags |= 1;
        if (Weapon_SelectGroup(u, group) != 0)
            Weapon_ForEachSelected(u);
    }
}

#ifndef W10F_KEEP_SEL
#define W10F_KEEP_SEL 1
#endif

// FUNCTION: HGSIM 0x100d4590
// FUNCTION: HGSIM12 0x100ba550
void __cdecl Weapon_Handle(GearPtr u)
{
    NodePtr tbl = (W10D_OBJ(u))->node;
    WSlotPtr slot;
    const WeaponDef *weapon;
    int i;

    if (u->mode.u32 != 2)
        return;
    u->at508 = u->selectedSlot.u32;
    if ((W10D_CTL(u))->at02d != 0) {
        if (g_weaponFire.armed != 0) {
            g_weaponFire.armed = 0;
            Radio_SendOrder(0x21, 1);
        } else {
            g_weaponFire.armed = 1;
            Radio_SendOrder(0x21, 0);
        }
    }

    if ((u->stateFlags & 0x4000) != 0) {
        Weapon_ToggleLink(u);
    } else if (u->selectedSlot.s32 != -1) {
        slot = W10D_SLOT(u, u->selectedSlot.u32);
        if (g_weaponFire.armed == 0 && (W10D_OBJ(u))->number.u32 == g_playerSelf && (W10D_CTL(u))->at02c == 0) {
            (W10D_CTL(u))->at028 = (W10D_CTL(u))->at026;
            (W10D_CTL(u))->at026 = 0;
        }
        if ((W10D_CTL(u))->at028 != 0) {
            if ((u->stateFlags & 1) == 0) {
                u->stateFlags |= 1;
                Weapon_ForEachSelected(u);
            }
        } else if ((W10D_CTL(u))->at02e != 0) {
            if ((u->stateFlags & 1) == 0) {
                u->stateFlags |= 1;
                Weapon_CheckLocks(u);
            }
            (W10D_CTL(u))->at02e = 0;
        } else if ((W10D_CTL(u))->at029 != 0) {
            W10d_Group(u, 0);
        } else if ((W10D_CTL(u))->at02a != 0) {
            W10d_Group(u, 1);
        } else if ((W10D_CTL(u))->at02b != 0) {
            W10d_Group(u, 2);
        } else if ((W10D_CTL(u))->at026 != 0) {
            if ((u->stateFlags & 1) == 0) {
                u->stateFlags |= 1;
                weapon = Weapon_Get((int32_t)(slot->weaponKind.u32));
                if (slot->state.u32 == 1) {
                    if (weapon->kind.u == 0x3d && slot->at020.s32 != -2)
                        u->flags |= 0x800;
                    if ((u->flags & 0x800) == 0)
                        slot->state.u32 = 2;
                    slot->at02c.u32 = weapon->ammoScale.u;
                    slot->at010.u32 = 0;
                    Ai_AimWeapon(slot, u);
                    if ((weapon->flags86.u & 1) != 0 && (u->stateFlags & 0x80) != 0) {
                        slot->at018 = (W10D_OBJ(u))->selection.u32 & 0xff;
                        slot->at01c = (W10D_OBJ(u))->selection.u32 & 0xf00;
                    } else {
                        slot->at01c = 0;
                        slot->at018 = 0;
                    }
                } else if ((W10D_OBJ(u))->number.u32 == g_playerSelf) {
                    if (slot->state.s32 == -1)
                        Sound_PlayNamedSlot((g_strAFXWPMTY), (uint32_t)-1000, 0, 5, 0x32);
                    else
                        Sound_PlayNamedSlot((g_strAFXWPMTYB), (uint32_t)-3000, 0, 5, 0x32);
                }
            }
        } else if ((u->stateFlags & 1) != 0) {
            u->stateFlags &= 0xfffe;
        }
    }

    for (i = 0; i < 8; i++) {
        int32_t t;

        slot = W10D_SLOT(u, i);
        if (slot->weaponKind.s32 < 0)
            continue;
        weapon = Weapon_Get((int32_t)(slot->weaponKind.u32));
        if (weapon->kind.u == 0x3d && (u->flags & 0x1000) != 0 && slot->at020.s32 != -2) {
            slot->state.u32 = 2;
            u->flags &= 0xefff;
        }
        if (weapon->tick.id != RT_NONE)
            Weapon_Tick(weapon->tick, W10D_OBJ(u), (const uint8_t *)weapon, slot);
        switch (slot->state.u32) {
        case 0:
            if (W10D_NOW() - slot->at010.s32 >= weapon->value54.i) {
                slot->state.u32 = 1;
                slot->at010.u32 = 0;
            }
            break;
        case 3:
            if (W10D_NOW() - slot->at010.s32 >= weapon->value54.i) {
                if (W10D_SLOT(u, u->selectedSlot.u32) == slot || W10d_TriggerHeld(u))
                    slot->state.u32 = 2;
                else
                    slot->state.u32 = 1;
                slot->at010.u32 = 0;
            }
            break;
        case 2:
            if (slot->at02c.s32 <= 0) {
                slot->at010.u32 = (uint32_t)W10D_NOW();
                slot->state.u32 = 0;
                slot->at02c.u32 = 0;
                break;
            }
            if (slot->at02c.u32 == weapon->ammoScale.u)
                g_weaponFire.missileFired = 1;
            t = ((s32a)g_frameTime) + slot->at010.s32;
            while (t >= weapon->value58.i && slot->at02c.s32 > 0) {
                int32_t used = 0;

                (W10D_OBJ(u))->at050 = u->mountNodes[slot->at11c];
                if (weapon->fire.id != RT_NONE)
                    used = Weapon_Fire(weapon->fire, W10D_OBJ(u), (const uint8_t *)weapon, slot);
                if (used == 0) {
                    u->stateFlags &= 0xfffe;
                    slot->at02c.u32 = 0;
                    continue;
                }
                /* 1.2 (0x100ba550) makes the slot that fires the current weapon, so the rest of a burst switches a
                   player who has just changed weapons back to the old one. Bug fix: not for the local player's gear;
                   computer gears keep 1.2's behaviour. W10F_KEEP_SEL 0
                   builds 1.2's line. */
#if W10F_KEEP_SEL
                if ((W10D_OBJ(u))->number.u32 != g_playerSelf)
#endif
                    u->selectedSlot.u32 = (uint32_t)i;
                if ((W10D_OBJ(u))->kind.u32 == 9)
                    Fx_SpawnShake(0x1e, u->unit);
                else if (U8(BYTES(tbl->name), 0) == 0x53 && weapon->value18.u != 0x1a)
                    Fx_SpawnShake(0x4c, u->unit);
                else
                    Fx_SpawnShake(weapon->value18.u, u->unit);
                slot->at02c.u32 -= (uint32_t)used;
                t -= weapon->value58.i;
                slot->at010.u32 = (uint32_t)t;
                if ((weapon->flags.u & 1) != 0 || (weapon->flags.u & 2) != 0) {
                    g_weaponFire.missileFired = 0;
                    u->atbf5[slot->at104] = 1;
                    if (weapon->sound2[0] != 0) {
                        uint32_t loud = (weapon->flags.u & 2) != 0 ? 0x432 : 0x32;

                        if ((W10D_OBJ(u))->number.u32 == g_playerSelf && g_ownMarkOn != 0) {
                            Sound_PlayNamedSlot((const char *)weapon->sound2, 0, 0, 5, loud);
                        } else {
                            float dx = (float)((double)g_camera->x - (double)(W10D_OBJ(u))->posX.f32);
                            float dy = (float)((double)g_camera->y - (double)(W10D_OBJ(u))->posY.f32);
                            float dz = (float)((double)g_camera->z - (double)(W10D_OBJ(u))->posZ.f32);

                            Sound_PlayAtPoint(dx, dy, dz, (const char *)weapon->sound2, (int)g_ownMarkOn, loud,
                                         u->unit);
                        }
                    }
                }
                if (slot->at02c.u32 == 0 && weapon->value20.u != 0 &&
                    ((W10D_CTL(u))->at026 != 0 || W10d_TriggerHeld(u))) {
                    slot->at010.u32 = (uint32_t)W10D_NOW();
                    slot->state.u32 = 3;
                    slot->at02c.u32 = weapon->ammoScale.u;
                    break;
                }
            }
            if (slot->state.u32 != 3)
                slot->at010.u32 = (uint32_t)t;
            break;
        }
    }
}
