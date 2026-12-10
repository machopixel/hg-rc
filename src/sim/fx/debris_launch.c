#include "../world/collide_nearest.h"
#include "../data/scenenode.h"
#include "../data/modelobject.h"
#include "vec_length.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../data/debris.h"
#include "../data/consts9.h"
#include "../data/state9.h"
#include "debris_launch.h"
#include "../util/vec_length.h"
static const float g_shotKZeroB = 0.0f;  /* (was 0x1011129c) */
static const float g_shotK1024 = 1024.0f;  /* (was 0x10111284) */

/* (random int) / (A * B) * C, the way the first three fields are made. */
static float Spread(int32_t r)
{
    return (float)((double)r / ((double)g_shotK1024 * g_massScale) * g_shotKFourB);
}

/* (random int) * C / A, the way the next three are made. */
static float Unit(int32_t r)
{
    return (float)((double)r * g_shotKHalfD / g_shotK1024);
}

// FUNCTION: HGSIM 0x10028c6f
void __cdecl Debris_RandomVelocity(int index)
{
    DebrisRecord *rec = &g_debris[index];
    MdlPtr owner;

    if (rec->object == 0)
        return;
    owner = rec->object->object;
    rec->vel[0].f = Spread((int32_t)Rand_NextTable());
    rec->vel[2].f = Spread((int32_t)Rand_NextTable());
    rec->vel[1].f = Spread((int32_t)(Rand_NextTable() + 0x400));
    rec->spin[0].f = Unit((int32_t)Rand_NextTable());
    rec->spin[1].f = Unit((int32_t)Rand_NextTable());
    rec->spin[2].f = Unit((int32_t)Rand_NextTable());
    if (owner != 0) {
        rec->pos[0].u = owner->bounds[0].world[0].u32;
        rec->pos[1].f = (float)((double)owner->bounds[0].world[1].f32 + owner->bounds[0].local[1].f32);
        rec->pos[2].u = owner->bounds[0].world[2].u32;
    }
}

// FUNCTION: HGSIM 0x1002977e
void __cdecl Debris_Launch(int index, float x, float y, float z)
{
    DebrisRecord *rec = &g_debris[index];
    double len1;
    float len1F, len2F, scale;
    double len2;

    if (rec->object == 0)
        return;
    len1 = Vec_Length(x, y, z);
    len1F = (float)len1;
    if (!(len1 < g_shotKZeroB || len1 > g_shotKZeroB))
        return;
    Debris_RandomVelocity(index);
    len2 = Vec_Length(rec->vel[0].f, rec->vel[1].f, rec->vel[2].f);
    len2F = (float)len2;
    if (len2 > len1F) {
        scale = (float)((double)len1F * g_shotKTwoB / len2F);
        rec->vel[0].f = (float)((double)rec->vel[0].f * scale);
        rec->vel[1].f = (float)((double)rec->vel[1].f * scale);
        rec->vel[2].f = (float)((double)rec->vel[2].f * scale);
    }
    rec->vel[0].f = (float)((double)rec->vel[0].f + x);
    rec->vel[1].f = (float)((double)rec->vel[1].f + y);
    rec->vel[2].f = (float)((double)rec->vel[2].f + z);
}
