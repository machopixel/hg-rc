#ifndef HG_SIM_FX_DEBRIS_FIND_H
#define HG_SIM_FX_DEBRIS_FIND_H
#include <stdint.h>
#include "../world/debris_find.h"

/* 1 when none of the 0x80 entries of 0x30 bytes at g_debris +0x4 has a zero dword at +0 (no free entry), else 0. */
int __cdecl Debris_IsFull(void);

/* Index of the first of those 0x80 entries whose dword +0 is `key`, or -1. */
int __cdecl Debris_Find(const void *key);

#endif
