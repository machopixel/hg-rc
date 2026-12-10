#include "../world/node_free.h"
#include "../misc/fns_100d.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../hud/ai_choose.h"
#include "../crt/crt_f.h"
#include "../crt/crt_c.h"
#include "../hud/cache_load.h"
#include "../fx/palette_load.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "screen_load.h"

// FUNCTION: HGSIM 0x100d37ea
void __cdecl Screen_LoadSlotImage(const char *name, int slot)
{
    Str_Copy(g_paletteNames[slot], name);
    Cache_Load((char *)(name), (char *)FILE_EXT(FX_COL), (uint32_t *)(0));
    Name_Release((const uint32_t *)(name), (const char *)FILE_EXT(FX_COL));
}
