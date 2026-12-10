#ifndef HG_SIM_AI_ENTRY_CLAIM_H
#define HG_SIM_AI_ENTRY_CLAIM_H
#include "../util/access.h"
#include <stdint.h>
#include "../misc/fns.h"
#include "../net/net_on_2.h"

/* Table of 0x44-byte entries at g_entries +0x4, count at g_entries. */
int __cdecl Entry_InUse(const unsigned char *entry);

int __cdecl Entry_UnitId(const unsigned char *entry);

int __cdecl Entry_Claim(unsigned char *entry, UnitPtr src);

int __cdecl Entry_Release(unsigned char *entry, const unsigned char *src);

unsigned char *__cdecl Entry_Get(int index);

#endif
