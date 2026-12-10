#ifndef HG_SIM_DEBUG_CHEAT_RESET_H
#define HG_SIM_DEBUG_CHEAT_RESET_H
#include <stdint.h>
#include "../gear/gearword_low.h"

/* The 256 bytes at 0x109b9920 become 0, 1, 2, ... 255; then the byte at 0x109b992e is set to 9. */
void __cdecl Cheat_ResetTranslate(void);

#endif
