#include "../debug/error_fatal.h"
#include "../util/access.h"
#include "lang_read.h"
#include "../menu/rect_scale.h"
#include "text_init.h"
#include "../hud/cache_load.h"
#include "../data/lang.h"
#include "../data/pool.h"
#include "../data/texts.h"
#include "lang_setup.h"
#include "../menu/text_init.h"
#include "../platform/window_after.h"

// FUNCTION: HGSIM 0x1005f6c6
void __cdecl Lang_Setup(void)
{
    char *dll = g_langDllName;
    char *sim = g_langSimFile;

    Lang_ReadIni(dll, sim);
    g_langTextTable = (struct LangTable *)Lang_ReadFile(sim);
    Text_InitStrings();
    /* KEYBOARD.DLL is dropped: the original's path for a DLL that does not load.
     * The key table [0x10143a00] keeps its built-in contents (no language remap) and [0x101668e8] (multi-byte
     * project text) is left as it is. */
    g_langLibrary = 0;
    Window_AfterMessageNone();
}
