#ifndef HG_SIM_NET_ANET_UNLOAD_H
#define HG_SIM_NET_ANET_UNLOAD_H
#include <stdint.h>
#include "../world/part_list.h"

/*
 * Calls Net_SendStart(); when dword 0x1015eccc is not 0 frees the blocks in 0x1015ec88, 0x1015ecc4, 0x1015ec90,
 * 0x1015ec94, 0x1015d084 and 0x1015ecc8 (each when not 0) and then the block in 0x1015d008 (HeapFree is called for it
 * even when it is 0). The dwords themselves are not cleared.
 */
void __cdecl Net_FreeBuffers(void);

#endif
