#include "../hud/hud_reset.h"
#include "../data/textpanels.h"
#include "screen_find.h"
#include "../ai/ai_fp.h"
#include "../core/core.h"
#include "../data/input.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "menu_poll.h"
static const float g_inputMenuAxisLow = -8192.0f;
static const float g_inputMenuAxisHigh = 8192.0f;

#define KEY g_playerControls.key
#define CODE ((u32a)g_screenKeys.last)

// FUNCTION: HGSIM 0x10075371
void __cdecl Menu_PollKey(void)
{
    void *node;
    uint32_t flags;

    g_screenKeys.last = (int32_t)(u32a)(0);
    node = Screen_FindActive();
    if (node == 0)
        return;
    flags = ((const TextPanel *)node)->flags;   /* the active key's TextPanel (+0x04) */
    if (KEY != 0) {
        int key = KEY;

        if (key == 0x1b) {
            g_screenKeys.last = (int32_t)(u32a)((uint32_t)KEY);
        } else if (key >= 0x30 && key <= 0x39) {
            g_screenKeys.last = (int32_t)(u32a)((uint32_t)KEY);
        } else if ((flags & 1) != 0) {
            int ok = 0;

            if (key <= 0xd)
                ok = key == 0xd || key == 9;
            else if (key <= 0xc9)
                ok = key >= 0xc6 || key == 0x20;
            else
                ok = key == 0x209;
            if (ok)
                g_screenKeys.last = (int32_t)(u32a)((uint32_t)KEY);
        }
        if (CODE == (uint32_t)(int)KEY)
            KEY = 0;
    } else if ((flags & 1) != 0) {
        if ((int8_t)g_playerControls.menuEnter != 0)
            g_screenKeys.last = (int32_t)(u32a)(0xd);
        else if ((int8_t)g_playerControls.menuAbort != 0)
            g_screenKeys.last = (int32_t)(u32a)(0x1b);
        if (CODE == 0 && Timer_Elapsed(((u32a)g_loadTimer)) > 0x5a) {
            float v = g_playerControls.menuItem;

            if (!(v >= g_inputMenuAxisLow))
                g_screenKeys.last = (int32_t)(u32a)(0xc6);
            else if (v > g_inputMenuAxisHigh)
                g_screenKeys.last = (int32_t)(u32a)(0xc7);
        }
        if (CODE == 0 && Timer_Elapsed(((u32a)g_loadTimer)) > 0x2d) {
            float v = g_playerControls.menuValue;

            if (!(v >= g_inputMenuAxisLow))
                g_screenKeys.last = (int32_t)(u32a)(0xc9);
            else if (v > g_inputMenuAxisHigh)
                g_screenKeys.last = (int32_t)(u32a)(0x20);
        }
    }
    if (CODE != 0 && (flags & 1) != 0) {
        Timer_Reset(((u32a)g_loadTimer));
        g_playerControls.menuItemReset = 1;
        g_playerControls.menuValueReset = 1;
    }
}
