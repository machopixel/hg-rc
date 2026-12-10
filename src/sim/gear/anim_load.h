#ifndef HG_SIM_GEAR_ANIM_LOAD_H
#define HG_SIM_GEAR_ANIM_LOAD_H
#include <stdint.h>
#include "../files/camera_mode.h"
#include "../libm/hg_math.h"

/* Loads the "ANFLOBJICID" record table of name (0x100b8d6c) into the slots g_animRecords (base Sound_GetCurrentPair);
 * 1 on success. The original keeps at most 32 ids in its frame. */
int __cdecl Anim_LoadRecords(const void *name);

#endif
