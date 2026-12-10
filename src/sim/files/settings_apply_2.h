#ifndef HG_SIM_FILES_SETTINGS_APPLY_2_H
#define HG_SIM_FILES_SETTINGS_APPLY_2_H
#include <stdint.h>
#include "../fx/fx_step.h"

/*
 * When the record [0x1015d1b8] exists, hands its values +0x14, +0x18, +0x1c, +0x24, +0x28, +0x2c and +0x30
 * to their seven setters (first argument 1). Returns 1. Its two arguments are not used.
 */
int32_t __cdecl Settings_ApplyAll(const void *unused1, const void *unused2);

#endif
