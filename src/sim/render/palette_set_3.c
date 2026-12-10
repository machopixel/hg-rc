#include "../gear/gearstat_ratio.h"
#include "../data/cacheitem.h"
#include "../data/cachetype.h"
#include "../misc/fns_1004.h"
#include "../ai/ai_defs.h"
#include "../hud/render_submit.h"
#include "../world/str_compare.h"
#include "../files/cache_compare.h"
#include "../files/array_binary.h"
#include "../fx/palette_load.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/texts.h"
#include "../data/gear.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "palette_load_2.h"
#include "palette_set_3.h"

/* The cache entry of the mission palette (name 0x10185620, type [0x1014ced4]): Cache_Find's lookup without its use
   count and time stamp update. 0 when it is not cached. */
static void *W3t_PaletteEntry(void)
{
    const uint32_t *key = ((const uint32_t *)g_paletteNames);
    CacheType *table = (Array_BinarySearch(
        (void *)g_cacheTypes, FILE_EXT(FX_COL), (ArrayCompareFn)Cache_CompareTypeKey));
    CacheItem *entry;

    if (table == 0 || table->buckets == 0)
        return 0;
    for (entry = CACHE_BUCKET(table, (int32_t)(key[0] ^ key[1]) % table->buckets); entry != 0;
         entry = entry->next) {
        if (Str_CompareN((const char *)entry->key, (const char *)key, 8) == 0)
            return entry;
    }
    return 0;
}

// FUNCTION: HGSIM 0x1004b7d2
void __cdecl Palette_SetBrightness(int value)
{
    uint32_t saved = ((u32a)g_volumeSaved);

    g_volumeSaved = (int32_t)(u32a)((uint32_t)value);
    /* The original sets only the 2D palette here ([0x1015e688] + 0x18 with [0x109b8c00]); the 3D texture palette
       is built at mission start (Palette_Load0), so its brightness needed a restart. With the renderer
       ([0x1017b940]) that slot is 0x1008792c, which rewrites the 2D colour table 0x10156dcc from [0x109b8c00], a
       palette only the GDI / DirectDraw / DISPDIB drivers fill: in renderer modes it is empty, and the menus lost
       their colours (an original bug). In the game (g_simLiveBrightness) both are rebuilt as mission start does
       instead: Palette_Load0 with this gamma row sets the texture palette and, through the driver's +0x14, the 2D
       colour table from the mission palette. The original's non-renderer test is gone
       with its software side. */
    if (g_simLiveBrightness != 0) {
        CacheItem *entry = W3t_PaletteEntry();
        uint32_t count = 0, stampLo = 0, stampHi = 0;

        if (entry != 0) {
            count = entry->uses;
            stampLo = entry->stamp[0];
            stampHi = entry->stamp[1];
        }
        Palette_Load0(0);
        /* its load of the mission palette is a cache hit: use count +1 and a new time stamp, put back */
        if (entry != 0) {
            entry->uses = count;
            entry->stamp[0] = stampLo;
            entry->stamp[1] = stampHi;
        }
    } else {
        Display_SetPalette2D((g_palette2D));
    }
    g_volumeSaved = (int32_t)(u32a)(saved);
}
