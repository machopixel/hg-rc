#include "../gear/sound_pan.h"
#include "../sound/mono_clear.h"
#include "mono_clear.h"
#include "../world/bits_of.h"
#include "../files/crt_f.h"
#include "../sound/mono_show.h"
#include "../gear/obj_tree.h"
#include "../data/sight.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/settings.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "mono_show_4.h"
static const char g_monoFormatWidthA[12] = "%%%d.%ds";  /* "%%%d.%ds" (was 0x1012dcf0) */

// FUNCTION: HGSIM 0x10007c45
void __cdecl Mono_ShowBlankLine(void)
{
    char format[16];
    char text[16];

    Crt_SPrintf(format, g_monoFormatWidthA, 0xe, 0xe);
    Crt_SPrintf(text, format, (g_strEmptyB));
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x2f, 0, 0x78);
    g_mono.clearFrameRate = 0;
}
