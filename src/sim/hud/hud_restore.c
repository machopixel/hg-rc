#include "hud_restore_2.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "hudobj.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../misc/hudobj.h"
#include "../view/view_request_2.h"

/* The seven objects, and where the value for each is saved by Hud_RestorePanels. */
static const int kObjects[7] = {18, 22, 11, 2, 27, 28, 29};   /* g_hudPanels (data/hud9.h) */
static const int kSaved[7] = {2, 3, 1, 0, 4, 5, 6};            /* g_hudPanelSaved */
static const int32_t kDefaults[7] = {9, 10, 8, 1, 0, 12, 13};

static void CallMethod(int panel, uint32_t value)
{
    HudObj_Method11c(HUDPTR(HUD_PANEL(panel)), value);
}

// FUNCTION: HGSIM 0x10077ecd
int __cdecl Hud_RestorePanels(void)
{
    int i;

    if (g_objectsRestore != 0) {
        for (i = 0; i < 7; i++)
            CallMethod(kObjects[i], g_hudPanelSaved[kSaved[i]]);
        g_restoreObjects = g_restoreA;
        g_hudMapToggle = g_restoreHudMap;
        g_modeRequest = (int32_t)(u32a)(((u32a)g_restoreModeRequest));
        View_RequestMode(g_restoreModeRequest);
    }
    return ((s32a)g_objectsRestore);
}

// FUNCTION: HGSIM 0x10077fff
void __cdecl Hud_SetMapPanels(void)
{
    int i;

    for (i = 0; i < 7; i++)
        CallMethod(kObjects[i], (uint32_t)kDefaults[i]);
    g_restoreObjects = 1;
    g_hudMapToggle = 1;
    g_modeRequest = (int32_t)(u32a)(1);
    View_RequestMode(1);
}
