#ifndef HG_SIM_NET_NET_OBJECT_H
#define HG_SIM_NET_NET_OBJECT_H
#include <stdint.h>
#include "../misc/fns.h"
#include "net_on_2.h"

/* Tables behind the pointer at 0x1015d004, enabled by the word at 0x1015ec84. */
uint32_t __cdecl Net_ObjectOfKey(int16_t key);

int __cdecl Net_PlayerOfObject(uint32_t id);

#endif
