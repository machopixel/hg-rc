#ifndef HG_SIM_AI_TARGET_FLAGS_H
#define HG_SIM_AI_TARGET_FLAGS_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../view/view.h"

int32_t __cdecl Target_FlagsOf(const uint8_t *id);

int32_t __cdecl Unit_IsVehicleKind(int32_t kind);

#endif
