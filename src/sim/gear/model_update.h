#ifndef HG_SIM_GEAR_MODEL_UPDATE_H
#define HG_SIM_GEAR_MODEL_UPDATE_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/cache_clear.h"

/* Calls Model_BoundCentre(obj) when the dword at obj+0x30 is not 0. */
void __cdecl Model_UpdateCentre(MdlPtr obj);

#endif
