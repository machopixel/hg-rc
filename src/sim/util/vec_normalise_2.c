#include "../world/cell_for.h"
#include "../../platform/plat.h"
#include "../../platform/picture.h"
#include "../menu/rect_scale.h"
#include "../world/world_reset.h"
#include "../fx/fade_release.h"
#include "../render/palette_set.h"
#include "sound_window.h"
#include "../sound/music_resume.h"
#include "../ai/audio_mission.h"
#include "../misc/fns.h"
#include "../menu/light_enable.h"
#include "../menu/input_key.h"
#include "../world/str_compare.h"
#include "../crt/crt_fmt.h"
#include "../crt/crt_str_2.h"
#include "../sound/gdi_set.h"
#include "util.h"
#include "../world/bits_of.h"
#include "../crt/hg_winheap.h"
#include "../core/core.h"
#include "../files/crt_f.h"
#include "../ai/entry_collect.h"
#include "../hud/screen_state.h"
#include "../data/math.h"
#include "../data/world.h"
#include "../data/display.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/renderconst.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/strings9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "vec_normalise_2.h"

// FUNCTION: HGSIM 0x10084cee
void __cdecl Vec_Normalise(float *x, float *y, float *z)
{
    double length = W7N8_CALL_100fca04((double)*x * *x + (double)*y * *y + (double)*z * *z);
    float stored = (float)length;

    if (length > g_mathTiny) {
        *x = (float)((double)*x / stored);
        *y = (float)((double)*y / stored);
        *z = (float)((double)*z / stored);
    }
}
