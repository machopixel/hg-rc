#include "../world/cache_dump.h"
#include "../data/resstream.h"
#include "../hud/hudobj_set_3.h"
#include "../sound/mono_clear.h"
#include "../world/str_compare.h"
#include "crt_str.h"
#include "../crt/crt_f.h"
#include "../util/access.h"
#include "crt_f.h"
#include "../hud/cache_load.h"
#include "../world/keyboard_flush.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../debug/debug_log.h"
#include "../debug/error_system.h"
#include "../debug/mono_clear.h"
#include "cache_load.h"
#include "../world/world_chunk_2.h"
#include "res_parse.h"
static const char g_chunkFmtPrjFileIDFmtD[20] = "\nPrj file ID# %d: ";  /* \nPrj file ID# %d:  (was 0x10134fb8) */
static const char g_chunkFmtFmtSIDFmtD[12] = "%s ID %d";  /* %s ID %d (was 0x10134fcc) */
static const char g_chunkFmtFmtS[8] = "\n%s: ";  /* \n%s:  (was 0x10134fb0) */

// FUNCTION: HGSIM 0x100278c0
ResStream *__cdecl Res_ParseEntry(const uint8_t *rec, ResStream *out)
{
    char text[0x110];
    const ResKey *key = (const ResKey *)(const void *)rec;
    int32_t id = key->id;
    uint8_t *res;

    Str_CopyN(out->name, key->name, 8);
    out->name[8] = 0;
    if (g_nameLookupOn != 0) {
        if ((int8_t)key->name[0] != 0)
            Crt_SPrintf(text, (g_chunkFmtFmtS), key->name);              /* "\n%s: " */
        else
            Crt_SPrintf(text, (g_chunkFmtPrjFileIDFmtD), (int)key->id);     /* "\nPrj file ID# %d: " */
        Debug_LogText(text);
    }
    out->cached = 1;
    out->id = (int16_t)id;
    res = Cache_Load((char *)key->name, (char *)FILE_EXT(FX_BWD), (uint32_t *)(0));
    if (res == 0)
        Error_System(0x2a, (g_chunkFmtFmtSIDFmtD), key->name, (int)key->id, 0);   /* "%s ID %d" */
    if (res == 0)
        return 0;
    out->size = U32(res, 4);
    out->limit = S32(res, 8);
    out->base = (uint8_t *)res;
    out->cursor = (uint8_t *)res;
    return out;
}
