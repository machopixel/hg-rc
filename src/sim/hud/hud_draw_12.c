#include "hud_draw_11.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../misc/misc_defs_4.h"
#include "cell_for.h"
#include "ai_choose.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "cache_load.h"
#include "gfx_draw.h"
#include "../data/weapons.h"
#include "../data/pool.h"
#include "../data/labels.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../render/gfx_draw.h"
static const char g_strFmtSH[4] = "%s";  /* %s (was 0x10152434) */
static const char g_strFmtDC[4] = "%d";  /* %d (was 0x10152438) */

typedef uint32_t(__cdecl *W9cDResourceFn)(const char *name, const char *ext, void *out);
typedef int(__cdecl *W9cDShapeFn)(uint32_t pane, uint32_t shape, int32_t a, int32_t x, int32_t y);
typedef int(__cdecl *W9cDTextFn)(uint32_t pane, int32_t x, int32_t y, uint32_t font, const char *text, void *pal);


#define W9CD_EXT_SHP ((const char *)FILE_EXT(FX_SHP))
#define W9CD_EXT_FONT ((const char *)FILE_EXT(FX_FONT))

static void W9cD_Shape(void *pane, const void *shape, int32_t x, int32_t y)
{
    W30_Shape((void *)(pane), (const uint8_t *)(shape), 0, x, y);
}

static void W9cD_Text(void *pane, int32_t x, int32_t y, const void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(pane), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(pane), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
}

// FUNCTION: HGSIM 0x100d3d10
void __cdecl Hud_DrawWeaponPanel(HudPtr panel)
{
    char text[0x40];
    GearPtr block;
    WSlotPtr weapon;
    const char *kindName;
    uint32_t colour = 0;
    void *font;
    void *shape;

    if (panel->view.s32 < 0 || g_restoreObjects == 0)
        return;
    block = UNIT(((s32a)g_playerSelf))->gearRec;
    weapon = WSLOT_AT(block->slots, (uint32_t)panel->view.s32);
    if (weapon->weaponKind.s32 < 0)
        return;
    switch (weapon->state.u32 + 1) {
    case 0:
        colour = 0xf0;
        break;
    case 1:
        colour = 0x14;
        break;
    case 2:
        switch (weapon->group.u32) {
        case 0:
            colour = 0xf;
            break;
        case 1:
            colour = 0x10;
            break;
        case 2:
            colour = 7;
            break;
        case 3:
            colour = 8;
            break;
        case 4:
            colour = 0x17;
            break;
        default:
            break;
        }
        break;
    case 3:
        colour = 4;
        break;
    default:
        colour = 0xf;
        break;
    }
    font = Cache_Load((char *)(g_statusText), (char *)(W9CD_EXT_FONT), (uint32_t *)(0));
    if (font == 0)
        return;
    if (panel->view.s32 == block->selectedSlot.s32)
        Pane_TouchRect((const void *)(uintptr_t)panel->pane);
    kindName = (const char *)Weapon_Get((int32_t)(weapon->weaponKind.s32));
    shape = Cache_Load(g_hudShapeNames[0xe], (char *)(W9CD_EXT_SHP), (uint32_t *)(0));
    if (shape != 0) {
        W9cD_Shape((void *)(uintptr_t)(panel->pane), (const void *)(shape), 0, 0);
        Name_Release((const uint32_t *)(const void *)g_hudShapeNames[0xe], W9CD_EXT_SHP);
    }
    kindName = weapon->state.s32 == -1 ? Weapon_Get((int32_t)(weapon->weaponKind.s32))->model2 : Weapon_Get((int32_t)(weapon->weaponKind.s32))->model;
    shape = Cache_Load((char *)(kindName), (char *)(W9CD_EXT_SHP), (uint32_t *)(0));
    if (shape != 0) {
        if (g_language != 0) {
            ScreenPoint *at = panel->anchor;

            W9cD_Shape((void *)(uintptr_t)(panel->pane), (const void *)(shape), at->x, at->y);
        }
        Name_Release((const uint32_t *)kindName, W9CD_EXT_SHP);
    }
    g_hudFont.style[HUD_STYLE_COLOUR] = (uint8_t)colour;
    Crt_SPrintf(text, (g_strFmtSH), (const char *)panel + 0x10);        /* "%s" */
    W9cD_Text((void *)(uintptr_t)(panel->pane), panel->at0d4.s32, panel->at0d8.s32, (const void *)(font), text);
    if (weapon->at020.s32 > 0) {
        Crt_SPrintf(text, (g_strFmtDC), weapon->at020.s32);             /* "%d" */
        W9cD_Text((void *)(uintptr_t)(panel->pane), panel->at0dc.s32, panel->at0e0.s32, (const void *)(font), text);
    }
    if (panel->view.s32 == block->selectedSlot.s32)
        Pane_DrawFrame(HUD_PANE(panel), (int32_t)colour);
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    Name_Release((const uint32_t *)g_statusText, W9CD_EXT_FONT);
}
