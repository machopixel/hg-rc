#include "../ai/mono_show.h"
#include "../gear/model_set.h"
#include "mono_clear.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../world/bits_of.h"
#include "../ai/ai_fire.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/view9.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "mono_show.h"
static const char g_monoFormatWidthC[12] = "%%%d.%ds";  /* "%%%d.%ds" (was 0x1012de68) */
static const char g_monoFormatWidthB[12] = "%%%d.%ds";  /* "%%%d.%ds" (was 0x1012de0c) */

// FUNCTION: HGSIM 0x10008123
void __cdecl Mono_ShowStatusLines(void)
{
    char format[0x34];
    char line[0x34];

    Crt_SPrintf(format, g_monoFormatWidthB, 0x32, 0x32);
    Crt_SPrintf(line, format, (g_strEmptyB));
    if (g_monoEnabled != 0)
        Mono_PutText(line, 0x32, 1, 0xf);
    if (g_monoEnabled != 0)
        Mono_PutText(line, 0x32, 2, 0xf);
    g_mono.clearPosition = 0;
}

// FUNCTION: HGSIM 0x100082be
void __cdecl Mono_ShowStatusShort(void)
{
    char format[0x10];
    char line[0x10];

    Crt_SPrintf(format, g_monoFormatWidthC, 0xc, 0xc);
    Crt_SPrintf(line, format, (g_strEmptyB));
    if (g_monoEnabled != 0)
        Mono_PutText(line, 0x40, 0, 0x78);
    g_mono.clearMemory = 0;
}
