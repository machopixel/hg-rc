#ifndef HG_SIM_MISSION_MISSION_SET_H
#define HG_SIM_MISSION_MISSION_SET_H
#include <stdint.h>
#include "../fx/fx_move.h"

struct ChunkHead;
/*
 * Frees the block at 0x1017e688 (when set), clears 0x1017e688, 0x1017f118, 0x1017e690 and stores a copy of data
 * (its size is the dword data[4]) in a new heap block at 0x1017e688; 0x1017f118 = (size - 8) / 12. Returns 1;
 * 0 after 0x100bc280(0x3f, 0) when the allocation fails.
 */
int __cdecl Mission_SetData(const struct ChunkHead *data);

/*
 * As Mission_SetData for the slot data[8] of the tables 0x1017ee40 (block) and 0x1017ee80 (count (size - 8) / 0x97),
 * error code 0x40; the new block is also handed to 0x10078f60.
 */
int __cdecl Mission_SetSideData(const struct ChunkHead *data);

#endif
