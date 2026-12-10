#ifndef HG_SIM_RENDER_RENDER_CLIP_5_H
#define HG_SIM_RENDER_RENDER_CLIP_5_H
#include <stdint.h>
#include "../world/node_world.h"

/* Returns 0x100a5d38(a, 0, b, 0) (the result was lost before). */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct ProjVertex *__cdecl Render_ClipEdgeNearCall(struct SceneVertex *a, struct SceneVertex *b);

#endif
