#include "../misc/debug_unit.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../debug/debug_fix.h"
#include "music_resume.h"
#include "../debug/model_add.h"
#include "../view/view.h"
#include "gdi_set.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "../debug/debug_slot.h"
#include "../ai/radio_expire.h"
#include "../debug/unit_handle.h"
#include "../ai/audio_get.h"
#include "../ai/game_shutdown.h"
#include "../misc/filerec_copy.h"
#include "../ai/ai_order.h"
#include "sdl_sound.h"
#include "../data/mono.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "sound_shutdown.h"
#include "sound_tick.h"
static const char g_soundConfigFile[12] = "hgsnd.cfg";  /* "hgsnd.cfg" (was 0x10132220) */

// FUNCTION: HGSIM 0x1001f454
void __cdecl Sound_TickTimer(void)
{
    SndSdl_10039c00();
    if (((s32a)g_simTime) >= g_recordsNext)
        g_recordsNext = (int32_t)(u32a)(g_simTime + 0x389);
}

// FUNCTION: HGSIM 0x1001f47d
void __cdecl Audio_Shutdown(void)
{
    Music_StopCd();
    /* (Cd_Shutdown here: nothing without a CD; no CD audio) */
    Sound_Shutdown();
    NetSave_Save((const char *)(((uint8_t *)g_soundConfigFile)), (const void *)(g_settingsRecord));
    Hg_HeapFree(g_heapCurrent, 1, g_settingsRecord);
}
