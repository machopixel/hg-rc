#include "../world/matrix_to.h"
#include "../util/access.h"
#include "../gear/model_point.h"
#include "../world/entry_find.h"
#include "../misc/fns_1004.h"
#include "../gfx/lzw_add.h"
#include "../hud/ai_choose.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../world/bits_of.h"
#include "../weapon/damage_part.h"
#include "render_draw_2.h"
#include "archive_item.h"
#include "../hud/cache_load.h"
#include "../fx/palette_load.h"
#include "../view/detail.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "palette_load.h"
#include "palette_load_2.h"


/* Reloads the resource named at 0x10185620 + 16 * slot (slot 0x11 when `second`, else 0x10) and refreshes it. */
// FUNCTION: HGSIM 0x10061bc5
void __cdecl Palette_LoadSpecial(int second)
{
    int32_t slot = second != 0 ? 0x11 : 0x10;

    if (Cache_Load(g_paletteNames[slot], (char *)FILE_EXT(FX_COL), 0) == 0)
        return;
    Name_Release((const uint32_t *)(const void *)g_paletteNames[slot], (const char *)FILE_EXT(FX_COL));
    Palette_LoadIndex(slot);
}
