/*
 * A function of HGSIM.DLL around 0x100a9000 that allocates a record.
 */
#ifndef HG_SIM_UNSORTED_100A_W4V_H
#define HG_SIM_UNSORTED_100A_W4V_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Gear_AllocRecord without the entry loop: allocates the record, fills +0x84/+0x88/+0x8c, record[0] = owner, clears the
 * ten dwords from +0x498, sets owner[0x28] = record and owner[0x2c] = 0xc51, then Gear_LinkControlHeaders(record). Returns 1,
 * 0 when the allocation fails. The first argument is unused.
 */
int __cdecl Gear_AllocControlHeaders(uint32_t unused, UnitPtr owner);

#endif
