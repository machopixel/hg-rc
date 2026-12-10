#include "../world/keyboard_flush.h"
#include "../debug/replay.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../world/light_free.h"
#include "../core/game_resume.h"
#include "../core/game_pause.h"
#include "../hud/screen_state.h"
#include "../data/timers.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "drivers.h"
#include "../data/display.h"
#include "../render/plugin.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../input/input_clear.h"
#include "../menu/screen_state.h"
#include "window_proc.h"

#define W28_WINDOW() Plat_GameWindow()

typedef void(__cdecl *W28VoidFn)(void);
typedef void(__cdecl *W28PaletteFn)(uint32_t first, uint32_t count, void *colours, uint32_t now);
typedef int32_t(__cdecl *W28IntFn)(int32_t);

int g_w28FocusPaused;

static void W28_SetPalette(void)
{
    if (g_displayDriver != 0)
        Display_SetPalette(0, 0x100, (g_displayPalette), 1);
}

// FUNCTION: HGSIM 0x100867a2
/* message 0x46 (WM_WINDOWPOSCHANGING)'s lParam: a WINDOWPOS */
typedef struct SimWindowPos {
    void *window;           /* +0x0 */
    void *insertAfter;      /* +0x4 */
    uint32_t x, y;          /* +0x8 */
    uint32_t cx, cy;        /* +0x10 */
    uint32_t flags;         /* +0x18 */
} SimWindowPos;
#if UINTPTR_MAX == 0xffffffffu
typedef char SimWindowPos_Size[sizeof(SimWindowPos) == 0x1c ? 1 : -1];
#endif

intptr_t __stdcall Window_Proc(void *window, uint32_t message, uintptr_t wParam, intptr_t lParam)
{
    void *win = (void *)window;
    uint32_t t;

    if (message >= 0x100 && message <= 0x108)
        return 0;
    if (message == 0x02 || message == 0x1c || message == 0x10 || message == 0x46 || message == 0x30f)
        Replay_NoteMessage(message, (uint32_t)wParam);   /* the replay test (debug/replay.h): logged, not replayed.
                                                           x64-ok: for these messages wParam is 0 or a 0/1 flag */
    switch (message) {
    case 0x0f:
        if (g_window.shown != 0 && g_renderMode == 2) {
            Screen_Present();
            Plat_WindowPainted(win);
            return 0;
        }
        break;
    case 0x02:
        Plat_RequestQuit();
        return 0;
    case 0x1c:
        if (g_quitRequested != 0)
            break;
        g_window.activation = (uint32_t)wParam;   /* x64-ok: WM_ACTIVATEAPP's wParam is a 0/1 flag */
        g_window.active = g_window.activation;
        if (g_window.active == 1) {
            /* 1.2 (0x10071397): the game resumes (0x10075070 = Game_ResumeTimers). Fix: only after its own pause */
            if (g_w28FocusPaused) {
                g_w28FocusPaused = 0;
                Game_ResumeTimers();
            }
            Input_ClearModifiers();
            Plat_WindowShow(W28_WINDOW(), PLAT_SHOW_RESTORE);
            if (g_clockResume != 0)
                RestoreDevice();
        } else {
            /* 1.2: the game pauses (0x1007504e = Game_PauseTimers). Fix: not while the clock is already held (timer
             * flag 0x200: the HUD menu, the hold in Clock_Frame), whose owner resumes it; never in a network game */
            if ((g_timerState.flags & 0x200) == 0 && g_netRole == 0) {
                g_w28FocusPaused = 1;
                Game_PauseTimers();
            }
            if (g_clockResume != 0)
                LostDeviceDisplay();
            Plat_WindowShow(W28_WINDOW(), PLAT_SHOW_MINIMIZE);
        }
        W28_SetPalette();
        return 0;
    case 0x10:
        g_quitRequested = 1;
        g_quitCount = g_quitCount + 2;
        return 0;
    case 0xa0:
        if (g_window.mouse.cursorShown == 0 && g_renderMode == 2) {
            Plat_CursorVisible(1);
            g_window.mouse.cursorShown = 1;
        }
        break;
    case 0x46:
        if (g_window.posLocked == 0)
            break;
        t = Plat_EventTime();
        if (t > g_eventLockUntil && (g_eventLockUntil > g_readoutTime || t < g_readoutTime)) {
            g_window.posLocked = 0;
        } else {
            ((SimWindowPos *)lParam)->x = g_window.kept[0];
            ((SimWindowPos *)lParam)->y = g_window.kept[1];
            ((SimWindowPos *)lParam)->cx = g_window.kept[2];
            ((SimWindowPos *)lParam)->cy = g_window.kept[3];
        }
        return 0;
    case 0x200:
        if (g_window.mouse.cursorShown != 0 &&
            (g_simRunning == 0 || Screen_State(5) == 1)) {
            Plat_CursorVisible(0);
            g_window.mouse.cursorShown = 0;
        }
        return 0;
    case 0x30f:
        if (g_displayDriver != 0) {
            W28_SetPalette();
            return 1;
        }
        return 0;
    default:
        break;
    }
    return Plat_WindowDefault(win, message, wParam, lParam);
}
