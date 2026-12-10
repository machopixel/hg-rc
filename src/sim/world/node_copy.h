#ifndef HG_SIM_WORLD_NODE_COPY_H
#define HG_SIM_WORLD_NODE_COPY_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/fx_draw.h"
#include "../libm/hg_math.h"

/*
 * Copies a node tree (first +4, next +8) into new 0x28-byte records (HeapAlloc of [0x1017b8f8]): +8 the node,
 * +0xc its +0, +0 / +4 the copies of its +4 / +8, +0x10.. its position (Node_GetLocalPosition), +0x1c.. Node_LocalPoint.
 * Returns the copy, 0 for a null node or a failed allocation.
 */
struct NodeCopy;
struct NodeCopy *__cdecl Node_CopyTree(NodePtr node);

#endif
