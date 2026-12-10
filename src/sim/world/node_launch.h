#ifndef HG_SIM_WORLD_NODE_LAUNCH_H
#define HG_SIM_WORLD_NODE_LAUNCH_H
#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../render/archive_item.h"

/*
 * Walks the scene node tree depth first, next sibling (+8) first: the first node whose object's word +0x26
 * equals key gets Obj_ReleaseTree(first child, 0x100020e5, key) and Fade_Start(node, 0x100020e5, key), and its
 * children are not walked.
 */
void __cdecl Node_LaunchKey(NodePtr node, uint32_t key);

/*
 * Builds up to 64 flat squares: clears 0x1017d1d0..0x1017d1dc and 0x1017d1cc; each is an object of
 * Model_NewBlockRecord(4, 1, 0x10, &extra) (none: stop) with the corners (+-1000, 0, +-1000), one polygon of id
 * 0x9000 | i (Model_AddFace, fields +0x10 and +0x1c = 1.0, the others 0) over the four corners, a scene node
 * Node_New(0, 0xc) linking both ways, and the usual updates; the counts 0x1017d1c8 (+1 each) and slot tables
 * 0x101c56c0 / 0x101c57e0 (0x34 bytes: index, node +0x30, cleared +4..+0x10) are filled. 0x1017d1c4 = count - 1.
 */
void __cdecl Shadow_Build(void);

#endif
