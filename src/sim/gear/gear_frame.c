#include "gear_frame.h"
#include "../data/gameconfig.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../net/hud_save.h"
#include "gear_defs.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "../sound/mono_clear.h"
#include "sound_pan.h"
#include "sound_play.h"
#include "../ai/unit_pick.h"
#include "../weapon/obj_box.h"
#include "../misc/fns_1004.h"
#include "anim_pick.h"
#include "../weapon/damage_part.h"
#include "gear_eject.h"
#include "../weapon/gear_explode.h"
#include "../hud/hud_draw_9.h"
#include "../fx/vec_length.h"
#include "obj_tree.h"
#include "../hud/hud_draw.h"
#include "../hud/hudobj_replay.h"
#include "../ai/ai_aim_2.h"
#include "../ai/target_step.h"
#include "../ai/ai_state_2.h"
#include "../ai/hud_draw_2.h"
#include "../misc/fns_100d.h"
#include "../weapon/weapon_fire.h"
#include "gearflags_bit10.h"
#include "../hud/render_submit.h"
#include "../ai/weapon_select_2.h"
#include "../libm/hg_math.h"
#include "../files/crt_f.h"
#include "../data/keys.h"
#include "../data/effects.h"
#include "../data/mono.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../ai/target_flags.h"
#include "../ai/target_next.h"
#include "../ai/target_step_3.h"
#include "../crt/crt_f_4.h"
#include "../debug/mono_show_5.h"
#include "anim_setup_2.h"
#include "gear_break.h"
#include "gear_explode.h"
#include "gear_reset_2.h"
#include "../hud/hud_save.h"
#include "../input/force_request12.h"
#include "../misc/misc_stubs.h"
#include "../sound/radio_send.h"
#include "../sound/sound_pan.h"
#include "../sound/sound_play.h"
#include "../util/math_atan.h"
#include "../util/vec_length.h"
#include "../weapon/weapon_select_2.h"
#include "../weapon/weapon_set_3.h"
static const char g_strAFXHGJJTB[12] = "AFXHGJJT";  /* AFXHGJJT (was 0x10145494) */
static const char g_strAFXHGJJT[12] = "AFXHGJJT";  /* AFXHGJJT (was 0x1014547c) */
static const char g_strAFXHGJJF[12] = "AFXHGJJF";  /* AFXHGJJF (was 0x10145488) */
static const char g_strAFXHDWPS_30[12] = "AFXHDWPS";  /* AFXHDWPS (was 0x10145470) */
static const float g_unitKThrottleSide = 0.75f;  /* 0.75 (was 0x1012b6cc) */
static const float g_unitKThrottleFastB = 1.10000002f;  /* 1.1 (was 0x1012b780) */
static const float g_unitKThrottleFast = 0.550000012f;  /* 0.55 (was 0x1012b77c) */
static const float g_unitKOneB = 1.0f;  /* (was 0x1012b79c) */
static const float g_unitKMinusOne = -1.0f;  /* (was 0x1012b798) */
static const float g_unitKMinus180 = -180.0f;  /* (was 0x1012b794) */
static const float g_unitKFourB = 4.0f;  /* (was 0x1012b7a0) */
static const float g_unitK80 = 80.0f;  /* (was 0x1012b770) */
static const float g_unitK360B = 360.0f;  /* (was 0x1012b790) */
static const float g_unitK2Point5 = 2.5f;  /* (was 0x1012b6c0) */
static const float g_unitK180B = 180.0f;  /* (was 0x1012b778) */
static const float g_unitK1024 = 1024.0f;  /* (was 0x1012b774) */
static const double g_unitK0Point015625C = 0.015625;  /* (was 0x1012b768) */
static const float g_unitK0Point015625B = 0.015625f;  /* (was 0x1012b6bc) */
static const double g_unitK0Point0125 = 0.0125;  /* (was 0x1012b788) */
static const double g_unitK0Point0078125 = 0.0078125;  /* (was 0x1012b760) */

/* fabs and sprintf. */
#define W14U_FABS hg_fabs

/* The unit and its control block, read again at every use as the original does. */
#define W14U_UNIT (rec)->unit
#define W14U_BLK (W14U_UNIT)->control
/* The x87 "equal" flag of fcomp: equal or unordered. */
#define W14U_EQ(a, b) (!((a) < (b)) && !((a) > (b)))
/* Word +0x562 bits 0x60e (legs or engine broken) or +0xc3d: the gear cannot drive. */
#define W14U_STUCK() (((rec)->flags & 0x60e) != 0 || (rec)->noShotCount != 0)
#define W14U_OWNED() ((W14U_UNIT)->driver.s32 == 3 && (W14U_UNIT)->owner.u32 == g_playerSelf)

/* The control requests of the block, each cleared after it is handled (two clear the wrong byte, as the original). */
static void W14U_Requests(GearPtr rec, int player)
{
    if (W14U_BLK->at04c != 0) {
        rec->at4d8.u32 = g_simTime + 0x16a;
        rec->mode.u32 = 7;
        W14U_BLK->at04c = 0;
    }
    if (W14U_BLK->at047 != 0)
        Weapon_SetGroupOfSelected(0);
    else if (W14U_BLK->at048 != 0)
        Weapon_SetGroupOfSelected(1);
    else if (W14U_BLK->at049 != 0)
        Weapon_SetGroupOfSelected(2);
    else if (W14U_BLK->at04a != 0)
        Weapon_SetGroupOfSelected(3);
    else if (W14U_BLK->at04b != 0)
        Weapon_SetGroupOfSelected(4);
    if (W14U_BLK->at031 != 0) {
        Target_Step(rec->unit, 1, 0);
        W14U_BLK->at031 = 0;
    }
    if (W14U_BLK->at032 != 0) {
        Target_Step(rec->unit, 0xffffffffu, 0);
        W14U_BLK->at032 = 0;
    }
    if (W14U_BLK->at033 != 0) {
        Target_Step(rec->unit, 0, 0);
        W14U_BLK->at033 = 0;
    }
    if (W14U_BLK->at034 != 0) {
        Target_StepSelection(W14U_UNIT, 1, 8);
        W14U_BLK->at034 = 0;
    }
    if (W14U_BLK->at035 != 0) {
        Target_StepSelection(W14U_UNIT, -1, 8);
        W14U_BLK->at035 = 0;
    }
    if (W14U_BLK->at036 != 0) {
        Target_StepSelection(W14U_UNIT, 0, 8);
        W14U_BLK->at035 = 0;
    }
    if (W14U_BLK->at03c != 0) {
        Target_NextVisible();
        W14U_BLK->at03c = 0;
    } else if (player && (rec->atbcb & 1) != 0) {
        if (g_radarKind1 == 0) {
            g_playerFrame.radarStarted = 0;
        } else if (g_playerFrame.radarStarted == 0) {
            Target_NextVisible();
            g_playerFrame.radarStarted = 1;
        }
    }
    if (W14U_BLK->at038 != 0) {
        Target_StepCurrentAlt(1);
        W14U_BLK->at038 = 0;
    }
    if (W14U_BLK->at039 != 0) {
        Target_StepCurrentAlt(0xffffffffu);
        W14U_BLK->at039 = 0;
    }
    if (W14U_BLK->at03a != 0) {
        Target_StepCurrentBy(1);
        W14U_BLK->at03a = 0;
    }
    if (W14U_BLK->at03b != 0) {
        Target_StepCurrentBy(0xffffffffu);
        W14U_BLK->at03b = 0;
    }
    if (W14U_BLK->at03d != 0)
        W14U_BLK->at03d = 0;
    if (W14U_BLK->at03f != 0) {
        Target_StepSelection(W14U_UNIT, 1, 0x10008);
        W14U_BLK->at03f = 0;
    }
    if (W14U_BLK->at040 != 0) {
        Target_StepCurrentNav(1);
        W14U_BLK->at040 = 0;
    }
    if (W14U_BLK->at041 != 0) {
        Target_StepCurrentNav(0xffffffffu);
        W14U_BLK->at041 = 0;
    }
    if (W14U_BLK->at042 != 0) {
        Target_StepCurrentNav(0);
        W14U_BLK->at041 = 0;
    }
    if (W14U_BLK->at043 != 0) {
        Target_StepCurrent(1);
        W14U_BLK->at043 = 0;
    }
    if (W14U_BLK->at044 != 0) {
        Target_StepCurrent(0xffffffffu);
        W14U_BLK->at044 = 0;
    }
    if (W14U_BLK->at045 != 0) {
        Target_StepCurrent(0);
        W14U_BLK->at044 = 0;
    }
    if (W14U_BLK->at037 != 0) {
        Target_TakePending();
        W14U_BLK->at037 = 0;
    }
}

/* A boost or gear request of the player: the engine rate +0x78 / +0x7c and the block's +8 / +0x25. */
static void W14U_Gear(GearPtr rec, int player, uint8_t dir, uint32_t clear)
{
    W14U_BLK->at059 = dir;
    rec->posY.target.f32 = (float)(((double)g_unitK0Point015625B) * (double)rec->at500.f32 + ((double)g_unitK0Point015625B));
    rec->posY.value.u32 = rec->posY.target.u32;
    CBYTES(W14U_BLK)[clear] = 0;
    W14U_BLK->at008.u32 = 0x3c800000u;
    W14U_BLK->at025 = 1;
    if (player)
        g_playerFrame.unitReady = 1;
}

/* The throttle and engine rate of a running unit the player controls (or any in single player). */
static void W14U_Drive(GearPtr rec, int player)
{
    W14U_Requests(rec, player);
    if ((W14U_UNIT->selection.u32 & 0x1000) == 0)
        Unit_ApplySelection(W14U_UNIT);
    Weapon_AimState(rec);
    if ((W14U_FABS((double)W14U_BLK->at010.f32) >= ((double)g_unitKTinyD) || g_keyFlag28 != 0) &&
        rec->turretMode.u32 != 0)
        W14U_BLK->at046 = 1;
    if (W14U_BLK->at046 != 0) {
        if (rec->atc35 == 0) {
            rec->turretMode.u32 = 6;
            Sound_PlayNamedSlot((g_strAFXHDWPS_30), 0, 0, 5, 0x32);
        } else if (rec->turretMode.u32 == 0) {
            rec->turretMode.u32 = 1;
            if (W14U_UNIT->number.u32 == g_playerSelf)
                Radio_SendOrder(2, 1);
        } else {
            rec->turretMode.u32 = 0;
        }
    }
    W14U_BLK->at046 = 0;
    if (W14U_UNIT->driver.s32 == 0 && rec->turretMode.u32 == 0)
        W14U_BLK->at00c.u32 = W14U_BLK->at010.u32;
    if (W14U_STUCK())
        W14U_BLK->at00c.u32 = 0;
    if (W14U_UNIT->driver.s32 == 0)
        Gear_NavMarks(rec);
    if (!W14U_STUCK()) {
        rec->posY.target.f32 = (float)((double)W14U_BLK->at008.f32 * (double)rec->at500.f32 + ((double)g_unitK0Point015625B));
        if (player) {
            if (W14U_BLK->at05a != 0)
                W14U_BLK->at059 ^= 1;
            if (g_playerFrame.unitReady != 0) {
                rec->posY.target.u32 = 0x3c800000u;
                rec->posY.value.u32 = 0x3c800000u;
                W14U_BLK->at008.u32 = 0;
                W14U_BLK->at025 = 1;
                if (player)
                    g_playerFrame.unitReady = 0;
            }
            if (W14U_BLK->at050 != 0) {
                W14U_BLK->at059 = 0;
                rec->posY.target.f32 = (float)((double)rec->at500.f32 * g_unitK0Point0078125 + g_unitK0Point015625C);
                rec->posY.value.u32 = rec->posY.target.u32;
                W14U_BLK->at050 = 0;
                W14U_BLK->at008.u32 = 0x3c000000u;
                W14U_BLK->at025 = 1;
                if (player)
                    g_playerFrame.unitReady = 1;
            } else if (W14U_BLK->at051 != 0) {
                W14U_Gear(rec, player, 1, 0x51);
            } else if (W14U_BLK->at052 != 0) {
                W14U_Gear(rec, player, 0, 0x50);
            } else if (W14U_BLK->at053 != 0) {
                W14U_Gear(rec, player, 1, 0x51);
            }
        }
    } else {
        W14U_BLK->at008.u32 = 0;
        rec->posY.target.u32 = 0;
    }
    if (W14U_UNIT->driver.s32 != 2 && !W14U_OWNED() && W14U_EQ((double)rec->posY.target.f32, ((double)g_unitK0Point015625B)) &&
        rec->noShotCount == 0 &&
        (W14U_FABS((double)W14U_BLK->at00c.f32) >= ((double)g_unitKTinyD) || g_keyFlag28 != 0) &&
        (rec->flags & 0x60e) == 0)
        rec->posY.target.u32 = 0x3c900000u;
}

/* The block's throttle +0xc scaled by the unit kind: / 1024 times 180 (kinds 8, 2), else times 90 and the factor. */
static float W14U_Throttle(GearPtr rec, int32_t kind, void *side2, void *fast, void *slow)
{
    double t = (double)W14U_BLK->at00c.f32 / ((double)g_unitK1024);

    if (kind == 8 || kind == 2)
        return (float)(t * ((double)g_unitK180B));
    if (kind == 1 && W14U_UNIT->driver.s32 == 2)
        return (float)(t * ((double)g_unitK90B) * ((double)*(f32o *)(side2)));
    if ((rec->atbd3 & 0x200) != 0)
        return (float)(t * ((double)g_unitK90B) * ((double)*(f32o *)(fast)));
    if (slow == 0)
        return (float)(t * ((double)g_unitK90B));
    return (float)(t * ((double)g_unitK90B) * ((double)*(f32o *)(slow)));
}

/* Wraps an angle of more than 180 or less than -180 degrees by 360. */
static float W14U_Wrap(float a)
{
    if (a > g_unitK180B)
        return (float)-(((double)g_unitK360B) - (double)a);
    if (!(a >= g_unitKMinus180))
        return (float)(((double)g_unitK360B) + (double)a);
    return a;
}

/* The auto-turn of the player towards the heading kept in [0x10179cdc]. */
static void W14U_AutoTurn(GearPtr rec)
{
    float a = W14U_UNIT->heading.f32, aw, b, d;

    a = W14U_Wrap(a);
    aw = a;
    if (g_playerFrame.steerHeading > g_unitK180B || !(g_playerFrame.steerHeading >= g_unitKMinus180))
        g_playerFrame.steerHeading = W14U_Wrap(g_playerFrame.steerHeading);
    b = g_playerFrame.steerHeading;
    if (aw > g_unitK90B && !(b >= g_unitKMinus90))
        a = (float)-(((double)g_unitK360B) - (double)a);
    else if (b > g_unitK90B && !(aw >= g_unitKMinus90))
        a = (float)(((double)g_unitK360B) + (double)a);
    d = (float)((double)a - (double)g_playerFrame.steerHeading);
    if (rec->ramp04.value.f32 > g_unitKMinusOne && !(rec->ramp04.value.f32 >= g_unitKOneB)) {
        rec->posZ.target.u32 = 0;
        rec->posZ.value.u32 = 0;
        rec->ramp04.target.u32 = 0;
        rec->ramp04.value.u32 = 0;
        g_playerControls.torsoPanReset = 1;
        W14U_BLK->at004.u32 = 0;
        g_keyFlag28 = 0;
        return;
    }
    if (rec->ramp04.value.f32 > g_unitKTinyD)
        rec->posZ.target.u32 = (rec->flags & 1) != 0 ? 0x41c80000u : 0x425c0000u;
    else
        rec->posZ.target.u32 = (rec->flags & 1) != 0 ? 0xc1c80000u : 0xc25c0000u;
    if (!W14U_EQ((double)d, ((double)g_moveKZero))) {
        rec->ramp04.target.f32 = (float)((double)rec->ramp04.value.f32 - (double)d);
        rec->ramp04.value.u32 = rec->ramp04.target.u32;
    }
}

// FUNCTION: HGSIM 0x10070eb5
void __cdecl Gear_FrameUpdate(GearPtr rec)
{
    int player;
    int32_t kind;
    float pitch = 0.0f, throttle, speed, lean, f;      /* pitch: 1.2 sets its [ebp-0x18] to 0 at the start */
    double t;
    char text[40];

    if ((rec->stateFlags & 0x200) != 0)
        return;
    player = W14U_UNIT->number.u32 == g_playerSelf;
    kind = W14U_UNIT->kind.s32;
    if (rec->mode.s32 == 2) {
        Weapon_Handle(rec);
        if (W14U_BLK->at02c != 0 && player && W14U_BLK->at028 != 0)
            Weapon_SelectNextOwn();
    }
    if (g_debugKillSystem >= 0 && g_debugKillKind >= 0 && W14U_UNIT->number.u32 == g_playerSelf) {
        Damage_PartHit(-1, rec, g_debugKillKind, g_debugKillSystem, 0);
        g_debugKillSystem = -1;
    }
    if (W14U_UNIT->driver.s32 == 2 || W14U_OWNED())
        Unit_AiTick(W14U_UNIT);
    else if (g_monoEnabled != 0)
        Mono_ShowPage();
    if ((g_netActive == 0 || W14U_OWNED() || player) && rec->mode.s32 == 2)
        W14U_Drive(rec, player);
    Anim_PickForUnit(W14U_UNIT);

    /* the jump jets */
    if (rec->at510.s32 == -2 && W14U_BLK->at04d != 0) {
        rec->at510.u32 = 0x2d4;
        rec->at514.u32 = 10;
        rec->at540.f32 = (float)(((double)g_moveKThree) * (double)g_gravity);
    }
    if (rec->at510.s32 >= 0 && rec->at514.u32 != 0 && (W14U_BLK->jumpjetEnabled != 0 || rec->at518 != 0) &&
        rec->mode.s32 == 2) {
        rec->at518 = 1;
        if (player && rec->at510.s32 == 0x2d4) {
            Sound_PlayNamedFlags((g_strAFXHGJJT), 0, 0, 5, 0x150);
            Sound_PlayNamedSlot((g_strAFXHGJJF), 0, 0, 5, 0x32);
        }
        if (g_playerFrame.viewOn == 0 || !player)
            rec->at510.u32 -= g_frameTime;
        if (rec->at510.s32 <= 0) {
            Sound_StopByName((g_strAFXHGJJTB));
            rec->at510.u32 = 0x2d4;
            rec->at514.u32 -= 1;
            rec->at518 = 0;
        }
    }

    /* the forward speed +0x38 */
    if ((rec->flags & 1) != 0 || rec->at518 != 0) {
        if (rec->at510.s32 > 0 && rec->at518 != 0)
            Gear_UpdateHardpoints(GPTR(rec));
        W14U_UNIT->at088 &= 0xfffffffbu;
        W14U_UNIT->at088 &= 0xfffffffeu;
        t = (double)rec->posX.value.f32 * ((double)g_moveK6) * ((double)g_moveKTwo);
        pitch = (float)t;
        if (W14U_FABS(t) >= ((double)g_unitKTinyD) || (player && rec->at500.f32 > g_unitKTinyD)) {
            if (pitch > g_unitK80)
                pitch = 80.0f;
            throttle = W14U_Throttle(rec, kind, (void *)&g_unitKThrottleSide, (void *)&g_unitKThrottleFast, (void *)&g_moveKHalf);
            f = Math_SinTable((float)((double)pitch + ((double)g_unitK90B)));
            rec->posZ.target.f32 = (float)((double)throttle * (double)f);
        } else {
            rec->posZ.target.u32 = 0;
        }
    } else if ((W14U_UNIT->at088 & 4) == 0) {
        t = (double)rec->posX.value.f32 * ((double)g_moveK6);
        pitch = (float)t;
        if (!W14U_EQ(t, ((double)g_moveKZero)) || (player && rec->at500.f32 > g_unitKTinyD)) {
            if (pitch > g_unitK80)
                pitch = 80.0f;
            throttle = W14U_Throttle(rec, kind, (void *)&g_moveKOneAndHalf, (void *)&g_unitKThrottleFastB, 0);
            f = Math_SinTable((float)((double)pitch + ((double)g_unitK90B)));
            speed = (float)((double)throttle * (double)f);
            rec->posZ.target.f32 = speed;
            if (Unit_IsVehicleKind(kind) != 0) {
                t = (double)speed * (double)pitch * g_unitK0Point0125;
                lean = (float)t;
                if (t > ((double)g_unitK90B))
                    lean = 90.0f;
                else if (!(lean >= g_unitKMinus90))
                    lean = -90.0f;
                rec->ramp44.target.f32 = -lean;
            }
        } else {
            rec->posZ.target.u32 = 0;
            if (Unit_IsVehicleKind(kind) != 0)
                rec->ramp44.target.u32 = 0;
        }
    } else if (rec->turretMode.u32 == 0) {
        rec->posZ.target.u32 = 0;
        if (Unit_IsVehicleKind(kind) != 0)
            rec->ramp44.target.u32 = 0;
    }
    /* 1.2 (0x10060491): the player's force-feedback rumble (kind 0x10) from the pitch, stronger with the jets */
    if (player && g_forceFeedback != 0) {
        if ((rec->flags & 1) != 0)
            Force_Request12(0x10, 0, 0, (uint32_t)Render_Ftol((double)pitch * 1.25 + 30.0));
        else
            Force_Request12(0x10, 0, 0, (uint32_t)Render_Ftol((double)pitch * 1.25 + 15.0));
    }

    if (player && g_keyFlag28 != 0)
        W14U_AutoTurn(rec);
    if (player)
        g_playerFrame.steerHeading = Float_OfBits((uint32_t)(u32a)(W14U_UNIT->heading.u32));

    /* the speed +0x28 */
    t = (double)rec->posY.value.f32 - ((double)g_unitK0Point015625B);
    f = (float)t;
    if (!(t >= ((double)g_moveK0Point000488281)))
        f = 0.0f;
    rec->posX.target.f32 = (float)((double)f * (double)rec->at4d4.f32);
    if (kind == 8)
        rec->posX.target.f32 = (float)((double)rec->posX.target.f32 * ((double)g_unitKFourB));
    if (kind == 5) {
        float range = (float)Vec_Length(rec->at548.f32, 0.0f, rec->at550.f32);
        float full, share;

        t = (double)rec->at4d4.f32 * ((double)g_unitK0Point015625B) * ((double)g_unitK2Point5);
        full = (float)t;
        if (!W14U_EQ(t, ((double)g_moveKZero))) {
            t = (double)range / (double)full;
            share = (float)t;
            if (t > ((double)g_unitKOneB))
                share = 1.0f;
        } else {
            share = 0.0f;
        }
        f = (float)((double)share * ((double)g_moveK45));
        if (W14U_BLK->at059 != 0)
            rec->ramp54.target.f32 = -f;
        else
            rec->ramp54.target.f32 = f;
    }
    if (W14U_FABS((double)rec->posX.target.f32) >= ((double)g_unitKTinyD) && W14U_BLK->at059 != 0) {
        rec->posX.target.f32 = (float)((double)rec->posX.target.f32 / ((double)g_moveKTwo));
        rec->posX.target.f32 = (float)((double)rec->posX.target.f32 * ((double)g_unitKMinusOne));
    }
    if ((W14U_UNIT->at088 & 2) != 0) {
        if (g_alarmOn != 0 && player && (int32_t)(g_simTime - g_playerFrame.alarmTime) > 0xb5) {
            g_playerFrame.alarmTime = g_simTime;
            if (Rand_Mod(0x3c) == 0xc && GAMECFG->at001 == 0 && rec->mode.s32 == 2) {
                /* the message is "MASC malfunction." (17 characters) */
                Crt_SPrintf(text, g_text.mascMalfunction);
                Hud_ShowMessage(text, g_statusText, 0x16a, 0x32);
                rec->throttle.f32 = (float)((double)rec->throttle.f32 / ((double)g_unitKFourB) + (double)rec->throttle.f32);
                g_alarmOn = 0;
            }
        }
        rec->posX.duration.u32 = 0x42b50000u;
        if (g_analogSeen != 0 && W14U_UNIT->number.u32 == g_playerSelf)
            rec->posX.target.f32 = (float)((double)rec->posX.target.f32 / ((double)g_moveKTwo) + (double)rec->posX.target.f32);
    }

    /* the steering +8, limited to +0x534 */
    if (g_keyFlag28 == 0 && (player || g_netActive == 0 || W14U_OWNED()))
        rec->ramp04.target.u32 = W14U_BLK->at004.u32;
    if (rec->ramp04.target.f32 > rec->at534.f32) {
        rec->ramp04.target.u32 = rec->at534.u32;
        W14U_BLK->at004.u32 = rec->at534.u32;
        W14U_BLK->at01b = 1;
    } else if (-rec->at534.f32 > rec->ramp04.target.f32) {
        rec->ramp04.target.f32 = -rec->at534.f32;
        W14U_BLK->at004.f32 = -rec->at534.f32;
        W14U_BLK->at01b = 1;
    }

    /* the turn +0x18, with the player's pending offset [0x10179cec] */
    if (player && g_steerOffset > g_unitKTinyD) {
        if (!((double)W14U_BLK->at000.f32 - (double)g_steerOffset >= ((double)(*(f32o *)&g_unitKMinus46))))
            g_steerOffset = (float)((double)W14U_BLK->at000.f32 - (double)g_steerOffset + ((double)(*(f32o *)&g_unitK46)) +
                                      (double)g_steerOffset);
        rec->ramp14.target.f32 = (float)((double)W14U_BLK->at000.f32 - (double)g_steerOffset);
        g_steerOffset = Float_OfBits((uint32_t)(u32a)(0));
    } else {
        if (player)
            g_steerOffset = Float_OfBits((uint32_t)(u32a)(0));
        rec->ramp14.target.u32 = W14U_BLK->at000.u32;
    }
    if ((kind == 4 || kind == 10) && rec->ramp14.target.f32 >= g_moveKZero && rec->ramp14.target.f32 > g_moveKZero)
        rec->ramp14.target.f32 = (float)((double)rec->ramp14.target.f32 * ((double)(*(f32o *)&g_unitK0Point167)));
    rec->heat.f32 = (float)(((double)rec->posY.value.f32 - ((double)g_unitK0Point015625B)) * (double)rec->at4ec /
                                 ((double)(*(f32o *)&g_unitK0Point15625)) +
                             (double)rec->heat.f32);

    if (rec->mode.s32 != 2) {
        static const uint8_t cleared[] = {0x1f, 0x20, 0x21, 0x22, 0x26, 0x27, 0x2f, 0x30, 0x59,
                                          0x31, 0x46, 0x50, 0x53, 0x52, 0x51, 0x54, 0x56};
        unsigned i;

        Anim_SetupUnit(W14U_UNIT);
        rec->posY.target.u32 = 0x3c800000u;
        rec->posX.target.u32 = 0;
        rec->ramp04.target.u32 = 0;
        rec->posZ.target.u32 = 0;
        rec->ramp14.target.u32 = 0;
        W14U_BLK->at008.u32 = 0;
        W14U_BLK->at025 = 1;
        for (i = 0; i < sizeof(cleared); i++)
            CBYTES(W14U_BLK)[cleared[i]] = 0;
        if (W14U_UNIT->number.u32 == g_playerSelf)
            Gear_ResetWeapons(rec);
    }

    switch (rec->mode.u32) {
    case 0:
        rec->at4d8.u32 = g_simTime + (uint32_t)Rand_Mod(0x16a) + 0x43e;
        rec->mode.u32 = 1;
        W14U_UNIT->flags.u16 &= 0xdfff;
        /* 1.2: the start-up sound for the player's own unit only (1.0: for any not answered 1 by Unit_SideOf),
           with the force-feedback kind 0xe */
        if (player) {
            Sound_PlayNamedSlot((g_strAFXHGENGB), 0xfffff830u, 0, 5, 0x32);
            if (g_forceFeedback != 0)
                Force_Request12(0xe, 0, 0, 0);
        }
        break;
    case 1:
        if (((s32a)g_simTime) > rec->at4d8.s32) {
            rec->mode.u32 = 2;
            W14U_UNIT->flags.u16 |= 0x2000;
            if (g_steerOn == 0) {
                if (player)
                    Sound_PlayNamedSlot((g_strAFXHBEEPB), 0, 0, 5, 0x32);
                g_steerOn = 1;
            }
        }
        break;
    case 2:
        if ((W14U_UNIT->flags.u16 & 0x10) != 0) {
            W14U_UNIT->flags.u16 &= 0xffef;
            W14U_UNIT->flags.u16 |= 0x2000;
        }
        break;
    case 3:
        W14U_UNIT->flags.u16 |= 0x10;
        break;
    case 4:
        W14U_UNIT->flags.u16 &= 0xdfff;
        if (W14U_UNIT->kind.s32 == 9) {
            rec->stateFlags |= 0x200;
        } else {
            if (rec->at4d8.u32 == 0) {
                Gear_Explode(GPTR(rec));
                rec->at4d8.u32 = g_simTime + 0x712;
                Gear_EjectNotify();
            }
            if (((s32a)g_simTime) < rec->at4d8.s32)
                Gear_Explode(GPTR(rec));
            else
                rec->stateFlags |= 0x200;
        }
        break;
    case 7:
        if (((s32a)g_simTime) > rec->at4d8.s32)
            Gear_Eject(rec, 0);
        break;
    }
    if (!player)
        W14U_UNIT->flags.u16 &= 0xfffe;
}
