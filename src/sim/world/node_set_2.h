/*
 * Small functions of HGSIM.DLL between 0x100a773b and 0x100ae470.
 */
#ifndef HG_SIM_UNSORTED_100A_W5Z_H
#define HG_SIM_UNSORTED_100A_W5Z_H
#include "../util/access.h"
#include "../render/node_set.h"

#include <stdint.h>
#include "../data/vertex.h"
#include "../files/archive_free_2.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Calls the original 0x100a9c25(obj), then returns the original 0x10060681(obj+0xc, a, b, c). */
uint32_t __cdecl Node_LocalPoint(NodePtr obj, float *a, float *b, float *c);

/* Calls the original 0x1006123b(a, b, c, d, obj+0x3c), then clears bit 0x4000 and sets bit 1 of the dword at obj+0x94. */
void __cdecl Node_SetRotation(NodePtr obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d);

/*
 * With blk = dword at obj+0x30 and t = dword at obj+0x28: calls the original 0x100a9ba7(t),
 * Model_TransformBlock(blk, t+0x4c) and stores the dword at obj+0x9c at blk+0x10.
 */
void __cdecl Node_TransformMesh(MdlPtr obj);

/* Cell_Hide(dword at obj+0x8c) when that is not 0; then the same for each node of the chain that starts at obj+4 (next at +8), each one recursively. */
void __cdecl Node_UnlinkCellsTree(NodePtr obj);

/*
 * Lowers the dword 0x1017d174 by 0x40, clears the byte at +0x29 of the address it now holds and,
 * unless that address minus 0xc8 is above (unsigned) the dword 0x1017d178, clears the dword
 * 0x101c9ea4. Returns the new address.
 */
ProjVertex *__cdecl Poly_PopBlock(void);

/* Stores the low word of v at +0x24 of the node at obj+0x8c when that is not 0, then does the same recursively for the chain that starts at obj+4 (next at +8). */
void __cdecl Node_SetKeyTree(NodePtr obj, uint32_t v);

#endif
