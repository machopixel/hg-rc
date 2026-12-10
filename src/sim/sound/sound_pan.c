#include "../gear/sound_pan.h"
#include "mono_clear.h"
#include "../debug/mono_clear.h"
#include "../world/bits_of.h"
#include "../files/crt_f.h"
#include "mono_show.h"
#include "../gear/obj_tree.h"
#include "../data/sight.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/settings.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "sound_pan.h"
#include "../util/math_atan.h"
static const double g_sightTenThousand = 10000.0;  /* (was 0x101110d8) */

// FUNCTION: HGSIM 0x1000ebfb
int __cdecl Sound_PlayNamedSlot(const char *name, uint32_t a, uint32_t b, int which, uint32_t c)
{
    int index;

    if (name == 0)
        return 0;
    if (*name == 0)
        return 0;
    index = Sound_NameIndex(name);
    return Sound_StartSlot(0, 0, (uint32_t)index, 0, a, g_settings.soundVolume, b,
                             ((u32a *)g_soundDistances)[which], 0xffffffffu, c, 0, 0);
}

// FUNCTION: HGSIM 0x1000ed77
int __cdecl Sound_Pan(float v)
{
    float t = (float)((double)g_camera->rot[0] - (double)v);
    int r = Render_Ftol(((double)Math_SinTable(t)) * g_sightTenThousand);

    if (r < -7500)
        r = -7500;
    else if (r > 7500)
        r = 7500;
    return r;
}
