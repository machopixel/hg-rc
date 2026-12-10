#ifndef HG_SIM_RENDER_TEXTURE_SET_3_H
#define HG_SIM_RENDER_TEXTURE_SET_3_H
#include <stdint.h>
#include "../ai/fns.h"
#include "../gear/model_set.h"

/* The word at 0x10ac1b04 + 14 * (int16)index = (uint16)value. */
void __cdecl Texture_SetPeriod(int index, int value);

#endif
