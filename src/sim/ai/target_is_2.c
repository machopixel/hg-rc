#include "../gear/model_set.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "target_is_2.h"

// FUNCTION: HGSIM 0x1000afe7
int __cdecl Target_IsPlayer(int value)
{
    if (((int32_t)(int16_t)value & 0x200) != 0 && ((int32_t)(int16_t)value & 0xFF) == *((int32_t *)&g_playerSelf))
        return 1;
    return 0;
}
