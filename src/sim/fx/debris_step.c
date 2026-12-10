#include "fx_switch.h"
#include "../data/fadeslot.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include <string.h>
#include "../world/cache_dump.h"
#include "shot_unwatch.h"
#include "../world/collide_nearest.h"
#include "../world/collide_segment.h"
#include "../world/obj_ray.h"
#include "../world/model_radius.h"
#include "../world/entry_find.h"
#include "../hud/cell_for.h"
#include "node_set.h"
#include "../world/node_find.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../view/mat3x4_invert.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../world/node_hide.h"
#include "../data/world.h"
#include "../data/debris.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../crt/crt_str_2.h"
static const char g_strWRFB[4] = "WRF";  /* WRF (was 0x101352f4) */
static const char g_strWBZB[4] = "WBZ";  /* WBZ (was 0x101352f8) */
static const float g_shotKTiny = 1.00000001e-07f;  /* (was 0x10111294) */
static const float g_shotKMinus0Point552486 = -0.552486181f;  /* (was 0x10111298) */

// FUNCTION: HGSIM 0x10029067
void __cdecl Debris_TickAll(void)
{
    int i;

    for (i = 0; i < 0x80; i++)
        Debris_Step(i);
    for (i = 0; i < 0x80; i++) {
        FadeSlot *e = FADESLOT(i);

        if (e->inUse == 1 && (int32_t)(g_simTime - e->start) > 0x712 && g_missionOver == 0) {
            Obj_Release((void *)(uintptr_t)e->node, ObjectDoneRt_Of(e->done));
            FadeSlot_SetBlank(e, g_debrisTable.entryBlank);
        }
    }
}

/* Float at a byte offset / its bits. */

// FUNCTION: HGSIM 0x10029421
void __cdecl Debris_Step(int index)
{
    DebrisRecord *e = &g_debris[index];
    MdlPtr model;
    uint32_t x, y, z;           /* [ebp-0x28], [ebp-0x30], [ebp-0x3c] */
    float radius, ground, vy, dv, newY;
    double ticks, sum;
    int bounced = 0, fast;
    float mx, my, mz, rx, ry, rz;
    uint32_t ox, oy, oz, nx, ny, nz;  /* 1.2: [ebp-0x38], [ebp-0x40], [ebp-0x44]; the node after the move */

    if (e->object == 0)
        return;
    model = Node_Object(NPTR(e->object));
    radius = Obj_GetSphere(model, &x, &y, &z);
    x = e->pos[0].u;
    ox = x;
    y = e->pos[1].u;
    oy = y;
    z = e->pos[2].u;
    oz = z;
    y = Bits_OfFloat((float)((double)Float_OfBits(y) - (double)radius / (double)g_shotKTwoB));
    vy = e->vel[1].f;
    fast = (double)vy > (double)g_shotKTiny;
    ticks = (double)((s32a)g_frameTime);
    {
        double g = ticks * (double)e->fall.f;

        dv = (float)g;
        newY = (float)(((g * (double)g_shotKHalfD + (double)vy) * ticks) + (double)Float_OfBits(y));
    }
    sum = (double)vy + (double)dv;
    vy = (float)sum;
    if (!(sum >= (double)g_shotKTiny)) {
        ground = (float)Cell_TestPoint(Float_OfBits(x), Float_OfBits(y), Float_OfBits(z));
        if (!((double)newY > (double)ground)) {
            if (fast) {
                NodePtr o = NPTR(e->object);
                const char *name = o->name;

                if (name != 0 && (Crt_StrStr(name, (g_strWRFB)) != 0 ||          /* "WRF" */
                                  Crt_StrStr(name, (g_strWBZB)) != 0))           /* "WBZ" */
                    Part_UpdatePosition(o);
                else
                    Node_Hide(o);
                bounced = 1;
            }
            if ((double)vy > (double)g_shotKMinus0Point552486)
                bounced = 1;
            newY = ground;
            vy = (float)-((double)vy / (double)g_shotKFourB);
            if (Rand_Mod(100) < 0x32) {
                vy = (float)((double)vy / (double)g_shotKTwoB);
                e->vel[0].f = (float)-((double)e->vel[0].f / (double)g_shotKTwoB);
                e->vel[2].f = (float)-((double)e->vel[2].f / (double)g_shotKTwoB);
            }
            e->spin[0].f = (float)-((double)e->spin[0].f / (double)g_shotKTwoB);
            e->spin[1].f = (float)-((double)e->spin[1].f / (double)g_shotKTwoB);
            e->spin[2].f = (float)-((double)e->spin[2].f / (double)g_shotKTwoB);
        }
    }
    e->vel[1].f = vy;
    mx = (float)(ticks * (double)e->vel[0].f);
    my = (float)((double)newY - (double)Float_OfBits(y));
    mz = (float)(ticks * (double)e->vel[2].f);
    rx = (float)(ticks * (double)e->spin[0].f);
    ry = (float)(ticks * (double)e->spin[1].f);
    rz = (float)(ticks * (double)e->spin[2].f);
    e->pos[0].f = (float)((double)e->pos[0].f + (double)mx);
    e->pos[1].f = (float)((double)e->pos[1].f + (double)my);
    e->pos[2].f = (float)((double)e->pos[2].f + (double)mz);
    Node_SetLocalPosition(NPTR(e->object), e->pos[0].u,
                 Bits_OfFloat((float)((double)e->pos[1].f - (double)model->bounds[0].local[1].f32)), e->pos[2].u);
    Node_Rotate(NPTR(e->object), Bits_OfFloat(rx), Bits_OfFloat(ry), Bits_OfFloat(rz), 0);
    Obj_RebuildPivot(NPTR(e->object));
    if (bounced) {
        g_debrisTable.entryCount = g_debrisTable.entryCount - 1;
        Debris_Clear(index);
    } else if (W32_PARTICLES()) {
        /* 1.2 (0x1001ef21): smoke along the piece's move this frame */
        Node_GetPosition(NPTR(e->object), &nx, &ny, &nz);
        Smoke_Start(Float_OfBits(ox), Float_OfBits(oy), Float_OfBits(oz),
                       (float)((double)Float_OfBits(nx) - (double)Float_OfBits(ox)),
                       (float)((double)Float_OfBits(ny) - (double)Float_OfBits(oy)),
                       (float)((double)Float_OfBits(nz) - (double)Float_OfBits(oz)));
    }
}
