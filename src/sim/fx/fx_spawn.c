#include "../weapon/blast_damage.h"
#include "../world/bits_of.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/collide_nearest.h"
#include "../weapon/cache_use.h"
#include "../world/collide_segment.h"
#include "../hud/render_submit.h"
#include "../gear/sound_play.h"
#include "../world/model_get.h"
#include "../misc/fns_1004.h"
#include "../gear/gearflags_bit10.h"
#include "../world/light_free.h"
#include "../ai/group_profile.h"
#include "../menu/light_enable.h"
#include "vec_length.h"
#include "node_set.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../ai/ai_state_2.h"
#include "palette_release.h"
#include "fx_move.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "effectslot_start.h"
#include "fx_spawn.h"
#include "fx_spawn_3.h"
#include "../gear/model_set_3.h"
#include "../input/force_request12.h"
#include "../render/light_enable.h"
#include "../render/light_free.h"
#include "../render/light_set_3.h"
#include "../render/palette_release.h"
#include "../render/render_defs.h"
#include "../render/texture_set_4.h"
#include "../sound/sound_play.h"
#include "../util/vec_length.h"
#include "../view/state.h"
#include "../weapon/weapon_muzzle_2.h"
#include "../util/vec_to.h"


/* the air-burst rule of the switch: ground hits (flag 0x100) drop by [0x10111260], unless it is the network flag 0x4000 */
#define W10_2E_LOW(hi) (((hi) & 0x100) != 0 && !(((hi) & 0x4000) != 0 && g_ownMarkOn != 0))

static inline float W10_2E_Bits(uint32_t u)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = u;
    return v.f;
}

/*
 * 1.2 (0x1001b3a1): the near-blast force feedback moved from before the switch into each blast kind's 0x400 branch:
 * with the force-feedback library ([0x1015ef3c]) and the impact within 2000 of the own unit's object (x / y / z from
 * its +0x58 / +0x5c / +0x60; 1.0 took all three from +0x58, under 3000), request kind 0xd. 1.2 computes the direction
 * (Vec_ToAngles) and then sends the fixed angle 90 (0x5a), strength 50. Bug fix: the computed direction is sent;
 * W10E_FIX_DIR 0 builds 1.2's 90.
 */
#ifndef W10E_FIX_DIR
#define W10E_FIX_DIR 1
#endif
static void W10_2E_Near(float x, float y, float z)
{
    UnitPtr part;
    float a, b, c, d;

    if (g_forceFeedback == 0)
        return;
    part = (UNIT(g_playerSelf)->gearRec)->unit;
    if (!(Vec_Length((float)((double)x - W10_2E_Bits(part->posX.u32)), (float)((double)y - W10_2E_Bits(part->posY.u32)),
                       (float)((double)z - W10_2E_Bits(part->posZ.u32))) > 2000.0))
    {
        Vec_ToAngles((float)((double)x - W10_2E_Bits(part->posX.u32)), (float)((double)y - W10_2E_Bits(part->posY.u32)),
                     (float)((double)z - W10_2E_Bits(part->posZ.u32)), &a, &b, &c, &d);
#if W10E_FIX_DIR
        Force_Request12(0xd, Render_Ftol((double)a), 0x32, 0);
#else
        Force_Request12(0xd, 0x5a, 0x32, 0);
#endif
    }
}

// FUNCTION: HGSIM 0x100246b3
void __cdecl Fx_SpawnEffect(uint32_t owner, MdlPtr node, int32_t code, float x, float y, float z, uint32_t tx, uint32_t ty,
                          uint32_t tz, uint32_t ra, uint32_t rb, uint32_t rc)
{
    uint32_t light[14];       /* the original's 0x38-byte light record at ebp-0xc4 (Light_Set reads +0..+0xc, +0x2c, +0x34) */
    uint32_t shade[5];        /* the original's 0x14-byte record at ebp-0x80 (Attach_Set reads all of it) */
    float dxc, dyc, dzc, d1, d2, cx, cz;
    uint32_t hi, quiet = 0;
    const EffectDef *fx;
    EffectSlot *e = 0;
    int lit = 0, burst = 0, count, i, near, far;
    int32_t freeslot, burst_kind = -1, li, s, size;

    if (code < 0)
        return;
    hi = (uint32_t)code & 0xff00;
    code &= 0xff;
    if (code >= 0x4d)
        return;
    if ((hi & 0x4000) != 0)
        quiet = 1;
    switch (code) {
    case 1:
    case 2:
    case 6:
        if ((hi & 0x100) != 0)
            code = 0x4b;
        lit = 1;
        break;
    case 4:
    case 57:
    case 60:
        if ((hi & 0x100) != 0)
            code = 0x4a;
        break;
    case 62:
        if (W10_2E_LOW(hi)) {
            y = (float)((double)y - g_shotK300);
            code = 0x2f;
        } else if ((hi & 0x400) != 0) {
            W10_2E_Near(x, y, z);
            code = 0x34;
            lit = 1;
        }
        break;
    case 68:
        if (W10_2E_LOW(hi)) {
            y = (float)((double)y - g_shotK300);
            code = 0x2a;
        } else if ((hi & 0x400) != 0) {
            W10_2E_Near(x, y, z);
            code = 0x2a;
        }
        lit = 1;
        break;
    case 69:
    case 61:
    case 64:
    case 65:
    case 66:
        if (W10_2E_LOW(hi)) {
            y = (float)((double)y - g_shotK300);
            code = 0x2a;
        } else if ((hi & 0x400) != 0) {
            W10_2E_Near(x, y, z);
            code = 0x2c;
        }
        lit = 1;
        break;
    case 59:
    case 63:
        if (W10_2E_LOW(hi)) {
            y = (float)((double)y - g_shotK300);
            code = 0x32;
        } else if ((hi & 0x400) != 0) {
            W10_2E_Near(x, y, z);
            code = 0x32;
            lit = 1;
        }
        break;
    case 67:
    case 70:
    case 71:
    case 72:
        if (W10_2E_LOW(hi)) {
            y = (float)((double)y - g_shotK300);
            code = 0x2a;
        } else if ((hi & 0x400) != 0) {
            W10_2E_Near(x, y, z);
            code = 0x2a;
            lit = 1;
        }
        break;
    case 5:
        if (W10_2E_LOW(hi)) {
            y = (float)((double)y - g_shotK300);
            code = 0x2a;
        } else if ((hi & 0x400) != 0) {
            code = 9;
        } else if ((hi & 0x2000) != 0) {
            code = 0x12;
        }
        break;
    case 36:
        burst = 1;
        burst_kind = 0x10b;
        lit = 1;
        break;
    case 11:
    case 37:
    case 38:
        size = (hi & 0x1000) != 0 ? 0x10 : (hi & 0x100) != 0 ? 4 : (hi & 0x200) != 0 ? 4 : 8;
        EffectSlot_StartIdle(*(uint32_t *)&x, *(uint32_t *)&y, *(uint32_t *)&z, size);
        return;
    default:
        break;
    }
    fx = &g_effectDefs[code];
    dxc = (float)((double)W10_2E_Bits(*(u32a *)&g_camera->x) - x);
    dyc = (float)((double)W10_2E_Bits(*(u32a *)&g_camera->y) - y);
    dzc = (float)((double)W10_2E_Bits(*(u32a *)&g_camera->z) - z);
    if (fx->needsObject != 0 || fx->moveCamera != 0) {
        /* a free effect slot of the code; at most two live ones nearby while [0x10152418] is 1 */
        count = 0;
        freeslot = -1;
        for (i = 0; i < 0x100; i++) {
            e = &g_effectSlots[i];
            if ((int32_t)e->code != code)
                continue;
            if (e->active != 0) {
                if (((int32_t)e->code >= 0x17 && (int32_t)e->code <= 0x21 && code != 0x4c) ||
                    (fx->flags & 2) != 0)
                    continue;
                if (!(Vec_Length((float)((double)W10_2E_Bits(e->pos[0].u) - x),
                                   (float)((double)W10_2E_Bits(e->pos[1].u) - y),
                                   (float)((double)W10_2E_Bits(e->pos[2].u) - z)) >=
                      (double)g_shotK500)) {
                    count++;
                    if (!(g_effectMode == 1 && count <= 2))
                        return;
                }
            } else if (freeslot < 0 && (fx->needsObject == 0 || e->object != 0)) {
                freeslot = i;
            }
        }
        if (freeslot < 0)
            return;
        e = &g_effectSlots[freeslot];
        e->active = 1;
        e->pos[0].f = x;
        e->pos[1].f = y;
        e->pos[2].f = z;
        e->timer = fx->life;
        e->follow = 0;
        e->owner = owner;
        if (lit) {
            li = Light_FreeOne();
            if (li >= 0) {
                light[0] = 1;
                light[1] = *(uint32_t *)&x;
                light[2] = *(uint32_t *)&y;
                light[3] = *(uint32_t *)&z;
                light[0x2c / 4] = 0x469c4000;     /* 20000.0f */
                light[0x34 / 4] = e->timer;
                Light_Set(li, 0xf, light);
                Light_Enable(li, 1);
            }
            s = Attach_Add(6, 0);
            if (s >= 0) {
                shade[0] = *(uint32_t *)&x;
                *(float *)&shade[1] = (float)Cell_TestPoint(x, y, z);
                shade[2] = *(uint32_t *)&z;
                shade[4] = 0x459c4000;     /* 5000.0f */
                shade[3] = e->timer;
                Attach_Set(s, 7, shade);
            }
        }
        if (e->object != 0) {
            if ((fx->flags & 1) != 0) {
                NodePtr p;

                if (node != 0 && (node->flags2 & 0x400) == 0 && (node->flags2 & 0x100) != 0 &&
                    (p = Model_Owner(node)) != 0) {
                    e->follow = p;
                    Node_GetPosition(NPTR(p), (uint32_t *)&x, (uint32_t *)&y, (uint32_t *)&z);
                } else {
                    e->timer = g_frameTime + 0xb5u;
                }
            }
            if (((code >= 0x17 && code <= 0x21) || code == 0x4c) && g_effectView.blastObject != 0) {
                Model_SetFlags2((void *)e->object->object, (unsigned short)0xff9f);
                Weapon_MuzzleMatrix(g_effectView.blastObject, (void *)(uintptr_t)e->object);
                g_effectView.blastObject = 0;
            } else {
                Node_SetRotation(NPTR(e->object), ra, rb, rc, 0);
                Node_SetLocalPosition(NPTR(e->object), *(uint32_t *)&x, *(uint32_t *)&y, *(uint32_t *)&z);
            }
            Node_RelinkMovedTree(NPTR(e->object));
            Node_UnlinkCellsTree(NPTR(e->object));
            Node_Update(NPTR(e->object));
            if ((int32_t)e->markIndex != -1) {
                Texture_SetFrame((int)(int16_t)(uint16_t)e->markIndex, 0);
                Texture_SetMode((short)(uint16_t)e->markIndex, (uint16_t)fx->markValue);
            }
        }
        if (fx->moveCamera != 0 && g_effectCameraOn != 0) {
            /* a big one moves the camera to the given point (once; the old view saved at 0x109f14e0) */
            near = 0;
            far = 1;
            if (g_effectView.blastHit != 0) {
                d1 = (float)((double)dxc * dxc + (double)dzc * dzc);
                cx = (float)((double)W10_2E_Bits(*(u32a *)&g_camera->light[0]) - W10_2E_Bits(*(u32a *)&g_camera->x));
                cz = (float)((double)W10_2E_Bits(*(u32a *)&g_camera->light[2]) - W10_2E_Bits(*(u32a *)&g_camera->z));
                d2 = (float)((double)cx * cx + (double)cz * cz);
                if (!(d1 >= d2))
                    near = 1;
                else
                    far = 0;
            }
            if (far) {
                if (!near) {
                    g_effectView.blastHit = 1;
                    g_pluginPick = 0;
                    g_effectView.viewSaved.light[0] = g_camera->light[0];
                    g_effectView.viewSaved.light[1] = g_camera->light[1];
                    g_effectView.viewSaved.light[2] = g_camera->light[2];
                    g_effectView.viewSaved.lightOn = (float)((int16_t)g_camera->lightOn);
                    g_effectView.viewSaved.ambient = (int32_t)((int16_t)g_camera->ambient);
                    g_camera->ambient = (uint16_t)(g_camera->ambient - 10);
                    if (((int16_t)g_camera->ambient) > 0xff || ((int16_t)g_camera->ambient) < 0)
                        g_camera->ambient = 0x40;
                    g_effectView.viewSaved.effectsHold = g_renderOptions.effectsHold;
                    g_camera->lightOn = 0;
                    g_renderOptions.effectsHold = 0;
                }
                g_effectView.cameraSlot = (uint32_t)freeslot;
                e->movedCamera = 1;
                *(u32a *)&g_camera->light[0] = tx;
                *(u32a *)&g_camera->light[1] = ty;
                *(u32a *)&g_camera->light[2] = tz;
                if ((int32_t)fx->viewEffect > -1)
                    Palette_SetOffset(fx->viewEffect, fx->life, 1);
            }
        }
    }
    if (burst)
        Fx_SpawnSimple(owner, (uint32_t)burst_kind, *(uint32_t *)&x, *(uint32_t *)&y, *(uint32_t *)&z, tx, ty, tz);
    if ((int32_t)fx->soundOn > 0 &&
        ((int32_t)fx->soundChance == -1 || Rand_Mod(100) < (int32_t)fx->soundChance))
        Sound_PlayAtPoint50B(*(uint32_t *)&dxc, *(uint32_t *)&dyc, *(uint32_t *)&dzc, (const char *)fx->sound,
                     (Camera_Mode() == 0 && quiet == 0) ? 1u : 0u, 0);
}
