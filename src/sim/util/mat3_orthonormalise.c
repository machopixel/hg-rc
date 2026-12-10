#include "../weapon/gear_explode.h"
#include "../data/units.h"
#include "vec_normalise.h"
#include "../gear/gear_eject.h"
#include "../gear/vec_rotate.h"
#include "../gear/sound_play.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../view/camera_path.h"
#include "../gear/gearflags_bit10.h"
#include "../gear/camera_path.h"
#include "../view/camera_path_2.h"
#include "../fx/vec_length.h"
#include "../world/node_clear.h"
#include "../world/str_compare.h"
#include "util.h"
#include "access.h"
#include "../data/gearblock.h"
#include "../hud/hud_draw_9.h"
#include "../data/netgame.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "mat3_orthonormalise.h"
#include "vec_rotate.h"
#include "vec_rotate_2.h"

// FUNCTION: HGSIM 0x10068d76
void __cdecl Vec_RotateXYZ(float x, float y, float z, float a, float b, float c, uint32_t *outX, uint32_t *outY,
                          uint32_t *outZ)
{
    union {
        float f;
        uint32_t u;
    } p[3];

    if (outX == 0 || outY == 0 || outZ == 0)
        return;
    p[0].f = x;
    p[1].f = y;
    p[2].f = z;
    Vec_RotateYZ(p[0].u, p[1].f, p[2].f, a, &p[0].u, &p[1].f, &p[2].f);
    Vec_RotateXZ(p[0].f, p[1].u, p[2].f, b, &p[0].f, &p[1].u, &p[2].f);
    Vec_RotateXY(p[0].f, p[1].f, p[2].u, c, &p[0].f, &p[1].f, &p[2].u);
    *(u32a *)outX = p[0].u;
    *(u32a *)outY = p[1].u;
    *(u32a *)outZ = p[2].u;
}
