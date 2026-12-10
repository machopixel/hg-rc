#include "../gear/gear_eject.h"
#include "../fx/node_set.h"
#include "../world/collide_nearest.h"
#include "../view/view.h"
#include "access.h"
#include "../gear/flashtext_start.h"
#include "../world/obj_bounds.h"
#include "../hud/hud_draw_9.h"
#include "../gear/obj_tree.h"
#include "../data/range.h"
#include "../data/hud.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "math_atan.h"
#include "vec_rotate_2.h"

typedef float HG_MAY_ALIAS w5b_f32;

// FUNCTION: HGSIM 0x10068bb2
void __cdecl Vec_RotateYZ(uint32_t x, float y, float z, float angle, uint32_t *outA, float *outB, float *outC)
{
    float s, c;

    if (outA == 0 || outB == 0 || outC == 0)
        return;
    if (!(SIM_FABS((double)angle) >= (double)g_rangeTiny))
        return;
    c = (float)((double)Math_SinTable((float)((double)angle + (double)g_viewK90)));
    s = (float)((double)Math_SinTable(angle));
    *outA = x;
    *outB = (float)((double)y * (double)c - (double)z * (double)s);
    *outC = (float)((double)y * (double)s + (double)z * (double)c);
}
