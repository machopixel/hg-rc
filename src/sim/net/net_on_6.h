#ifndef HG_SIM_NET_NET_ON_6_H
#define HG_SIM_NET_NET_ON_6_H
#include <stdint.h>
#include "../gfx/lzw_add.h"

/*
 * obj is a record with an id byte at +4 and a table-0x109e8b40 index byte at +2.
 * Unless the id equals dword 0x1017b8c8 and when that table entry exists and
 * has dword +0x14 == 3: entry+0xc = id, entry+0x18 = 0.
 */
void __cdecl Net_OnOwner(const void *obj);

#endif
