#include "../ai/ai_state_2.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../ai/target_node.h"
#include "../ai/target_step.h"
#include "../ai/ai_state.h"
#include "../hud/hud_draw_7.h"
#include "../ai/ai_check.h"
#include "../ai/ai_aim.h"
#include "../gear/sound_pan.h"
#include "../ai/image_load.h"
#include "../world/collide_segment.h"
#include "../misc/fns_1004.h"
#include "../fx/vec_length.h"
#include "../hud/weapon_muzzle.h"
#include "../fx/palette_load.h"
#include "util.h"
#include "../ai/sight_has.h"
#include "../libm/hg_math.h"
#include "../hud/hud_draw_9.h"
#include "../gear/obj_tree.h"
#include "../ai/target_check.h"
#include "../data/states.h"
#include "../data/weapons.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../ai/group_leader_3.h"
#include "../sound/sound_pan.h"
#include "math_atan.h"
#include "vec_length.h"
#include "../weapon/weapon_muzzle.h"
#include "vec_to.h"
static const float g_aimKTiny = 1.00000001e-07f;  /* (was 0x1012bc54) */
static const float g_aimK90 = 90.0f;  /* (was 0x1012bc58) */

// FUNCTION: HGSIM 0x100cbc6b
void __cdecl Vec_ToAngles(float dx, float dy, float dz, float *a, float *b, float *c, float *d)
{
    float angle = Math_AtanTable(dx, dz);
    double sizeX = hg_fabs((double)dx);
    float level;
    float div;
    float up;
    float vert;

    if (!(hg_fabs((double)dz) >= sizeX)) {
        div = Math_SinTable(angle);
        if (!(hg_fabs((double)div) >= (double)g_aimKTiny))
            level = 0.0f;
        else
            level = (float)((double)dx / (double)div);
    } else {
        div = Math_SinTable((float)((double)angle + (double)g_aimK90));
        if (!(hg_fabs((double)div) >= (double)g_aimKTiny))
            level = 0.0f;
        else
            level = (float)((double)dz / (double)div);
    }
    up = Math_AtanTable(dy, level);
    div = Math_SinTable((float)((double)up + (double)g_aimK90));
    if (!(hg_fabs((double)div) >= (double)g_aimKTiny))
        vert = 0.0f;
    else
        vert = (float)((double)level / (double)div);
    *a = angle;
    *c = level;
    *b = vert;
    *d = up;
}
