/*
 * Functions at 0x100a6414..0x100ab0d6.
 */
#ifndef HG_SIM_UNSORTED_100A_W5C_H
#define HG_SIM_UNSORTED_100A_W5C_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Picks the 0x58-byte entry b[a[byte at a+a->dword4]] and calls 0x100a648c with its first three dwords and the
   dwords at a+0xc..0x14, and returns its result (the result was lost before). */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int __cdecl Poly_FacesCamera(const struct ModelPoly *a, const struct SceneVertex *table);
/* Once only (flag 0x8000 of obj+0x94): calls 0x10060b76 on obj+0x7c / obj+0x4c, keeping the dwords at obj+0x70..0x78, and sets the flag. */
void __cdecl Node_RebuildWorldOnce(NodePtr obj);
/* Calls 0x1006123b to build a 16-byte value, multiplies it into the one at obj+0x3c (Quat_Multiply), clears flag 0x4000 and sets flag 1 of obj+0x94. */
void __cdecl Node_Rotate(NodePtr obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
/* Depth-first searches of the tree (child at +4, sibling at +8) for the node whose string at +0x90 matches `name` per 0x100fc970. */
NodePtr __cdecl Node_FindByNameNoCase(NodePtr node, const char *name);
NodePtr __cdecl Node_FindByKeyName(NodePtr node, const char *key);
/* Walks the tree in reverse (sibling first); the first node with an object (+0x8c) whose word +0x26 equals `level` is published in 0x101c6504 / 0x101c64f4 and passed to 0x100aa8cb. */
void __cdecl Node_FindLevelReverse(NodePtr node, int level);

#endif
