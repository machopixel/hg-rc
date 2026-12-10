#include "panel_open.h"
#include "../data/screenkey.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../gear/menu_clear.h"
#include "../core/core.h"
#include "light_enable.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "../hud/cache_load.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../files/cache_load.h"
#include "../input/input_poll_2.h"
#include "menu_clear.h"
#include "screen_find_3.h"

/* The cache loader (thunk 0x10003413): Cache_Load(name, extension, 0) -> data or NULL, as the dword the TextPanel
   fields keep. */
#define LOAD(name, ext) Cache_Load((char *)(name), (char *)(ext), (uint32_t *)(0))

// FUNCTION: HGSIM 0x10074fce
void __cdecl Screen_LoadImages(void *obj)
{
    TextPanel *tp = (TextPanel *)obj;

    if (tp->image != 0)
        tp->backImage = LOAD(tp->image, FILE_EXT(FX_SHP));
    else
        tp->backImage = 0;
    if (tp->cursor[0] != 0)
        tp->cursor[1] = LOAD(tp->cursor[0], FILE_EXT(FX_SHP));
    else
        tp->cursor[1] = 0;
    tp->label = g_statusText;
    tp->font = LOAD(tp->label, FILE_EXT(FX_FONT));
}

// FUNCTION: HGSIM 0x10075063
int __cdecl Panel_Open(ScreenKey *p)
{
    void *obj = 0;

    if (g_loadTimer == -1)
        g_loadTimer = (int32_t)(u32a)((uint32_t)(int32_t)(int16_t)Timer_Alloc(0x100));
    Timer_Reset(((u32a)g_loadTimer));
    if (p->key >= 1 && p->key <= 0xd) {
        p->panel = g_timerObjects[p->key];
        obj = p->panel;
    }
    if (obj == 0)
        return 0;
    Menu_Clear(obj);
    Menu_Push(obj, ((TextPanel *)obj)->checks);
    g_screenKeys.nodesFrozen = (int32_t)(u32a)(((u32a)g_screenKeys.nodesFrozen) + 1);
    if (((TextPanel *)obj)->flags & 1)
        Input_PollAllOff();
    return 1;
}
