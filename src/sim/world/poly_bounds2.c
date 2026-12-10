#include "poly_bounds2.h"
#include "../data/mesh.h"
#include "bits_of.h"

// FUNCTION: HGSIM 0x1003196f
int __cdecl Poly_Bounds2D(const ModelPoly *list, const MeshBlock *scene, float xLo, float xHi, float zLo, float zHi, uint32_t *yMin, uint32_t *yMax)
{
    const ModelPoly *poly = list;
    int count = poly->count;
    const SceneVertex *first = MESH_VERTS(scene);
    float minX = Float_OfBits(0x7f7fc99eu), minY = minX, minZ = minX;
    float maxX = Float_OfBits(0xff7fc99eu), maxY = maxX, maxZ = maxX;
    uint32_t minYBits = Bits_OfFloat(minY), maxYBits = Bits_OfFloat(maxY);
    int i;

    for (i = 0; i < count; i++) {
        const SceneVertex *v = &first[POLY_CORNERS(poly)[i]];
        float x = v->world[0].f32, y = v->world[1].f32, z = v->world[2].f32;

        if (!(x >= minX))
            minX = x;
        if (!(y >= minY)) {
            minY = y;
            minYBits = v->world[1].u32;
        }
        if (!(z >= minZ))
            minZ = z;
        if (x > maxX)
            maxX = x;
        if (y > maxY) {
            maxY = y;
            maxYBits = v->world[1].u32;
        }
        if (z > maxZ)
            maxZ = z;
    }
    if (minX > xHi || !(maxX >= xLo) || minZ > zHi || !(maxZ >= zLo))
        return 0;
    *(u32a *)yMin = minYBits;
    *(u32a *)yMax = maxYBits;
    return 1;
}
