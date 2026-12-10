#include "../ai/debug_file.h"
#include "../crt/heap_alloc.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../world/keyboard_flush.h"
#include "../crt/crt_f.h"
#include "../crt/crt_c.h"
#include "../data/groups.h"
#include "../data/pool.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "debug_file.h"
static const char g_logStrFmtS[4] = "%s";  /* %s (was 0x10144340) */

// FUNCTION: HGSIM 0x1005f9aa
int __cdecl Debug_FileText(const char *text)
{
    if (g_logOn == 0 || g_logFile == 0)
        return 0;
    Crt_FPrintf(g_logFile, (g_logStrFmtS), text);
    return 1;
}
