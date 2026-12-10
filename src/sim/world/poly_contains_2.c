#include "../weapon/blast_damage.h"
#include "../data/mesh.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "collide_segment.h"
#include "../util/vec_normalise.h"
#include "../hud/hud_draw_12.h"
#include "../hud/hud_damage_2.h"
#include "../fx/vec_length.h"
#include "../files/settings_set.h"
#include "../fx/fx_step_2.h"
#include "../util/hudobj_init.h"
#include "poly_contains.h"
#include "../hud/hud_layout.h"
#include "../gear/gear_eject.h"
#include "../mission/mercs_load.h"
#include "../input/view_layout.h"
#include "../weapon/damage_part.h"
#include "obj_bounds.h"
#include "../hud/render_submit.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "../hud/hud_draw_10.h"
#include "../hud/hud_draw_3.h"
#include "../hud/hudobj_replay_2.h"
#include "../menu/objective_add.h"
#include "../mission/objective_evaluate.h"
#include "../ai/hud_draw.h"
#include "../ai/ai_state_2.h"
#include "../hud/hudobj_replay.h"
#include "../hud/hud_draw_7.h"
#include "../hud/hud_draw_5.h"
#include "../hud/hud_draw_14.h"
#include "../view/view.h"
#include "../view/detail.h"
#include "../data/collide.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../hud/hudobj.h"
#include "../routines.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "poly_contains_2.h"

/* The original's fcomp tests: "not below" fails for an unordered compare, "equal" holds for it. */
#define W10_2NOT_BELOW(a, b) ((a) >= (b))

#define W10_2ABOVE(a, b) ((a) > (b))

#define W10_2EQUAL(a, b) (!((a) < (b) || (a) > (b)))

#define VX(v) ((v)->world[1].f32)

#define VY(v) ((v)->world[2].f32)

typedef union {
    float f;
    uint32_t u;
} W10_2Word;

// FUNCTION: HGSIM 0x1002f021
int __cdecl Poly_ContainsPoint(const ModelPoly *poly, const SceneVertex *verts, float x, float y)
{
    int32_t n = poly->count;
    const uint8_t *idx;
    const SceneVertex *cur, *prev;
    uint32_t sides = 0;
    int left = 0, right = 0;
    int32_t i;
    W10_2Word t;

    if (n < 3)
        return 0;
    idx = POLY_CORNERS(poly);
    for (i = n; i-- != 0;) {
        cur = &verts[idx[i]];
        sides |= W10_2ABOVE(VX(cur), x) ? 2u : 1u;
        sides |= W10_2ABOVE(VY(cur), y) ? 8u : 4u;
        if (sides == 0xf)
            break;
    }
    if (sides != 0xf)
        return 0;
    prev = &verts[idx[0]];
    for (i = n; i-- != 0; prev = cur) {
        cur = &verts[idx[i]];
        if (!W10_2NOT_BELOW(VY(cur), y) && !W10_2NOT_BELOW(VY(prev), y))
            continue;
        if (W10_2ABOVE(VY(cur), y) && W10_2ABOVE(VY(prev), y))
            continue;
        if (W10_2EQUAL(VY(cur), y) && W10_2EQUAL(VY(prev), y)) {
            if (!W10_2NOT_BELOW(VX(cur), x) && !W10_2NOT_BELOW(VX(prev), x))
                return 0;
            if (W10_2ABOVE(VX(cur), x) && W10_2ABOVE(VX(prev), x))
                return 0;
            return 1;
        }
        if (W10_2EQUAL(VY(cur), y))
            continue;
        if (!W10_2NOT_BELOW(VX(cur), x) && !W10_2NOT_BELOW(VX(prev), x)) {
            if (left)
                return 0;
            if (right)
                return 1;
            left = 1;
            continue;
        }
        if (W10_2ABOVE(VX(cur), x) && W10_2ABOVE(VX(prev), x)) {
            if (right)
                return 0;
            if (left)
                return 1;
            right = 1;
            continue;
        }
        /* x87 at 53-bit precision: each step rounds to double, the fstp to float */
        t.f = (float)(((double)VX(prev) - (double)VX(cur)) * ((double)y - (double)VY(cur)) /
                          ((double)VY(prev) - (double)VY(cur)) +
                      ((double)VX(cur) - (double)x));
        if (t.u & 0x80000000u) {
            if (left)
                return 0;
            if (right)
                return 1;
            left = 1;
            continue;
        }
        if (!W10_2ABOVE(t.f, g_shotKTinyB))
            return 1;
        if (right)
            return 0;
        if (left)
            return 1;
        right = 1;
    }
    return 0;
}
