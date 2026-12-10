#ifndef HG_SIM_WORLD_WORLD_READ_2_H
#define HG_SIM_WORLD_WORLD_READ_2_H
#include <stdint.h>
#include "../misc/fns_100d.h"

/* Reads a block whose header holds the size at +4 and two values at +8/+0xc; the payload starts at +0x10. Each output may be 0. */
void __cdecl World_ReadBlockHeader(void *block, uint32_t *out8, uint32_t *outC, uint32_t *payload);

#endif
