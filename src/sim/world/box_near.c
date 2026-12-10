#include <string.h>
#include "../data/gearblock.h"
#include "../ai/unit_move.h"
#include "../weapon/damage_part.h"
#include "../ai/vec_add.h"
#include <stdint.h>
#include "../weapon/gear_explode.h"
#include "../hud/hud_draw_9.h"
#include "../hud/hud_draw_12.h"
#include "../util/access.h"
#include "../util/util.h"
#include "bits_of.h"
#include "collide_segment.h"
#include "../ai/segment_compute.h"
#include <stdint.h>
#include "../crt/crt_str_2.h"
#include "node_world.h"
#include "../fx/vec_length.h"
#include "../render/render_clip_3.h"
#include "../view/view.h"
#include "../libm/hg_math.h"
#include "../data/range.h"
#include "../data/collide.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../ai/target_flags.h"
#include "../ai/unit_box.h"
#include "../ai/unit_boxes.h"
#include "../gear/gear_break.h"
#include "../gear/gear_explode.h"
#include "../util/mat3_orthonormalise.h"
#include "../util/segment_compute.h"
#include "../util/vec_add.h"
#include "../util/vec_length.h"
#include "box_clamp.h"
#include "box_set.h"
#include "box_near.h"

// FUNCTION: HGSIM 0x100687a3
int __cdecl Box_NearPoint(const float *box, float x, float y, float z, float radius, float *outX, float *outY,
                         float *outZ)
{
    float r2, dx, dy, dz;
    double d2;

    if (box == 0 || outX == 0 || outY == 0 || outZ == 0)
        return 0;
    /* (the original's checks of three unset locals against 0.0 are left out) */
    if (Box_ClampPoint(box, x, y, z, outX, outY, outZ) == 0)
        return 0;
    r2 = (float)((double)radius * radius);
    dx = (float)((double)x - *outX);
    dy = (float)((double)y - *outY);
    dz = (float)((double)z - *outZ);
    d2 = (double)dx * dx + (double)dy * dy;
    d2 = d2 + (double)dz * dz;
    return !(d2 > (double)r2);
}
