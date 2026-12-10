#ifndef HG_SIM_RENDER_SCENE_DRAW_H
#define HG_SIM_RENDER_SCENE_DRAW_H
#include <stdint.h>
#include "../world/node_set_3.h"

/*
 * Unless ctx, node or the node's object (+0x8c) is NULL: Node_TransformMesh(object) when its +0x9c differs from +0x10 of its
 * mesh (+0x30); when bits 0x70 of the object's word +2 are clear, Render_DrawPartFog(ctx, part) for each of the (word +6)
 * parts of 0x28 bytes at mesh + dword mesh+8; then the same for every child.
 */
void __cdecl Scene_DrawNode(void *ctx, NodePtr node);

#endif
