#include "../data/gearblock.h"
#include "../hud/hud_radar.h"
#include "../data/units.h"
#include "vec_add.h"
#include <stdint.h>
#include "../hud/mat2_get.h"
#include "../weapon/gear_explode.h"
#include "../fx/vec_length.h"
#include "../world/node_world.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "unit_corners.h"
#include "../util/mat2_get.h"
#include "../util/mat3_orthonormalise.h"
#include "../util/vec_add.h"
#include "../world/box_clamp.h"

// FUNCTION: HGSIM 0x10068e77
int __cdecl Unit_CornersInBox(GearPtr a, GearPtr b, float *outX, float *outY, float *outZ)
{
    union {
        float f;
        uint32_t u;
    } aPos[3], aAng[3], bPos[3], bAng[3], p[3];
    const float *box;
    int i, j, k, inside = 0;

    Node_GetPosition(a->unit->node, &aPos[0].u, &aPos[1].u, &aPos[2].u);
    Node_WorldPoint(a->unit->node, (float *)&aAng[0].u, (float *)&aAng[1].u,
                 (float *)&aAng[2].u);
    Node_GetPosition(b->unit->node, &bPos[0].u, &bPos[1].u, &bPos[2].u);
    Node_WorldPoint(b->unit->node, (float *)&bAng[0].u, (float *)&bAng[1].u,
                 (float *)&bAng[2].u);
    box = (const float *)UADDR(b->unit, box[0]);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                p[0].f = Mat2_Get(box, 0, i);
                p[1].f = Mat2_Get(box, 1, j);
                p[2].f = Mat2_Get(box, 2, k);
                Vec_RotateXYZ(p[0].f, p[1].f, p[2].f, bAng[0].f, bAng[1].f, bAng[2].f, &p[0].u, &p[1].u, &p[2].u);
                Vec_Add(p[0].f, p[1].f, p[2].f, bPos[0].f, bPos[1].f, bPos[2].f, &p[0].f, &p[1].f, &p[2].f);
                Vec_Add(p[0].f, p[1].f, p[2].f, -aPos[0].f, -aPos[1].f, -aPos[2].f, &p[0].f, &p[1].f,
                             &p[2].f);
                Vec_RotateXYZ(p[0].f, p[1].f, p[2].f, -aAng[0].f, -aAng[1].f, -aAng[2].f, &p[0].u, &p[1].u,
                             &p[2].u);
                inside = Box_ContainsPoint((const float *)UADDR(a->unit, box[0]), p[0].f, p[1].f, p[2].f);
                if (inside != 0) {
                    if (outX != 0 && outY != 0 && outZ != 0) {
                        *(u32a *)outX = p[0].u;
                        *(u32a *)outY = p[1].u;
                        *(u32a *)outZ = p[2].u;
                    }
                    return inside;
                }
            }
        }
    }
    return inside;
}
