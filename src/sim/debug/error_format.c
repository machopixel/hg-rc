#include "../world/sceneobj_frame.h"
#include "../util/access.h"
#include "../world/sceneobj_list.h"
#include "../sound/mono_clear.h"
#include "../files/cache_compare.h"
#include "../files/crt_f.h"
#include "../crt/crt_fmt.h"
#include "../ai/debug_file.h"
#include "../hud/cache_load.h"
#include "../world/sceneobj_load.h"
#include "../world/keyboard_flush.h"
#include "../view/detail.h"
#include "../data/platform.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "debug_file.h"
#include "error_format.h"
#include "mono_clear.h"
static const char g_errorFormatTwo[8] = "%s %s\n";  /* "%s %s\n" (was 0x10151484) */

// FUNCTION: HGSIM 0x100bc4f7
char *__cdecl Error_Format(const char *a, const char *b)
{
    char *buf = g_errorText + 0x400;   /* the error text's second half (was 0x1017da18) */

    Crt_SPrintf(buf, g_errorFormatTwo, a, b);
    Debug_FileText((const char *)(buf));
    Mono_PrintText(buf);
    return buf;
}
