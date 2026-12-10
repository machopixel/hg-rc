/*
 * A scene-node release helper (0x10029b1f).
 */
#ifndef HG_SIM_UNSORTED_1002_W9H_H
#define HG_SIM_UNSORTED_1002_W9H_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- world/node_hide.c ---- */
/* Unless node is NULL: Node_UnlinkTree(node), Node_UnlinkCellsTree(node), Node_Update(node). */
void __cdecl Node_Hide(NodePtr node);

#endif
