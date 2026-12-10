#include "../ai/cache_clear.h"
#include "../sound/mono_clear.h"
#include "../ai/fns.h"
#include "../debug/mono_clear.h"
#include "../util/access.h"
#include "crt_f.h"
#include "../ai/ai_target.h"
#include "../sound/mono_show.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/texts.h"
#include "../data/settings.h"
#include "../data/records9.h"
#include "../crt/crt_f_4.h"
#include "cache_clear.h"
static const char g_monoTextBlank27[28] = "                           ";  /* "                           " (was 0x1012de34) */
static const char g_monoFormatCacheItems[28] = "Items in cache: %li     ";  /* "Items in cache: %li     " (was 0x1012de18) */

typedef int(__cdecl *SprintfFn)(char *dst, const char *format, ...);
typedef int(__cdecl *Call12Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                               uint32_t, uint32_t, uint32_t, uint32_t);

// FUNCTION: HGSIM 0x10008197
void __cdecl Cache_ShowItemCount(void)
{
    char text[0x1c];

    Crt_SPrintf(text, g_monoFormatCacheItems, g_resItems.count);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x23, 0x18, 0xf);
    g_monoClearCacheItems = 1;
}

// FUNCTION: HGSIM 0x100081dd
void __cdecl Cache_ClearItemCount(void)
{
    char text[0x1c];

    Crt_SPrintf(text, g_monoTextBlank27, 0x19, 0x19);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x23, 0x18, 0xf);
    g_monoClearCacheItems = 0;
}
