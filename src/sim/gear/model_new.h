/*
 * 0x10008xxx: allocation of the blocks that hang in the list at dword +0x2c of an owner object.
 */
#ifndef HG_SIM_UNSORTED_1000_W4W_H
#define HG_SIM_UNSORTED_1000_W4W_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Allocates a mesh block with room for n vertices and m polygons (m = 1 when 0) from the game's heap, cleared. The
 * block has the float `key` (passed as its raw bits) as its range and no vertex or polygon in use. It is stored as the
 * owner's current block (Model_SetBlock) and put into the owner's list of blocks, ordered by ascending key (a new
 * block goes after equal keys). Returns the block, or 0 when owner is 0 or an allocation fails.
 * 1.2 made one allocation (0x18 + n*0x58 + m*0x28 + the corners' bytes) and kept the polygons' place as an offset cut
 * to 16 bits.
 */
struct MeshBlock *__cdecl Model_NewBlock(MdlPtr owner, uint32_t key, int n, int m);

/*
 * Allocates a 0xb4 byte record, sets its word +0 to the word of 0x1015d09c with bit 15 set, fills it through
 * Model_NewBlock(record, 0, a, b) and clears its fields (+0x34 = 4). Frees the record and returns 0 when that fails.
 */
MdlPtr __cdecl Model_NewBlockRecord(int a, int b);

#endif
