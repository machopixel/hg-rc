#include "../gear/animplayer_release.h"
#include "../util/access.h"
#include "../files/res_collect.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../../platform/force.h"
#include "../../platform/plat.h"
#include "../data/force.h"
#include "../data/views.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../crt/crt_f_4.h"
#include "force_start.h"
static const char g_formatForceError[0x30] = "TSFF_SIM_Effect() failed. Return code: %.8lx\n";  /* Force_Play's message for a failed request */
static const char g_textForceLoadError[0x1c] = "Error loading TS_SFRCE.dll";  /* "Error loading TS_SFRCE.dll" (Force_Start) */

/* Force feedback: FFORCE.DLL's three functions are force.h's now; with
 * no device the sim takes the original's path for a missing FFORCE.DLL. */

// FUNCTION: HGSIM 0x10045d70
int __cdecl Force_Start(uint32_t a, uint32_t b)
{
    if (!Force_Present()) {
        Plat_DebugText(g_textForceLoadError);
        return 0;
    }
    return Force_Init(a, b);
}

// FUNCTION: HGSIM 0x10045db9
int __cdecl Force_Play(void)
{
    int result;
    char text[0x64];

    if (g_forceFeedback == 0)
        return 0;
    if (Force_Present()) {
        result = Force_Effect(&g_forceTable);
        if (result < 0) {
            Crt_SPrintf(text, g_formatForceError, result);
            Plat_DebugText(text);
        }
    } else {
        result = (int)0x8004050f;
    }
    return result;
}
