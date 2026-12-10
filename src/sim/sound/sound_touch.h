#ifndef HG_SIM_SOUND_SOUND_TOUCH_H
#define HG_SIM_SOUND_SOUND_TOUCH_H
#include <stdint.h>
#include "../world/model_get.h"

/* When the dword 0x1015d0a4 is non-zero reads the 16 dwords from that address + 0x54 and does nothing with them. */
void __cdecl Sound_TouchStates(void);

#endif
