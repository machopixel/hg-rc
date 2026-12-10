#include "debug_on.h"
#include "../data/gameconfig.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../world/cache_dump.h"
#include "../misc/fns.h"
#include "../misc/fns_1004.h"
#include "../view/camera_mode.h"
#include "../net/hud_save.h"
#include "../files/crt_f.h"
#include "../data/missions.h"
#include "../data/keys.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../core/options_is.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_dump.h"
#include "../hud/hud_save.h"
#include "../view/state.h"
#ifdef _MSC_VER
#include <intrin.h>
static const char g_textLodHigh[24] = "LOD Quality HIGH";

#endif

#define W9H_TOGGLE(var) ((var) = ((var) == 0))

/* Formats `text` into the 40-byte buffer of the caller and shows it for 0x16a ticks. */
static void W9h_Announce(char *buf, const char *text)
{
    Crt_SPrintf(buf, text);
    Hud_ShowMessage(buf, g_statusText, 0x16a, 0x32);
}

/* The objective state the two debug keys 0x98 / 0x99 change: side [0x101303d0], row [0x1015d108]. */
static uint8_t *W9h_MissionByte(void)
{
    return &g_missions.sides[g_mono.page].rows[g_mono.objectiveRow].state;
}

// FUNCTION: HGSIM 0x1008b922
void __cdecl Debug_OnKey(uint32_t key)
{
    char buf[40];

    switch (key & 0xffff) {
    case 0x15:
        Camera_SetMode(2);
        break;
    case 0x17:
        Camera_StepTarget(1, 0);
        break;
    case 0x18:
        Camera_StepTarget(0, 0);
        break;
    case 0x26:
#ifdef _MSC_VER
        __debugbreak();
#else
        __asm__ volatile("int3");
#endif
        break;
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    case 0x7d:
    case 0x7e:
    case 0x7f:
    case 0x80:
    case 0x81:
        g_debugKillSystem = (int32_t)((key & 0xffff) - 0x78);
        break;
    case 0x82:
        g_debugKillSystem = 0;
        break;
    case 0x83:
        W9h_Announce(buf, g_text.headSelected);
        g_debugKillKind = 1;
        break;
    case 0x84:
        W9h_Announce(buf, g_text.rightTorsoSelected);
        g_debugKillKind = 2;
        break;
    case 0x85:
        W9h_Announce(buf, g_text.centerTorsoSelected);
        g_debugKillKind = 3;
        break;
    case 0x86:
        W9h_Announce(buf, g_text.leftTorsoSelected);
        g_debugKillKind = 4;
        break;
    case 0x87:
        W9h_Announce(buf, g_text.rightArmSelected);
        g_debugKillKind = 5;
        break;
    case 0x88:
        W9h_Announce(buf, g_text.leftArmSelected);
        g_debugKillKind = 6;
        break;
    case 0x89:
        W9h_Announce(buf, g_text.rightLegSelected);
        g_debugKillKind = 7;
        break;
    case 0x8a:
        W9h_Announce(buf, g_text.leftLegSelected);
        g_debugKillKind = 8;
        break;
    case 0x8b:
    case 0x8c:
    case 0x8d:
    case 0x8e:
    case 0x8f:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x94:
        g_mono.page = (key & 0xff) - 0x8b;
        if (((int32_t)g_mono.page) >= g_missions.sideCount)
            g_mono.page = 0xffffffffu;
        break;
    case 0x95:
        g_mono.page = (uint32_t)(g_mono.page != 0xffffffffu) - 2u;
        break;
    case 0x96:
        g_mono.objectiveRow -= 1;
        break;
    case 0x97:
        g_mono.objectiveRow += 1;
        break;
    case 0x98:
        if (g_mono.page != 0xffffffffu && *W9h_MissionByte() == 3)
            *W9h_MissionByte() = 6;
        break;
    case 0x99:
        if (g_mono.page != 0xffffffffu && *W9h_MissionByte() == 3)
            *W9h_MissionByte() = 5;
        break;
    case 0x9a:
        Options_Toggle(0x100);
        break;
    case 0x9b:
        Options_Toggle(0x200);
        break;
    case 0x9c:
        Options_Toggle(0x400);
        break;
    case 0x9d:
        Options_Toggle(0x800);
        break;
    case 0x9f:
        g_mono.showMemory = (g_mono.showMemory == 0);
        g_mono.memoryShown = g_mono.showMemory;
        break;
    case 0xa1:
        if (g_renderOptions.viewMode == 0)
            g_renderOptions.viewMode = 1;
        else if (g_renderOptions.viewMode == 1)
            g_renderOptions.viewMode = 2;
        else
            g_renderOptions.viewMode = 0;
        break;
    case 0xa2:
        W9H_TOGGLE(g_mono.showFrameRate);
        g_mono.countFrames = g_mono.showFrameRate;
        break;
    case 0xa3:
        (HUD_PANEL(0))->word6.u16 = (uint16_t)((HUD_PANEL(0))->word6.s16 == 0);
        break;
    case 0xa4:
        W9H_TOGGLE(g_mono.showCounts);
        g_mono.countAlways = g_mono.showCounts;
        break;
    case 0xa5:
        W9H_TOGGLE(g_mono.showPosition);
        g_mono.positionOn = g_mono.showPosition;
        break;
    case 0xa8:
        if (GAMECFG->splashDamage == 0) {
            GAMECFG->splashDamage = 1;
            W9h_Announce(buf, g_text.splashDamageOn);
        } else {
            GAMECFG->splashDamage = 0;
            W9h_Announce(buf, g_text.splashDamageOff);
        }
        break;
    case 0xa9:
        if (GAMECFG->collisionDamage == 0) {
            GAMECFG->collisionDamage = 1;
            W9h_Announce(buf, g_text.collisionDamageOn);
        } else {
            GAMECFG->collisionDamage = 0;
            W9h_Announce(buf, g_text.collisionDamageOff);
        }
        break;
    case 0xaa:
        if (GAMECFG->heatTracking == 0) {
            GAMECFG->heatTracking = 1;
            W9h_Announce(buf, g_text.heatTrackingOn);
        } else {
            GAMECFG->heatTracking = 0;
            W9h_Announce(buf, g_text.heatTrackingOff);
        }
        break;
    case 0xab:
        if (g_effectMode == 2) {
            g_effectMode = 1;
            W9h_Announce(buf, g_textLodHigh);
        } else {
            g_effectMode = 2;
            W9h_Announce(buf, g_text.lodQualityLow);
        }
        break;
    case 0xac:
        Cache_DumpLog();
        break;
    case 0xae:
        W9H_TOGGLE(g_keyToggle);
        break;
    case 0xaf:
        W9H_TOGGLE(g_mono.showFrameRate);
        break;
    case 0xb1:
        W9H_TOGGLE(g_mono.showPosition);
        break;
    case 0xb2:
        W9H_TOGGLE(g_mono.showCounts);
        break;
    case 0xb3:
        if (g_renderOptions.drawMode == 0)
            g_renderOptions.drawMode = 2;
        else if (g_renderOptions.drawMode == 1)
            g_renderOptions.drawMode = 0;
        else
            g_renderOptions.drawMode = 1;
        break;
    case 0xb4:
        W9H_TOGGLE(g_mono.showWordTable);
        break;
    default:
        break;
    }
}
