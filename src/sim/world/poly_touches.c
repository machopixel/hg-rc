#include "../render/mat3_mul.h"
#include "../data/pointlight.h"
#include "../data/mesh.h"
#include "../hud/render_submit.h"
#include "../util/util_defs.h"
#include "../data/renderstate.h"
#include "poly_touches.h"

// FUNCTION: HGSIM 0x1005897b
int __cdecl Poly_TouchesCube(const ModelPoly *poly, const SceneVertex *verts, const struct PointLight *box)
{
    float cx = box->p.pos[0].f32;
    float cy = box->p.pos[1].f32;
    float cz = box->p.pos[2].f32;
    float r = box->p.radius.f32;
    float maxX = (float)((double)cx + (double)r);
    float maxY = (float)((double)cy + (double)r);
    float maxZ = (float)((double)cz + (double)r);
    float minX = (float)((double)cx - (double)r);
    float minY = (float)((double)cy - (double)r);
    float minZ = (float)((double)cz - (double)r);
    int found = 0;
    int i;
    int count;

    if (poly == 0 || verts == 0)
        return 0;
    count = poly->count;
    for (i = 0; i < count && !found; i++) {
        const SceneVertex *v = &verts[POLY_CORNERS(poly)[i]];
        float x = v->world[0].f32;
        float y = v->world[1].f32;
        float z = v->world[2].f32;

        if (X87_ABOVE(x, maxX) || X87_BELOW(x, minX))
            continue;
        if (X87_ABOVE(y, maxY) || X87_BELOW(y, minY))
            continue;
        if (X87_ABOVE(z, maxZ) || X87_BELOW(z, minZ))
            continue;
        found = 1;
    }
    return found;
}
