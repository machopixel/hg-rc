#ifndef HG_SIM_FILES_SETTINGS_SET_4_H
#define HG_SIM_FILES_SETTINGS_SET_4_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../weapon/cd_drive.h"

/* Calls Options_SetBits for the masks 0x100, 0x200 and 0x800 with `value` as its on/off argument, calls 0x100a96d8 and stores `value` in [0x1014c9fc] and at +0x14 / +0x18 of the record at [0x1015d1b8]. The first argument is not used. */
void __cdecl Settings_SetTextures(uint32_t unused, uint32_t value);

#endif
