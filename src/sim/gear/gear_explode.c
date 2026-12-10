#include "../weapon/gear_explode.h"
#include "../data/units.h"
#include "../util/vec_normalise.h"
#include "gear_eject.h"
#include "vec_rotate.h"
#include "sound_play.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../view/camera_path.h"
#include "gearflags_bit10.h"
#include "camera_path.h"
#include "../view/camera_path_2.h"
#include "../fx/vec_length.h"
#include "../world/node_clear.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../hud/hud_draw_9.h"
#include "../data/netgame.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../crt/str_compare.h"
#include "../fx/fx_spawn_2.h"
#include "../fx/fx_spawn_3.h"
#include "gear_explode.h"
#include "gear_on.h"
#include "../sound/sound_play.h"
#include "../util/vec_length.h"
#include "../view/camera_path_3.h"
#include "../view/camera_path_4.h"
#include "../view/camera_shake.h"
static const char g_hudSoundJlr[12] = "AFXHGJLR";  /* "AFXHGJLR" (was 0x10144eb0) */
static const char g_hudSoundCoo[12] = "AFXHGCOO";  /* "AFXHGCOO" (was 0x10144ea4) */

/* The number at +0x150 of the object, as the signed 16-bit value the original passes on. */
static uint32_t Number(GearPtr obj)
{
    return (uint32_t)(int32_t)(int16_t)((obj->unit)->effectNumber.u32 & 0xffff);
}

// FUNCTION: HGSIM 0x10061c32
void __cdecl Gear_Explode(GearPtr obj)
{
    uint32_t x = (obj->unit)->posX.u32;
    uint32_t y = (obj->unit)->posY.u32;
    uint32_t z = (obj->unit)->posZ.u32;

    if (obj->at4d8.u32 == 0) {
        Fx_SpawnSimple(Number(obj), 0x24, x, y, z, x, y, z);
        return;
    }
    if (Rand_Mod(100) > 0x14)
        return;
    x = W6e_Bits((float)((double)(int32_t)Rand_NextTable() / 2.0 + (double)W6e_Float(x)));
    z = W6e_Bits((float)((double)(int32_t)Rand_NextTable() / 2.0 + (double)W6e_Float(z)));
    if (Rand_Mod(100) < 0x3c)
        Fx_SpawnSimple(Number(obj), 0x3e, x, y, z, x, y, z);
    else
        Fx_SpawnSimple(Number(obj), 0x10b, x, y, z, x, y, z);
}

// FUNCTION: HGSIM 0x10061dfc
void __cdecl Gear_UpdateHardpoints(GearPtr obj)
{
    UnitPtr target = obj->unit;
    uint32_t a, b, c;
    int slot;

    for (slot = 4; slot <= 5; slot++) {
        if (obj->mountNodes[slot] != 0) {
            target->at050 = obj->mountNodes[slot];
            Fx_SpawnShake(0x19, obj->unit);
            Node_GetPosition(target->at050, &a, &b, &c);
        }
    }
}

// FUNCTION: HGSIM 0x10061ecd
void __cdecl Gear_OnHit(GearPtr obj, float value)
{
    char name[16];
    float x, y, z;

    if ((obj->unit)->number.u32 == g_playerSelf)
        Camera_Shake(0.0f, -value, 0.0f);
    if (value > 140.0f)
        Str_Copy(name, g_hudSoundCoo);
    else
        Str_Copy(name, g_hudSoundJlr);
    z = (obj->unit)->posZ.f32 - g_camera->z;
    y = (float)(((double)(obj->unit)->posY.f32 - (double)obj->speedLimit.f32) - (double)g_camera->y);
    x = (obj->unit)->posX.f32 - g_camera->x;
    Sound_PlayAtPoint50B(W6e_Bits(x), W6e_Bits(y), W6e_Bits(z), (const char *)name, g_ownMarkOn, obj->unit);
}

// FUNCTION: HGSIM 0x1006863d
void __cdecl Gear_NetDamage(GearPtr obj)
{
    volatile float unused;

    if (g_netRole == 0 || ((obj->unit)->driver.u32 == 3 && (obj->unit)->owner.u32 == g_playerSelf) ||
        (obj->unit)->number.u32 == g_playerSelf || obj->mode.u32 == 4) {
        Gear_OnPartEvent(0xfffffffeu, obj, 2);
        obj->stateFlags = (uint16_t)(obj->stateFlags | 0x100);
        /* the original then computes the offset of the object from the point at [0x1014cae0] into locals that are
           never read; the reads are kept */
        unused = (obj->unit)->posX.f32 - g_camera->x;
        unused = (obj->unit)->posY.f32 - g_camera->y;
        unused = (obj->unit)->posZ.f32 - g_camera->z;
        (void)unused;
    }
}
