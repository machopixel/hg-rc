#ifndef HG_SIM_NET_NET_READY_H
#define HG_SIM_NET_NET_READY_H
#include <stdint.h>

/* Returns 1 when the dword at 0x1015ec84 is 0, otherwise whether Net_JoinSession() is not 0. */
int __cdecl Net_Ready(void);

#endif
