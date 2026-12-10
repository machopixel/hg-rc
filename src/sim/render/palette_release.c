#include "../fx/palette_release.h"
#include "../util/access.h"
#include "../fx/fade_release.h"
#include "../hud/ai_choose.h"
#include "../fx/palette_load.h"
#include "../hud/weapon_muzzle.h"
#include "../view/detail.h"
#include "../data/tables9.h"
#include "../data/records10.h"
#include "../files/lang_key.h"
#include "palette_load_2.h"
#include "palette_release.h"

typedef uint32_t(__cdecl *Fn100d2306)(uint32_t a);
typedef uint32_t(__cdecl *Fn100d255e)(uint32_t a);
typedef void(__cdecl *Fn100d3427)(uint32_t a);
typedef uint32_t(__cdecl *Fn100d3510)(uint32_t a, uint32_t b, uint32_t c);
typedef void(__cdecl *Fn100bb2b0)(uint32_t a, uint32_t b);

// FUNCTION: HGSIM 0x100d33ec
void __cdecl Palette_RestorePending(void)
{
    if (g_keep650 == 0 || g_paletteUse.busy > 0)
        return;
    g_keep650 = 0;
    Palette_LoadIndex(g_paletteUse.wanted);
    g_paletteUse.active = g_paletteUse.wanted;
}

// FUNCTION: HGSIM 0x100d36d6
uint32_t __cdecl Palette_SetOffset(uint32_t a, uint32_t b, uint32_t c)
{
    return Palette_Fade(g_paletteUse.base + a, b, c);
}

