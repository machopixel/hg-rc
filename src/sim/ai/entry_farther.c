#include "entry_farther.h"
#include "../data/units.h"
#include "ai_fp.h"
#include "../misc/fns.h"
#include "entry_nearest.h"
#include "entry_claim.h"

// FUNCTION: HGSIM 0x100c3f0c
int __cdecl Entry_SideOfLine(UnitPtr a, UnitPtr b, const void *entry)
{
    float ax, ay, az, bx, by, bz;
    float dx, dy, dz, between, da, db;
    int side;

    if (a == 0 || b == 0 || entry == 0)
        return -1;
    ax = a->posX.f32;
    ay = a->posY.f32;
    az = a->posZ.f32;
    bx = b->posX.f32;
    by = b->posY.f32;
    bz = b->posZ.f32;
    dx = (float)((double)ax - (double)bx);
    dy = (float)((double)ay - (double)by);
    dz = (float)((double)az - (double)bz);
    between = (float)(((double)dx * (double)dx + (double)dy * (double)dy) + (double)dz * (double)dz);
    da = (float)Entry_DistSq(entry, ax, ay, az);
    db = (float)Entry_DistSq(entry, bx, by, bz);
    side = Entry_Between(entry, ax, ay, az, bx, by, bz);
    if (!(da >= between) && !(da >= db) && side == 1)
        return 1;
    return 0;
}

// FUNCTION: HGSIM 0x100c4265
int __cdecl Entry_Nearer(int a, int b, int unused, UnitPtr obj)
{
    float da, db;
    const unsigned char *ea, *eb;

    (void)unused;
    if (a == -1)
        return b;
    ea = Entry_Get(a);
    eb = Entry_Get(b);
    da = (float)Entry_DistSq(ea, obj->posX.f32, obj->posY.f32, obj->posZ.f32);
    db = (float)Entry_DistSq(eb, obj->posX.f32, obj->posY.f32, obj->posZ.f32);
    return !(da >= db) ? a : b;
}

// FUNCTION: HGSIM 0x100c4323
int __cdecl Entry_Farther(int a, int b, int unused, UnitPtr obj)
{
    float da, db;
    const unsigned char *ea, *eb;

    (void)unused;
    if (a == -1)
        return b;
    ea = Entry_Get(a);
    eb = Entry_Get(b);
    da = (float)Entry_DistSq(ea, obj->posX.f32, obj->posY.f32, obj->posZ.f32);
    db = (float)Entry_DistSq(eb, obj->posX.f32, obj->posY.f32, obj->posZ.f32);
    return da > db ? a : b;
}
