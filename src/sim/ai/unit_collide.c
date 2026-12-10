#include <string.h>
#include "../data/segment.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "unit_move.h"
#include "../weapon/damage_part.h"
#include "vec_add.h"
#include <stdint.h>
#include "../weapon/gear_explode.h"
#include "../hud/hud_draw_9.h"
#include "../hud/hud_draw_12.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../world/collide_segment.h"
#include "segment_compute.h"
#include <stdint.h>
#include "../crt/crt_str_2.h"
#include "../world/node_world.h"
#include "../fx/vec_length.h"
#include "../render/render_clip_3.h"
#include "../view/view.h"
#include "../libm/hg_math.h"
#include "../data/range.h"
#include "../data/collide.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "target_flags.h"
#include "unit_box.h"
#include "unit_boxes.h"
#include "../gear/gear_break.h"
#include "../gear/gear_explode.h"
#include "../util/mat3_orthonormalise.h"
#include "../util/segment_compute.h"
#include "../util/vec_add.h"
#include "../util/vec_length.h"
#include "../world/box_clamp.h"
#include "../world/box_set.h"
#include "../world/box_near.h"
#include "../world/obj_push.h"
static const char g_tagTl1m[8] = "TL1M";
static const float g_rangeOne = 1.0f;

// FUNCTION: HGSIM 0x100689c0
int __cdecl Unit_InsideBox(GearPtr a, GearPtr b, float x, float y, float z, float *outX, float *outY,
                         float *outZ)
{
    float p[3], q[3];
    union {
        float f;
        uint32_t u;
    } r[3];
    NodePtr node;
    union {
        float f;
        uint32_t u;
    } radius;

    (void)x;
    (void)y;
    (void)z;
    if (a == 0 || b == 0)
        return 0;
    node = (a->unit)->node;
    Node_GetPosition(NPTR(node), (uint32_t *)&p[0], (uint32_t *)&p[1], (uint32_t *)&p[2]);
    Node_WorldPoint(NPTR(node), (float *)&q[0], (float *)&q[1],
                 (float *)&q[2]);
    Vec_Add((b->unit)->posX.f32, (b->unit)->posY.f32, (b->unit)->posZ.f32, -p[0], -p[1], -p[2], &r[0].f,
                 &r[1].f, &r[2].f);
    Vec_RotateXYZ(r[0].f, r[1].f, r[2].f, -q[0], -q[1], -q[2], &r[0].u, &r[1].u, &r[2].u);
    radius.u = b->radius.u32;
    return Box_NearPoint((const float *)UADDR(a->unit, box[0]), r[0].f, r[1].f, r[2].f, radius.f, outX, outY, outZ);
}

/* The original's float arithmetic: each operation at 53-bit precision, stored as a float. */
static float W16_Sub(float a, float b)
{
    return (float)((double)a - b);
}

/* The push after a contact with the gear `gear` (record `other`): the direction [g_collide.push..60] from the offset
 * (dx, dy, dz) and its length `dist`, the new position at `reach` from the other unit's position, and the record's
 * push +0x548..+0x550 from half the speed difference (at least 1). A box unit (selfBox) keeps its position. */
static void W16_Push(GearPtr self, GearPtr other, UnitPtr gear, float *x, float *y, float *z,
                     const float d[3], float dist, float reach, int selfBox, const uint32_t saved[3])
{
    double q;
    float k;

    if (!(dist > g_rangeTiny)) {
        g_collide.push[1].u = 0;
        g_collide.push[0].u = g_collide.push[1].u;
        g_collide.push[2].u = 0x3f800000;
    } else {
        g_collide.push[0].f = (float)((double)d[0] / dist);
        g_collide.push[1].f = (float)((double)d[1] / dist);
        g_collide.push[2].f = (float)((double)d[2] / dist);
    }
    *x = (float)((double)g_collide.push[0].f * reach + gear->posX.f32);
    *y = (float)((double)g_collide.push[1].f * reach + gear->posY.f32);
    *z = (float)((double)g_collide.push[2].f * reach + gear->posZ.f32);
    q = Vec_Length(W16_Sub(self->at554[0], other->at554[0]), W16_Sub(self->at554[1], other->at554[1]),
                     W16_Sub(self->at554[2], other->at554[2])) /
        g_rangeTwo;
    k = (float)q;
    if (!(q >= g_rangeOne))
        k = 1.0f;
    self->at548.f32 = (float)((double)g_collide.push[0].f * k);
    self->at54c.f32 = (float)((double)g_collide.push[1].f * k);
    self->at550.f32 = (float)((double)g_collide.push[2].f * k);
    if (selfBox) {
        memcpy(x, &saved[0], 4);
        memcpy(y, &saved[1], 4);
        memcpy(z, &saved[2], 4);
    }
}

// FUNCTION: HGSIM 0x10066907
int __cdecl Unit_CollideUnits(GearPtr self, float *x, float *y, float *z, UnitPtr *hit)
{
    uint32_t saved[3], selfId = (self->unit)->number.u32;
    int selfBox = (self->unit)->at29c == 1, result = 0, i;
    float selfRadius = self->radius.f32;

    memcpy(&saved[0], x, 4);
    memcpy(&saved[1], y, 4);
    memcpy(&saved[2], z, 4);
    for (i = 0; i < g_unitCount; i++) {
        UnitPtr gear = PTRTAB(i);
        GearPtr other;
        int otherBox, counted;
        float d[3], dist, reach, out[3];
        double len;

        if (gear == 0 || gear->number.u32 == selfId)
            continue;
        other = gear->gearRec;
        otherBox = gear->at29c == 1;
        counted = Unit_IsVehicleKind((int32_t)gear->kind.u32);
        if (other == 0 || (counted != 0 && other->speedMode != 2) || (other->stateFlags & 0x100) != 0 ||
            ((other->unit)->flags.s16 & 0x4000) != 0)
            continue;
        if (gear->at084.u32 == selfId && i < (int)selfId) {
            if (other->mode.u32 == 4) {
                Gear_NetDamage(other);
                return result;
            }
            result = 1;
            *hit = gear;
            d[0] = W16_Sub(*x, gear->posX.f32);
            d[1] = W16_Sub(*y, gear->posY.f32);
            d[2] = W16_Sub(*z, gear->posZ.f32);
            dist = (float)Vec_Length(d[0], d[1], d[2]);
            reach = (float)((double)selfRadius + other->radius.f32);
            W16_Push(self, other, gear, x, y, z, d, dist, reach, selfBox, saved);
            return result;
        }
        d[0] = W16_Sub(*x, gear->posX.f32);
        d[1] = W16_Sub(*y, gear->posY.f32);
        d[2] = W16_Sub(*z, gear->posZ.f32);
        reach = (float)((double)selfRadius + other->radius.f32);
        len = Vec_Length(d[0], d[1], d[2]);
        dist = (float)len;
        if (len >= reach)
            continue;
        if (!selfBox && !otherBox) {
            if (other->mode.u32 == 4) {
                Gear_NetDamage(other);
                return result;
            }
            result = 1;
            *hit = gear;
            W16_Push(self, other, gear, x, y, z, d, dist, reach, selfBox, saved);
            return result;
        }
        if (!selfBox)
            result = Unit_BoxCollide(self, other, *x, *y, *z, &out[0], &out[1], &out[2]);
        else if (!otherBox)
            result = Unit_InsideBox(self, other, *x, *y, *z, &out[0], &out[1],
                                  &out[2]);
        else
            result = Unit_BoxesOverlap(self, other, &out[0], &out[1], &out[2]);
        if (result != 1)
            continue;
        if (other->mode.u32 == 4) {
            result = 0;
            Gear_NetDamage(other);
            continue;
        }
        result = 1;
        *hit = gear;
        W16_Push(self, other, gear, x, y, z, d, dist, reach, selfBox, saved);
    }
    return result;
}

#define W16_FABS hg_fabs

/* The original's x87 test v == c, which an unordered compare (NaN) also passes. */
static int W16_Zero(double v, double c)
{
    return !(v < c) && !(v > c);
}

/* The original's test of a move component: |v| below g_rangeTiny, or NaN. */
static int W16_Tiny(float v)
{
    return !(W16_FABS((double)v) >= g_rangeTiny);
}

// FUNCTION: HGSIM 0x100663c0
int __cdecl Unit_Move(GearPtr rec, MdlPtr *hitObject, UnitPtr *hitGear, float dx, float dy, float dz,
                         float *x, float *y, float *z)
{
    UnitPtr unit = rec->unit;
    float px = unit->posX.f32, py = unit->posY.f32, pz = unit->posZ.f32;
    float tx = (float)((double)px + dx), ty = (float)((double)py + dy), tz = (float)((double)pz + dz);
    Segment seg, seg2;
    float len, k, reach, push[3], s, back, d80, rest;
    MdlPtr object = 0;
    uint32_t kind;
    int result = 0;
    double dot, q, left;

    *x = tx;
    *y = ty;
    *z = tz;
    kind = unit->kind.u32;
    if (unit->number.u32 != g_playerSelf && rec->mode.u32 != 2 && rec->mode.u32 != 4) {
        rec->at4f4 = 0;
        return 0;
    }
    if (rec->speedMode != 2 && (kind == 8 || kind == 5)) {
        result = 0;
    } else if (Unit_CollideUnits(rec, x, y, z, hitGear) != 0) {
        unit->at084.u32 = (*hitGear)->number.u32;
        result = 1;
        rec->at4f4 += 1;
        *hitObject = 0;
    } else if (Obj_PushOutOfCells(rec, x, y, z, &object) != 0) {
        result = 1;
        rec->at4f4 += 1;
        *hitObject = object;
    } else {
        if (W16_Tiny(dx) && W16_Tiny(dy) && W16_Tiny(dz)) {
            if (rec->at4f4 != 0) {
                rec->at4f4 += 1;
                return (int)rec->at4f4;
            }
            return 0;
        }
        Box_Set(&seg, px, py, pz, tx, ty, tz);
        len = Segment_Length(&seg);
        k = seg.dirY.f32;
        if ((Bits_OfFloat(k) & 0x80000000u) != 0)
            k = -k;
        reach = (float)((double)rec->speedLimit.f32 * k + ((double)g_rangeOne - k) * rec->radius.f32);
        Segment_PointAt(&seg, (float)((double)len + reach));
        if (Collide_SegmentCellsSolid(&seg, &object) != 0) {
            *hitObject = object;
            if (*hitObject != 0 && (kind == 10 || kind == 4) &&
                Crt_StrNICmp((const uint8_t *)(*hitObject)->name, (const uint8_t *)g_tagTl1m, 4) == 0) {
                result = 0;
            } else {
                result = 1;
                rec->at4f4 += 1;
                if (W16_Zero((double)g_collide.push[0].f, (double)g_rangeZero) &&
                    W16_Zero((double)g_collide.push[1].f, (double)g_rangeZero) &&
                    W16_Zero((double)g_collide.push[2].f, (double)g_rangeZero) && object != 0) {
                    Box_Set(&seg2, object->bounds[0].world[0].f32, object->bounds[0].world[1].f32, object->bounds[0].world[2].f32, seg.endX.f32, seg.endY.f32,
                                 seg.endZ.f32);
                    Segment_Compute(&seg2);
                    g_collide.push[0].u = seg2.dirX.u32;
                    g_collide.push[1].u = seg2.dirY.u32;
                    g_collide.push[2].u = seg2.dirZ.u32;
                }
                dot = (double)g_collide.push[0].f * g_rangeTwo * seg.dirX.f32;
                dot = dot + (double)g_collide.push[1].f * g_rangeTwo * seg.dirY.f32;
                dot = dot + (double)g_collide.push[2].f * g_rangeTwo * seg.dirZ.f32;
                d80 = (float)dot;
                push[0] = (float)((double)seg.dirX.f32 - dot * g_collide.push[0].f);
                push[1] = (float)((double)seg.dirY.f32 - (double)d80 * g_collide.push[1].f);
                push[2] = (float)((double)seg.dirZ.f32 - (double)d80 * g_collide.push[2].f);
                q = Vec_Length(rec->at554[0], rec->at554[1], rec->at554[2]) / g_rangeFour;
                s = (float)q;
                rec->at548.f32 = (float)((double)push[0] * s);
                rec->at54c.f32 = (float)((double)push[1] * s);
                rec->at550.f32 = (float)((double)push[2] * s);
                back = (float)((double)Segment_Length(&seg) - reach);
                Segment_PointAt(&seg, back);
                left = (double)len - Segment_Length(&seg);
                rest = (float)left;
                if (left > (double)g_rangeZero) {
                    *x = (float)((double)push[0] * rest / g_rangeFour + seg.endX.f32);
                    *y = (float)((double)push[1] * rest / g_rangeFour + seg.endY.f32);
                    *z = (float)((double)push[2] * rest / g_rangeFour + seg.endZ.f32);
                } else {
                    memcpy(x, &seg.endX, 4);
                    memcpy(y, &seg.endY, 4);
                    memcpy(z, &seg.endZ, 4);
                }
            }
        }
    }
    if (result == 0) {
        rec->at4f4 = 0;
        *hitObject = 0;
    }
    return (int)rec->at4f4;
}
