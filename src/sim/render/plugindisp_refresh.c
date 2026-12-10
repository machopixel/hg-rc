#include "plugindisp_refresh.h"
#include "../view/screen_types.h"
#include "../data/view.h"
#include "../data/renderstate.h"
#include "plugin.h"
#include "../data/records9.h"

#define LOCK_DISPLAY(p) ((unsigned char *)LockDisplay(p))
#define UNLOCK_DISPLAY UnlockDisplay
#define REFRESH_DISPLAY RefreshDisplay

// FUNCTION: HGSIM 0x100877c3
int __cdecl PluginDisp_UnlockRefresh(void)
{
    if (g_displayLocked != 0)
        UNLOCK_DISPLAY();
    REFRESH_DISPLAY();
    return 0;
}

// FUNCTION: HGSIM 0x100877f9
int __cdecl PluginDisp_Refresh_100877f9(void)
{
    REFRESH_DISPLAY();
    return 0;
}

// FUNCTION: HGSIM 0x10087813
int __cdecl PluginDisp_Refresh_10087813(void)
{
    REFRESH_DISPLAY();
    return 0;
}

// FUNCTION: HGSIM 0x10087a0c
int __cdecl PluginDisp_Lock(void)
{
    int stride;
    unsigned char *pixels;

    g_displayLocked = 1;
    pixels = LOCK_DISPLAY(&stride);
    g_paletteSource->pixels = pixels;
    g_paletteSource->maxX = (int32_t)((uint32_t)stride - 1);
    return 0;
}
