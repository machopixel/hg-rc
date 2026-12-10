#include "../world/node_set_3.h"
#include "../data/vertex.h"
#include "render_defs.h"
#include "../files/archive_find.h"
#include "../world/bits_of.h"
#include "../world/obj_height.h"
#include "../hud/hudobj_replay.h"
#include "../world/str_compare.h"
#include "archive_item.h"
#include "../world/node_turn.h"
#include "../ai/ai_state.h"
#include "../view/detail.h"
#include "../data/view.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "../data/records9.h"
#include "render_draw_4.h"

// FUNCTION: HGSIM 0x100a2823
// FUNCTION: HGSIM12 0x1008faed
uint32_t __cdecl Render_DrawGroundQuad(int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4,
                              uint32_t colour)
{
    DrawVertex v[5];          /* five vertices of 0x24 bytes; the fields not written stay as they are */
    int xy[10];
    int i;

    xy[0] = x0; xy[1] = y0; xy[2] = x1; xy[3] = y1; xy[4] = x2;
    xy[5] = y2; xy[6] = x3; xy[7] = y3; xy[8] = x4; xy[9] = y4;
    for (i = 0; i < 5; i++) {
        v[i].x.u32 = Bits_OfFloat((float)xy[2 * i]);
        v[i].y.u32 = Bits_OfFloat((float)xy[2 * i + 1]);
        v[i].z.u32 = 0x7f7fc99eu;     /* 1.2 (0x1008faed): z at the far end, 3.4e38 */
        v[i].light = colour;
        v[i].specular = 0xff000000u;
    }
    return (uint32_t)Render_PolyDriver(5, v, colour);
}

