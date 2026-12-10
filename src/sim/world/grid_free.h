/* Originals in 0x10030150..0x1003913b: block lists and small heap users. */
#ifndef HG_SIM_UNSORTED_1003_W4U_H
#define HG_SIM_UNSORTED_1003_W4U_H

#include "../util/access.h"
#include <stdint.h>
#include "../misc/misc_refresh.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */

#endif

/* Allocates an 8-byte list node (not zeroed) from the game heap; returns it or NULL. */
struct ModelGridItem;
struct ModelGridItem *__cdecl ListNode_Alloc(void);
/* Allocates 0x644 bytes (not zeroed) and sets the six dwords at +0, +8, +0x10 to 0x7f7fc99e and at +4, +0xc, +0x14 to 0xff7fc99e. Returns the block, or NULL. */
struct ModelGrid;
struct ModelGrid *__cdecl Grid_New(void);
struct ModelGrid;
/* For a non-NULL owner: List_FreeNodes on each of the 7 x 7 list records (32 bytes each, row stride 0xe0) from +0x24, then frees the owner. */
void __cdecl Grid_Free(struct ModelGrid *owner);
/*
 * Searches the records of the doubly linked list whose last record is the dword 0x109e3760 (links: previous at
 * +0x690, next at +0x694; dword 0x109e3770 is the first) from the last backwards for the one whose first dword equals
 * `key`. That record is unlinked (the heads are fixed up), passed to Gear_LoadSlotImage(other, record) and freed.
 */
void __cdecl Part_ListFind(NodePtr key, GearPtr other);

#endif
