/*
 * Functions around 0x10040000..0x1004e000: record copies and the builders of the packed words that
 * GearWord_Field0Plus6 .. GearFlags_Bit5 take apart.
 */
#ifndef HG_SIM_UNSORTED_1004_W2I_H
#define HG_SIM_UNSORTED_1004_W2I_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#include "../ai/weapon_select_2.h"

/* ---- net/net_on_3.c ---- */
/*
 * p points to a small record: byte +2 is an index into the table 0x109e8b40,
 * word +3 a bit mask. Does nothing unless that table entry exists, is not the
 * entry [0x1017b8c8] (also not when its dword +0x14 is 3 and +0xc is
 * [0x1017b8c8]) and the index is below the signed dword [0x1015dc64]. For
 * each of the 8 low bits of the mask that is set, the matching 0x128-byte
 * record of the entry's block (block = dword +0x28; its list pointer is at
 * +0x84) gets state 2 (dword +8), the block's selected record (+0x4fc)
 * becomes that one and the flag dword 0x101853c0[bit] is set; the mask word is
 * shifted down as it goes. Ends with Weapon_ApplySelection(block).
 */
void __cdecl Net_OnUnitFlags(void *p);
/* Copies fields of the record src (+0x180.., +0x198, +0x1a0..+0x1ae, +0x23e, +0x242) into the packed record dst (+0 .. +0x1e). */
void __cdecl Net_PackUnitOrders(void *dst, UnitPtr src);
/* Copies byte +4 and byte +2 of p to bytes +0x138 and +0x137 of the record at dword 0x1015d004. */
void __cdecl Net_OnSideCounts(void *p);

#endif
