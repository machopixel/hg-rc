#include "../mission/panel_close.h"
#include "../data/textpanels.h"
#include "../data/screenkey.h"
#include "input_key.h"
#include "../util/access.h"
#include "../files/crt_str.h"
#include "../hud/ai_choose.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/crt9.h"
#include "../files/lang_key.h"
#include "../input/input_key.h"
#include "panel_close.h"

// FUNCTION: HGSIM 0x10075124
void __cdecl Panel_Close(ScreenKey *obj)
{
    TextPanel *block = (TextPanel *)(uintptr_t)obj->panel;

    if (block != 0) {
        if (block->backImage != 0) {
            Name_Release((const uint32_t *)(const void *)block->image, (const char *)FILE_EXT(FX_SHP));
            block->backImage = 0;
        }
        if (block->cursor[1] != 0) {
            Name_Release((const uint32_t *)(uintptr_t)block->cursor[0], (const char *)FILE_EXT(FX_SHP));
            block->cursor[1] = 0;
        }
        if (block->font != 0) {
            Name_Release((const uint32_t *)(const void *)block->label, (const char *)FILE_EXT(FX_FONT));
            block->font = 0;
        }
        if ((block->flags & 1) != 0)
            Input_PollAllOn();
    }
    obj->panel = 0;
    g_screenKeys.nodesFrozen = (int32_t)(u32a)(((u32a)g_screenKeys.nodesFrozen) - 1);
}
