#ifndef HG_SIM_NET_NET_RECEIVE_H
#define HG_SIM_NET_NET_RECEIVE_H
#include <stdint.h>
#include "../hud/hud_reset.h"

/*
 * Sets *out = 0x100 and calls HgNet_Receive (1.2: ANET's dpReceive, bound into [0x1015eab8]) up to three times as
 * f([0x1015ecd4], &a, &b, [0x10372d98], [0x1015d008], out). When a call returns 0 gives the 16-bit sender a. After three failures sets *out = 0 and gives 0xfa01 with
 * the upper half of the last return value in the upper half of eax (the callers store ax only).
 */
uint32_t __cdecl Net_Receive(uint32_t *out);

#endif
