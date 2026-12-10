#include "../debug/model_add.h"
#include "../data/animtask.h"
#include "../util/access.h"
#include "../files/res_collect.h"
#include "../data/debug.h"
#include "../data/tables9.h"
#include "sound_stop.h"

// FUNCTION: HGSIM 0x1000f029
void __cdecl Sound_StopPositional(SoundTask *obj)
{
    if (obj == 0 || obj->sample == 0)
        return;
    g_soundState->state[(uint32_t)obj->channel] = 0;
    g_soundState->id[(uint32_t)obj->channel] = 0;
    obj->channel = (int32_t)(0xffffffffu);
    Res_Unuse((int)obj->sound, (const void *)FILE_EXT(FX_WAV));
    obj->sample = 0;
}
