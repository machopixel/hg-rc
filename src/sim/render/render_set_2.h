#ifndef HG_SIM_RENDER_RENDER_SET_2_H
#define HG_SIM_RENDER_RENDER_SET_2_H
#include <stdint.h>
#include "../fx/data_unscramble.h"

/* The flag at 0x1014cb34 = (value == 0) (the flag Options_SensorFlagClear reads). The first argument is not used. */
void __cdecl Render_SetForceSubmit(int unused, int value);

/* The dword at 0x109b9e08. The argument is not used. */
int32_t __cdecl Sky_NightFlag(int unused);

#endif
