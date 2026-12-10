#ifndef HG_SIM_AI_GROUP_SET_3_H
#define HG_SIM_AI_GROUP_SET_3_H
#include <stdint.h>
#include "../fx/fx_move.h"

struct ChunkHead;
/*
 * For each of the (data[4] - 8) / 0x18 entries (0x18 bytes from data + 8: two dwords, then a name): stores the
 * dwords in the 0x6c-byte records at g_groups[].force (+0 and +8) and the second one also at 0x109b8400 + 4 * first;
 * Group_FindName(i, name) with the text [0x1017e6b0] for the entry [g_ownSide] and [0x1017e6b4] for the others
 * when set, else the entry's own name; then clears the record's dword +4.
 */
void __cdecl Group_SetRecords(const struct ChunkHead *data);

#endif
