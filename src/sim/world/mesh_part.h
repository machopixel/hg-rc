#ifndef HG_SIM_WORLD_MESH_PART_H
#define HG_SIM_WORLD_MESH_PART_H
#include <stdint.h>
#include "../ai/display_restart.h"
#include <stddef.h>

/*
 * Bounding box and centre of the vertices listed by `part`: centre (*cx, *cy, *cz), minimum
 * and maximum of x, y and z as raw float dwords. Does nothing when any pointer is NULL. A
 * minimum is replaced unless the new value is >= it (so a NaN replaces), a maximum only when
 * the new value is > it. Start values are +-3.3999e38 (0x7f7fc99e, 0xff7fc99e).
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
void __cdecl Mesh_PartBounds(const struct MeshBlock *obj, const struct ModelPoly *part, float *cx, float *cy, float *cz, uint32_t *minx, uint32_t *maxx,
                          uint32_t *miny, uint32_t *maxy, uint32_t *minz, uint32_t *maxz);

/*
 * Average position of the vertex records of the model block at [[obj+0x18]+0x30] (count: signed
 * word at +4, records from +0x18) into obj+0x20..+0x28, plus the floats at obj+4..+0xc. Returns
 * 1, or 0 when obj, obj+0x18 or that block is NULL.
 */
int __cdecl Obj_AverageVertex(uint8_t *obj);

#endif
