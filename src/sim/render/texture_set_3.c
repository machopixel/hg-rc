#include "../gear/model_set.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "texture_set_3.h"

// FUNCTION: HGSIM 0x100071da
void __cdecl Texture_SetPeriod(int index, int value)
{
    g_textureSlots[(int16_t)index].period = (uint16_t)value;
}
