/*
 * Functions around 0x100a2823..0x100ad87d. Most work on the scene nodes of 0x100a9830 (0xa4 bytes: parent at +0,
 * first child at +4, next sibling at +8, two 3x4 matrices at +0xc and +0x4c, the vectors at +0x3c and +0x7c, the
 * object at +0x8c, flags at +0x94).
 */
#ifndef HG_SIM_UNSORTED_100A_W6G_H
#define HG_SIM_UNSORTED_100A_W6G_H
#include "../util/access.h"
#include "../fx/node_set.h"

#include <stdint.h>
#include "../files/settings_set_7.h"
#include "../render/scene_draw.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/*
 * Five vertices (x, y) = the ten integer arguments as floats, each with dword +0x10 = colour and +0x18 = 0xff000000
 * (the other fields are not set, as in the original), drawn through the function in dword 0x1014cb4c with
 * (5, vertices, colour). Returns what that function returns.
 */
uint32_t __cdecl Sim_100a2823(int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4,
                              uint32_t colour);

/* The drawing function the DLL stores in dword 0x1014cb4c: (vertex count, vertices of 0x24 bytes, colour/flags). */
typedef uint32_t(__cdecl *W6gDrawFn)(int, void *, uint32_t);

/*
 * New node of 0xa4 bytes: Heap_AllocRaw when flags bit 1 is set (flags +0x94 = 2), else HeapAlloc(dword 0x1017b8f8,
 * 1, 0xa4) when bit 2 is set (flags = 4); NULL when neither or when the allocation fails. Linked under parent (as
 * the last child with flags bit 0x10, else as the first), +0xc identity, +0x3c from Quat_FromAxisAngle(0, 0, 0, 0), +0x4c
 * and +0x7c copied from the parent (identity and Quat_FromAxisAngle without one); clears +0x8c, +0x90, +0x9c, +0xa0, sets
 * flags bit 0, +0x98 = dword 0x1014d1a8, which steps to ((v + 7) & 0x7f) + 0x40. Returns the node.
 */
NodePtr __cdecl Node_New(NodePtr parent, uint32_t flags);

/* The same set-up on the caller's node (always linked as the first child, flags +0x94 = 1). Returns the node. */
NodePtr __cdecl Node_InitChild(NodePtr parent, NodePtr node);

/* Copies the nine dwords src[0..8] to node+0xc, 0x10060d2e(src, node + 0x3c), sets bits 0x1 and 0x4000 of +0x94. */
void __cdecl Node_SetMatrix(NodePtr node, const void *src);

/*
 * Unlinks the node from its parent's child list, clears +0 and +8, copies the 0x30 bytes +0x4c to +0xc and the
 * 0x10 bytes +0x7c to +0x3c, sets bits 0x4000 and 0x1 and clears bit 0x8000 of +0x94; with an object at +0x8c: its
 * word +0x24 = 0xffff, Cell_Unlink and Cell_RelinkMoved on it; then Node_Update(node).
 */
void __cdecl Node_Detach(NodePtr node);

/*
 * For 0 < level < 16 and level greater than bits 4..7 of Model_LevelOf(object +0x8c): when the object's word +0x26
 * equals key, Model_SetLevelWord(object, level << 4); the same for every child (recursively).
 */
void __cdecl Node_SetLevel(NodePtr node, int level, uint32_t key);

/*
 * Unless node or its object (+0x8c) is NULL: Model_SetFlags2(object, 0x50), Node_Detach, Node_UnlinkTree, Node_UnlinkCellsTree,
 * Node_Update on the node, Slot_DeleteObjects(node).
 */
void __cdecl Node_Free(NodePtr node);

/*
 * Unless one of them is NULL: 0x100aaa08(b, a), Node_SetLocalPosition(b, 0, 0, 0), Node_LocalPoint(a, &x, &y, &z),
 * Node_SetRotation(b, x, y, z, 0).
 */
void __cdecl Node_AttachKeep(NodePtr a, NodePtr b);

/*
 * For 0 < kind < 0x40: kind 1 (src required), 2 (0x100585c4(-1) non-zero and src required) and 6 (0x100585c4(-1)
 * non-zero) take an entry from Attach_Take and fill it (kind at +4, src at +8, a float at +0x2c: 1000, 2000 or 1)
 * and its node (+0x30) and the node's object (+0x8c) from src; returns the entry's dword +0 (or -1 when no entry
 * was free, another kind is given, or a condition fails).
 */
int __cdecl Attach_Add(int kind, void *src);

/*
 * Unless dword obj[0x94] has bit 0x4000: keeps dwords obj[0x30], obj[0x34], obj[0x38] around 0x10060b76(obj + 0x3c, obj + 0xc)
 * (restoring them after it) and sets bit 0x4000.
 */
void __cdecl Node_RebuildLocal(NodePtr obj);

/* Copies 0x30 bytes from src to obj + 0xc, runs 0x10060d2e(src, obj + 0x3c) and sets bits 0x4001 of dword obj[0x94]. */
void __cdecl Node_SetWorld(NodePtr obj, const void *src);

/*
 * Tree walks over nodes with the first child at +4 and the next sibling at +8 (read after the child was handled).
 * Node_RelinkMovedTree: for node[0x8c] (a record) not 0 and whose word +2 does not have 0x70 in its mask 0xf0 runs Cell_RelinkMoved(record);
 * then itself on every child.
 */
void __cdecl Node_RelinkMovedTree(NodePtr node);

/* Obj_SetCellState(record, state) for node[0x8c] not 0, then itself (with state) on every child. */
void __cdecl Node_SetStateTree(NodePtr node, int32_t state);

/*
 * The first node of the tree (node itself first, then the children in depth-first order) whose string pointer node[0x90] is not 0
 * and equal to `name` ignoring case (_strcmpi); NULL when there is none.
 */
NodePtr __cdecl Node_FindByName(NodePtr node, const char *name);

/*
 * For 0 <= index < dword 0x1017d1c8 (record 0x101c57e0 + 0x34 * index): flags bit 0 stores vals[0..2] at +0x14 and
 * in the node (+0x30) and its object, bit 1 stores vals[3] at +0x20 and clears +0x28, bit 2 stores vals[4] at +0x24
 * and 1.0 at +0x2c.
 */
void __cdecl Attach_Set(int index, uint32_t flags, const uint32_t *vals);
#endif
