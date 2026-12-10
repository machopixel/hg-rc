#include "../fx/fx_step.h"
#include "../data/units.h"
#include "../files/settings_get.h"
#include "../fx/fx_new.h"
#include "../files/settings_set.h"
#include "../util/access.h"
#include "../gear/sound_pan.h"
#include "../weapon/obj_box.h"
#include "../world/camera_load.h"
#include "../hud/fx_draw.h"
#include "../files/cache_load.h"
#include "detail.h"
#include "../data/effects.h"
#include "../data/views.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../sound/radio_send.h"
#include "../sound/sound_pan.h"
#include "view_switch_3.h"

/* Starts the sound named by one of the two names of game mode 4's view (0 / 1: its +0x0c / +0x10), if any. */
static void PlayModeSound(int which)
{
    const char *name = g_viewModeLayouts[4]->names[which];

    if (*name != 0)
        Sound_PlayNamedSlot(name, 0, 0, 5, 0x50);
}

// FUNCTION: HGSIM 0x100999fc
int32_t __cdecl View_SwitchMode(void)
{
    int32_t changed = 0;

    if (g_gameMode <= 2 && g_viewModes.previous == 4 && g_viewModes.modeSaved != 0) {
        g_hudObjectsA = g_viewModes.hudObjectsASaved;
        g_hudObjectsB = g_viewModes.hudObjectsBSaved;
        g_viewModes.modeSaved = 0;
    }
    if (((u32a)g_gameMode) == 4 && (g_missionOver != 0 || (UNIT(g_playerSelf)->flags.s16 & 6) != 0))
        g_modeRequest = (int32_t)(u32a)(5);
    if (((u32a)g_gameMode) == ((u32a)g_modeRequest))
        return changed;
    changed = 1;
    switch (((u32a)g_modeRequest)) {
    case 0:
        g_viewModes.previous = ((u32a)g_gameMode);
        g_gameMode = (int32_t)(u32a)(0);
        break;
    case 1:
        g_viewModes.previous = ((u32a)g_gameMode);
        g_gameMode = (int32_t)(u32a)(1);
        break;
    case 2:
        g_viewModes.previous = ((u32a)g_gameMode);
        g_gameMode = (int32_t)(u32a)(2);
        break;
    case 3:
        g_hudMap = 0;
        g_modeRequest = (int32_t)(u32a)(4);
        g_viewModes.frameDriverSaved = g_renderOptions.frameDriver;
        g_renderOptions.frameDriver = FRAME_DRIVER_MODE3;
        PlayModeSound(0);
        Radio_SendOrder(0x27, -1);
        break;
    case 4:
        g_viewModes.previous = ((u32a)g_gameMode);
        g_gameMode = (int32_t)(u32a)(4);
        if (g_viewModes.modeSaved == 0) {
            g_viewModes.hudObjectsASaved = g_hudObjectsA;
            g_hudObjectsA = 0;
            g_viewModes.hudObjectsBSaved = g_hudObjectsB;
            g_hudObjectsB = 0;
            g_hudMapSaved = g_hudMap;
            g_viewModes.modeSaved = 1;
        }
        break;
    case 5:
        g_hudMap = 1;
        g_renderOptions.frameDriver = g_viewModes.frameDriverSaved;
        g_modeRequest = (int32_t)(u32a)(g_viewModes.previous);
        PlayModeSound(1);
        break;
    default:
        break;
    }
    return changed;
}
