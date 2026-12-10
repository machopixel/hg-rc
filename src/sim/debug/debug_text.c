#include "debug_text.h"
#include "../util/access.h"
#include "../hud/fx_draw.h"
#include "../weapon/fx_new.h"
#include "../data/renderstate.h"
#include "../data/records10.h"
#include "../render/render_draw_6.h"

// FUNCTION: HGSIM 0x10098f30
void __cdecl Debug_TextIfOn(uint32_t a, uint32_t b, void *c, uint32_t d)
{
    int low = (int)(a & 0xf);
    int value = (int)(a & 0xff0) >> 4;

    if (low == 0 || low == 3) {
        if ((g_renderOptions.flags & 1) != 0) {
            /* the original also pushes a fifth argument (0), read by 0x10098f8c only after its
               unconditional return */
            Render_DrawLines(value, (int)b, c, d);
        }
    }
}
