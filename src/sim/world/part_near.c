#include <string.h>
#include "../data/slotimage.h"
#include "../data/gearblock.h"
#include "../../platform/plat.h"
#include "../data/units.h"

#include "../misc/menu_key.h"
#include "../render/palette_fade.h"
#include "../fx/palette_release.h"
#include "str_compare.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../sound/mono_show.h"
#include "../hud/camera_pop.h"
#include "../crt/crt_c.h"
#include "../data/platform.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../util/vec_length_2.h"
#include "part_near.h"

// FUNCTION: HGSIM 0x10038eea
int __cdecl Part_NearUnit(GearPtr obj, int id)
{
    union {
        uint32_t u;
        float f;
    } x, y, z;
    SlotImage *node;

    Node_GetPosition((obj->unit)->node, &x.u, &y.u, &z.u);
    node = g_partList.list;
    if (id == -1) {
        for (; node != 0; node = node->next) {
            float dx = x.f - node->pos[0].f32;
            float dy = y.f - node->pos[1].f32;
            float dz = z.f - node->pos[2].f32;

            /* the original tests only "not greater or equal": a NaN distance counts as near */
            if (!(Vec_LengthDouble(dx, dy, dz) >= 1000.0f))
                return 1;
        }
    } else {
        for (; node != 0; node = node->next) {
            if (node->slot.at118.s32 == id)
                return 1;
        }
    }
    return 0;
}
