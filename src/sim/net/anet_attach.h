#ifndef HG_SIM_NET_ANET_ATTACH_H
#define HG_SIM_NET_ANET_ATTACH_H
#include <stdint.h>
#include "../ai/entry_collect.h"
#include "../util/access.h"

/* [0x1015eb68] = HgNet_Present() (1.2: GetModuleHandleA("ANET2.DLL") and the 55-name binding 0x1003be30); returns it:
   non-zero when the shell has opened a network session. */
uint32_t __cdecl Net_AttachSession(void);

#endif
