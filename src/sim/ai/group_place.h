/*
 * The group position update (0x100527fa).
 */
#ifndef HG_SIM_UNSORTED_1005_W9H_H
#define HG_SIM_UNSORTED_1005_W9H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- ai/group_place.c ---- */
/*
 * For group index < 16 whose leader idx (dword g_groups[].leader + index * 0x6c) is below [0x1015dc64]: the leader's
 * record PTRTAB(idx) gets +0x58 = a, +0x5c = b, +0x60 = c, +0x68 = d, its node +0x48 Node_SetLocalPosition(node, a,
 * b, c), Node_SetRotation(node, 0, d, 0, 0) and Node_Update(node); every record PTRTAB(i) of the group (dword +8 ==
 * index) gets the same with the point Unit_TargetPoint(i, &x, &y, &z) (x, b, y, z) and returns 1. Always copies the
 * 0x30-byte matrix Node_WorldMatrix(PTRTAB(idx) +0x48) to g_groups[].matrix + index * 0x6c. For index >= 16 the
 * original reads idx from an uninitialised local (not reproducible; the C uses 0 there).
 */
int __cdecl Group_PlaceLeader(int index, uint32_t a, uint32_t b, uint32_t c, uint32_t d);

#endif
