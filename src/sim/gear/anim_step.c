#include "../ai/anim_step.h"
#include "../data/animslot.h"
#include "../data/animkey.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../files/table_find.h"
#include "../ai/unit_anim.h"
#include "../world/attach_free.h"
#include "node_rotate.h"
#include "camera_set.h"
#include "../world/node_find.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "anim_is.h"
#include "../ai/anim_record.h"
#include "../hud/render_submit.h"
#include "../fx/palette_load.h"
#include "../world/world_interp.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
#include "anim_parse_2.h"
#include "anim_record.h"
#include "anim_step.h"
#include "../util/table_find.h"
#include "../world/node_move.h"
#include "../world/node_rotate.h"
#include "../view/view_transform.h"
static const float g_shotKThreeQuarters = 0.75f;  /* (was 0x101111f4) */
static const float g_shotKTen = 10.0f;  /* (was 0x101111ec) */
static const float g_shotKOneAndHalf = 1.5f;  /* (was 0x101111f8) */
static const float g_shotKHalf = 0.5f;  /* (was 0x101111f0) */

typedef void(__cdecl *W10_1SlerpFn)(const float *a, const float *b, float t, float *out);

static uint32_t W10_1Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

// FUNCTION: HGSIM 0x1001c1ab
void __cdecl Anim_StepBones(UnitPtr obj, int32_t t, AnimSlot *anim, int32_t blend, AnimStep *state)
{
    AnimSlot *slot = anim;
    AnimStep *step = state;
    float q1[4], q2[4];       /* the original's two rotations at ebp-0x28 and ebp-0x18 */
    float *qa, *qb;
    const AnimSlot *anim2; NodePtr target, node; GearPtr rec;
    uint32_t id, two, m;
    const AnimKey *ev;
    int any = 0, i;
    float x, y, z, a, b, c, d, e, f;

    if (obj == 0 || anim == 0 || state == 0 || slot->loaded == 0)
        return;
    node = obj->node;
    rec = obj->gearRec;
    anim2 = step->prevEntry;
    two = step->blending;
    for (i = 0; i < slot->header->tracks.s32; i++) {
        const uint8_t *bone = slot->tracks[i].bone;
        const uint8_t *keys = slot->tracks[i].rotKeys;

        id = U32(bone, 4);
        if ((two != 0 && (uint32_t)i == anim2->header->tracks.u32) || (ANIM_KEYS_COUNT(keys) == 0 && t != 0))
            target = 0;
        else
            target = Node_FindByKeyName(node, (const char *)(bone + 4));
        if (target == 0)
            continue;
        if (ANIM_KEYS_COUNT(keys) != 0 && Anim_KeyLookup(t, slot->header->frames.s32, keys, q1) == 0)
            qa = q1;
        else
            qa = (g_quatIdentity);
        if (two != 0) {
            const uint8_t *keys2 = anim2->tracks[i].rotKeys;

            if (ANIM_KEYS_COUNT(keys2) != 0 &&
                Anim_KeyLookup(step->prevTime.s32, anim2->header->frames.s32, keys2, q2) == 0)
                qb = q2;
            else
                qb = (g_quatIdentity);
            Quat_Slerp(qb, qa, (float)((double)blend / (double)g_shotKTen),
                                              qa);
        }
        if (id == g_animBoneKeys[0] || target->parent == 0)
            Node_RotateLocalPost(target, qa);
        else if (id == g_animBoneKeys[2] && g_animBoneRashOn != 0)
            Node_RotateLocalPre(target, qa);
        else if (id == g_animBoneKeys[1])
            Node_RotateLocalPre(target, qa);
        else if (id == g_animBoneKeys[3])
            Node_RotateLocalPre(target, qa);
        else
            Node_SetQuatLocal(target, (const uint32_t *)qa);
        any = 1;
    }
    if (any)
        Node_Update(node);
    ev = Table_FindKeyMod(t, slot->header->frames.s32, slot->events);
    if (ev != 0) {
        m = ev->foot;
        if ((m == 1 || m == 2 || m == 0) && step->foot != m) {
            step->foot = m;
            if (m == 0 || m == 1)
                obj->at088 |= 8;
        }
        Node_LocalPoint(node, (float *)&x, (float *)&y, (float *)&z);
        rec = obj->gearRec;
        rec->at564.f32 = x;
        if (ev->grenade == 1 && rec->flags != 0)
            rec->flags = (uint16_t)(rec->flags | 0x1000);
    }
    if (!any || (obj->kind.u32 != 1 && obj->kind.u32 != 9) || obj->at15c != 0)
        return;
    if (rec->at4c0 != 0 && (rec->flags & 0x2000) == 0)
        Node_GetPosition(rec->at4c0, (uint32_t *)&a, (uint32_t *)&b, (uint32_t *)&c);
    else
        b = 3.4e38f;     /* 0x7f7fc99e */
    if (rec->at4c4 != 0 && (rec->flags & 0x4000) == 0)
        Node_GetPosition(rec->at4c4, (uint32_t *)&d, (uint32_t *)&e, (uint32_t *)&f);
    else
        e = 3.4e38f;
    if (!(b >= e))
        e = b;
    if (W10_1Bits(e) == 0x7f7fc99eu)
        e = 0.0f;
    step->lift = obj->at07c.f32 - e;
    Node_MoveLocal(node, 0.0f, step->lift, 0.0f);
    Node_Update(node);
}

/* the frame step: q = trunc(x / [0x101111a8] + [0x101111f0]), at least 1 while the frame time [0x1015dc80] is not 0 */
static int32_t W10_1Step(double x)
{
    int32_t q = Render_Ftol(x / g_unitK181 + g_shotKHalf);

    if (q <= 0 && g_frameTime != 0)
        q = 1;
    return q;
}

// FUNCTION: HGSIM 0x1001c693
void __cdecl Anim_StepUnits(void)
{
    AnimStep *st;
    const AnimEntry *anim;
    const AnimHeader *head;
    NodePtr node; GearPtr rec;
    UnitPtr unit;
    const char *name;
    float x, y, z, r;
    int32_t i, q, period, half, sum;
    uint32_t speed, kind;

    if (g_netActive != 0 && (g_netSetupFlags & 1) == 0)
        return;
    for (i = 0; i < g_unitCount; i++) {
        unit = PTRTAB(i);
        st = ANIM_STEP_AT(i);
        st->done = 0;
        node = unit->node;
        if (unit->kind.u32 != 1 && unit->kind.u32 != 9 && unit->kind.u32 != 5)
            continue;
        name = (const char *)BYTES(node->name);
        if (name[0] == 'V' && name[1] == '1' && name[2] == '0')
            continue;
        rec = unit->gearRec;
        g_animBoneRashOn = !((rec->mode.u32 == 4 && (rec->unit)->at080 != 0) || (rec->stateFlags & 0x100) != 0);
        if (unit->number.u32 != g_playerSelf && Anim_IsMoveCode(unit->animFlags.u32) == 0 && Anim_IsMoveCode(unit->at08c) == 0) {
            /* not shown when its projected circle lies off the screen (25 pixels margin) or in front of the near plane */
            x = unit->posX.f32;
            y = unit->posY.f32;
            z = unit->posZ.f32;
            View_TransformPoint(&x, &y, &z);
            r = (float)((double)g_camera->projScaleX.f32 * rec->radius.f32 / z);
            if (!((double)((int32_t)g_viewProj.clipRight + 0x19) >= (double)x - r))
                continue;
            if ((double)((int32_t)g_viewProj.clipLeft - 0x19) > (double)x + r)
                continue;
            if (!((double)((int32_t)g_viewProj.clipBottom + 0x19) >= (double)y - r))
                continue;
            if ((double)((int32_t)g_viewProj.clipTop - 0x19) > (double)y + r)
                continue;
            if ((double)z - r > (double)g_viewProj.farZ)
                continue;
        }
        speed = unit->at094.u32;
        if (unit->animFlags.u32 != unit->at08c) {
            anim = (Anim_RecordOfId((int)unit->animFlags.u32));
            if (anim != 0) {
                if (st->entry != 0 && st->entry->loaded != 0) {
                    if (anim->loaded != 0) {
                        st->prevEntry = st->entry;
                        st->blending = 1;
                        st->prevTime.u32 = st->time.u32;
                        st->fromTime.u32 = 0;
                        st->time.u32 = 0;
                        st->entry = anim->slot;
                        st->prevId = unit->at08c;
                        unit->at08c = unit->animFlags.u32;
                    }
                } else if (anim->loaded != 0) {
                    st->entry = anim->slot;
                    unit->at08c = unit->animFlags.u32;
                } else {
                    unit->animFlags.u32 = unit->at08c;
                }
            }
        }
        if (st->entry == 0 || st->entry->loaded == 0)
            continue;
        if (st->blending != 0) {
            /* blending into the new animation over 10 steps */
            Anim_StepBones(unit, st->fromTime.s32, st->entry, st->time.s32, st);
            q = W10_1Step((double)(int32_t)(g_frameTime * 0x1eu));
            st->time.u32 += (uint32_t)q;
            if (st->time.s32 >= 0xa) {
                st->blending = 0;
                st->time.u32 = st->fromTime.u32;
            }
            continue;
        }
        Anim_StepBones(unit, st->time.s32, st->entry, 0, st);
        head = st->entry->header;
        if (speed == 1)
            q = W10_1Step((double)head->fps.s32 * g_shotKThreeQuarters * (double)((s32a)g_frameTime));
        else if (speed == 3)
            q = W10_1Step((double)head->fps.s32 * g_shotKOneAndHalf * (double)((s32a)g_frameTime));
        else
            q = W10_1Step((double)(int32_t)(head->fps.u32 * g_frameTime));
        period = head->frames.s32;
        half = period / 2;
        sum = (int32_t)(st->time.u32 + (uint32_t)q);
        kind = unit->at08c & 0xff;
        if (kind == 3 || kind == 1 || kind == 2) {
            if (sum > half) {
                st->done = 1;
                st->time.u32 = (uint32_t)half;
            } else {
                st->time.u32 = (uint32_t)(sum % period);
            }
        } else if (kind == 5 || kind == 4) {
            if ((rec->flags & 0x200) != 0) {
                if ((rec->stateFlags & 0x20) == 0) {
                    st->time.u32 = (uint32_t)(sum % period);
                    if (st->time.s32 <= half)
                        st->time.u32 = (uint32_t)period;
                    if (st->time.s32 == period) {
                        rec->flags &= 0xfffb;
                        rec->flags &= 0xfbff;
                        rec->flags &= 0xfdff;
                    }
                } else {
                    rec->flags &= 0xfdff;
                    rec->atc15.u32 = 1;
                }
            } else if (sum >= half) {
                st->done = 1;
                st->time.u32 = (uint32_t)half;
                rec->flags |= 8;
            } else {
                st->time.u32 = (uint32_t)(sum % period);
            }
        } else if (kind == 0xd || kind == 0x11 || kind == 8 || kind == 0x19 || kind == 0x15) {
            if (sum >= period) {
                rec->flags &= 0xf7ff;
                unit->animFlags.u32 = st->prevId;
            } else {
                st->time.u32 = (uint32_t)(sum % period);
            }
        } else if (kind == 0x18) {
            if (sum >= period)
                rec->stateFlags |= 0x10;
            else
                st->time.u32 = (uint32_t)(sum % period);
        } else {
            st->time.u32 = (uint32_t)(sum % period);
        }
    }
}
