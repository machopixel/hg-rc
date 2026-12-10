/*
 * Game functions of HGSIM.DLL around 0x100d0000..0x100dffff with a stack overflow in the original, settled by
 * the shipped data.
 */
#ifndef HG_SIM_UNSORTED_100D_W14_H
#define HG_SIM_UNSORTED_100D_W14_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Places the object of an OBJ chunk of a world file (chunk: words +8 key, +0xa parent, +0xc state, ints +0xe..+0x2e
 * scale, angles (times [0x1012bd88]) and position, +0x34 colour, word +0x38 for the reports, the name at +0x3a).
 * Its WTB resource (0x100ba7d5, [0x1014cedc]) must load (else report 0x38). With add (and [0x101507f8] != -1) it
 * only becomes a scene entry (Node_AddNamed, parent from Node_IndexOfValue). With deferred and room in the list
 * ([0x101c42a0] < [0x101a1160]) it becomes a unit (Slot_AddRecord, keys in the lists [0x1017d1f8] / [0x1017d1f4]).
 * Otherwise the model is read (Wtb_Read; a name starting with 'o' also loads its SDF part list: "oc..." each
 * part as its own model, other "o..." added to the main one with Wtb_ReadInto), coloured, given its state (0..8,
 * else 4; names starting "tl1m" / "TL1M" 8) and key (Model_AddPair), and placed: under the world for parent -2
 * (matrix from Mat_FromAngles), else as a node (and the parts as nodes) under the parent's node (Model_PairFind /
 * Model_Owner).
 */
void __cdecl World_PlaceObject(uint8_t *chunk, uint32_t unused, uint32_t owner, int32_t add, int32_t deferred,
                          uint32_t side);

#endif
