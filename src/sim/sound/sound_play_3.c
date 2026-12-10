#include "../ai/cache_clear.h"
#include "mono_clear.h"
#include "../ai/fns.h"
#include "../debug/mono_clear.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../ai/ai_target.h"
#include "mono_show.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/texts.h"
#include "../data/settings.h"
#include "../data/records9.h"
#include "sound_play_3.h"
#include "sound_random.h"
static const char g_soundNameHdmlg[16] = "AFXHDMLG";

// FUNCTION: HGSIM 0x1000e93e
int __cdecl Sound_PlayDamageAlarm(void)
{
    uint32_t name = (uint32_t)Sound_NameIndex(g_soundNameHdmlg);
    uint32_t id = Sound_RandomDistance();

    return (int)Sound_StartSlot(0, 0, name, 0, 0, g_settings.soundVolume, 0, id, (uint32_t)-1, 0x250, 0, 0);
}
