#include "../world/cache_dump.h"
#include "../data/crtstream.h"
#include "../hud/hudobj_set_3.h"
#include "../sound/mono_clear.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_f.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../hud/cache_load.h"
#include "../world/keyboard_flush.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "debug_log.h"
#include "error_system.h"
#include "mono_clear.h"
#include "../files/cache_load.h"
#include "../world/world_chunk_2.h"
static const char g_chunkFmtHgdebugTxt[12] = "hgdebug.txt";  /* hgdebug.txt (was 0x10134ff0) */
static const char g_chunkFmtFmtSB[4] = "%s";  /* %s (was 0x10134ffc) */
static const char g_chunkFmtA[4] = "a";  /* a (was 0x10134fec) */

// FUNCTION: HGSIM 0x10027b19
void __cdecl Debug_LogText(const char *text)
{
    CrtStream *f = Crt_FOpen((g_chunkFmtHgdebugTxt), (g_chunkFmtA));   /* "hgdebug.txt", "a" */

    if (f != 0)
        Crt_FPrintf(f, (g_chunkFmtFmtSB), text);                              /* "%s" */
    Crt_FClose(f);
    Mono_PrintText(text);
}
