#ifndef HG_SIM_WORLD_POLY_TOUCHES_H
#define HG_SIM_WORLD_POLY_TOUCHES_H
#include <stdint.h>
#include "../render/mat3_mul.h"

/*
 * Polygon record (word +2 = vertex count, dword +4 = offset of the byte list of vertex numbers,
 * see world/poly_contains.h) against the cube around a point: the floats at box+0x14, +0x18, +0x1c
 * are the centre and the float at +0x3c the half-size. Returns 1 as soon as one vertex (0x58-byte
 * vertices, x/y/z at +0xc/+0x10/+0x14) lies inside the cube (not above centre + size and
 * not below centre - size, per axis), else 0 (also for a null poly or verts).
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct PointLight;
int __cdecl Poly_TouchesCube(const struct ModelPoly *poly, const struct SceneVertex *verts, const struct PointLight *box);

#endif
