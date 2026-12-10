#include "../weapon/gear_explode.h"
#include "../data/units.h"
#include "../util/vec_normalise.h"
#include "../gear/gear_eject.h"
#include "../gear/vec_rotate.h"
#include "../gear/sound_play.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "camera_path.h"
#include "../gear/gearflags_bit10.h"
#include "../gear/camera_path.h"
#include "camera_path_2.h"
#include "../fx/vec_length.h"
#include "../world/node_clear.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../hud/hud_draw_9.h"
#include "../data/netgame.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../crt/str_compare.h"
#include "../fx/fx_spawn_2.h"
#include "../fx/fx_spawn_3.h"
#include "../gear/gear_explode.h"
#include "../gear/gear_on.h"
#include "../sound/sound_play.h"
#include "../util/vec_length.h"
#include "camera_path_3.h"
#include "camera_path_4.h"
#include "camera_shake.h"

/* The original tests the FPU "equal" flag, which an unordered compare (NaN) also sets. */
static int EqualsZero(float v)
{
    return !(v < 0.0f) && !(v > 0.0f);
}

// FUNCTION: HGSIM 0x10061f8e
void __cdecl Camera_Shake(float x, float y, float z)
{
    float spread;
    float zero = 0.0f;

    if ((UNIT(g_playerSelf)->flags.s16 & 2) != 0)
        return;
    if (((s32a)g_frameTime) <= 0x12)
        return;
    if (Camera_PathPlaying() != 0)
        return;
    Vec_NormaliseTable(&x, &y, &z);
    if (EqualsZero(x) && EqualsZero(z))
        spread = y * 30.0f;
    else
        spread = (float)(((double)y - (double)z) * 5.0);
    x = x * -25.0f;
    y = y * -25.0f;
    z = z * -25.0f;
    Camera_PathClear();
    Camera_PathAddKey(W6e_Bits(x), W6e_Bits(y), W6e_Bits(z), W6e_Bits(spread), W6e_Bits(zero), W6e_Bits(zero), 0.2);
    Camera_PathAddKey(W6e_Bits(-(x / 2.0f)), W6e_Bits(-(y / 2.0f)), W6e_Bits(-(z / 2.0f)), W6e_Bits(-(spread / 2.0f)),
                 W6e_Bits(-(zero / 2.0f)), W6e_Bits(-(zero / 2.0f)), 0.5);
    Camera_PathAddKey(0, 0, 0, 0, 0, 0, 0.2);
    Camera_PathStart();
}
