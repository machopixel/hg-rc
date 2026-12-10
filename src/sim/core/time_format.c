#include "../ai/ai_aim.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../ai/fns_100c.h"
#include "../ai/mono_show.h"
#include "../ai/image_load.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../ai/audio_mission.h"
#include "../data/states.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "time_format.h"
#include "../crt/crt_f_4.h"
static const char g_textClockFormat[20] = "%2.2d:%2.2d:%2.2d";  /* "%2.2d:%2.2d:%2.2d" (was 0x10151ddc) */

// FUNCTION: HGSIM 0x100ccaa0
char *__cdecl Time_FormatHms(int seconds)
{
    int32_t hours = seconds / 3600;
    int32_t minutes = (int32_t)((uint32_t)seconds - (uint32_t)hours * 3600u) / 60;
    int32_t rest = (int32_t)((uint32_t)seconds - (uint32_t)hours * 3600u - (uint32_t)minutes * 60u);

    Crt_SPrintf(g_textClock, g_textClockFormat, hours, minutes, rest);
    return g_textClock;
}
