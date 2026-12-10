#include "../world/poly_contains.h"
#include "../hud/render_submit.h"
#include "../util/util_defs.h"
#include "../data/consts9.h"
#include "../data/records9.h"
#include "audio_volume.h"
static const float g_shotKHalfB = 0.5f;  /* (was 0x10111214) */
static const float g_shotK65536 = 65536.0f;  /* (was 0x10111210) */
static const float g_shotK15 = 15.0f;  /* (was 0x1011120c) */

// FUNCTION: HGSIM 0x100219a0
int __cdecl Audio_VolumeScaled(int unused)
{
    double d = (double)g_volumeSaved / (double)g_shotK15;

    d = d * (double)g_shotK65536;
    d = d + (double)g_shotKHalfB;
    return Render_Ftol(d);
}
