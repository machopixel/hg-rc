#include "cockpit_update.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "../world/node_world.h"
#include "../util/access.h"
#include "../weapon/blast_damage.h"
#include "../world/obj_bounds.h"
#include "hud_draw_9.h"
#include "cell_for.h"
#include "../data/game9.h"
#include "cockpit_update_2.h"
#include "../files/image_blit_2.h"

// FUNCTION: HGSIM 0x10072d16
void __cdecl Cockpit_UpdateIf(GearPtr p)
{
    if (p != 0)
        Cockpit_Update(p);
}

// FUNCTION: HGSIM 0x100788fc
void __cdecl Hud_DrawPaneShape(HudPtr obj, uint32_t a, void *b)
{
    ScreenRect *e = obj->pane;
    int half;

    Pane_DrawFrame(e, a);
    half = (int)obj->width.s16 >> 1;
    Image_BlitNamedTo(half, 2, (char *)(b), (void *)(uintptr_t)(e));
}
