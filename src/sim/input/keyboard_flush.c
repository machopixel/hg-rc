#include "../world/keyboard_flush.h"
#include "../debug/replay.h"
#include "../../platform/input.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../ai/group_profile.h"
#include "input_add.h"
#include "key_set.h"
#include "../data/input.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "input_key_2.h"
#include "keyboard_flush.h"
#include "../misc/key_set.h"

#define W28_ACTIVE() g_window.active        /* 0 while the game window is in the background */
#define W28_QUIT() g_quitRequested          /* set when the game should end */
#define W28_MODE_W() g_window.mode.w       /* the screen-mode box, 640x480 in a mission */
#define W28_MODE_H() g_window.mode.h
#define W28_CLIPPED() g_window.mouse.clipped       /* 1 while the mouse is held in the box */
#define W28_RECLIP() g_window.mouse.captured        /* set by the sim when the box must be set up again */

static int g_open, g_openFailed, g_captured;
float g_w28MouseX, g_w28MouseY;             /* the position inside the box, in screen-mode pixels */

void W28_InputReset(void)
{
    g_open = 0;
    g_openFailed = 0;
    g_captured = 0;
    g_w28FocusPaused = 0;
    Input_SetMessageRules(((int *)&g_quitRequested), ((const int *)&g_window.mouse.cursorShown));
}

void W28_InputExit(void)
{
    if (!g_open)
        return;
    Input_MouseCapture(0);
    Input_Close();
    g_open = 0;
}

int __cdecl W28_PumpKeys(void)
{
    InputPumpInfo info;
    InputKey key;
    int n = 0;

    Input_Pump(&info);
    while (Replay_NextKey(&key)) {     /* the replay test (debug/replay.h) */
        uint32_t lParam = (uint32_t)key.scancode << 16 | (uint32_t)key.extended << 24;

        if (key.down) {
            Key_SetState((uint32_t)key.vk, lParam, 1);
        } else {
            Input_QueueKey(key.vk);
            Key_SetState((uint32_t)key.vk, lParam, 0);
        }
        n++;
    }
    return n;
}

// FUNCTION: HGSIM 0x10057afc
int __cdecl Keyboard_Flush(void)
{
    W28_PumpKeys();
    g_keyRing.tail = 0;
    g_keyRing.head = 0;
    return 0;
}

// FUNCTION: HGSIM 0x1007d948
int __cdecl Mouse_Release(void)
{
    Input_MouseCapture(0);
    g_captured = 0;
    W28_CLIPPED() = 0;
    return 0;
}

// FUNCTION: HGSIM 0x1007d961
int __cdecl Mouse_Recentre(int unused, int axis)
{
    (void)unused;
    if (W28_ACTIVE() != 0) {
        if (axis == 0)
            g_w28MouseY = (float)(W28_MODE_H() / 2);
        else if (axis == 1)
            g_w28MouseX = (float)(W28_MODE_W() / 2);
    }
    return 0;
}

// FUNCTION: HGSIM 0x1007d9d8
int __cdecl Mouse_Read(int unused, int32_t *pos, uint32_t *buttons)
{
    float dx, dy;
    int32_t x, y;

    if (Replay_Value('A', W28_ACTIVE()) == 0) {    /* the replay test (debug/replay.h) */
        if (W28_CLIPPED() != 0) {
            Input_MouseCapture(0);
            g_captured = 0;
            W28_CLIPPED() = 0;
        }
        *buttons = 0;
        return 0;
    }
    if (W28_CLIPPED() == 0 || W28_RECLIP() != 0) {
        Input_MouseCapture(1);
        g_captured = 1;
        Mouse_Recentre(unused, 0);
        Mouse_Recentre(unused, 1);
        W28_CLIPPED() = 1;
        W28_RECLIP() = 0;
    }
    if (buttons != 0)
        *buttons = Replay_Value('B', Input_MouseButtons()) & 7u;
    if (pos != 0) {
        Input_MouseTake(&dx, &dy);
        Replay_MouseMove(&dx, &dy);
        g_w28MouseX += dx;
        g_w28MouseY += dy;
        if (g_w28MouseX > (float)(W28_MODE_W() - 1))
            g_w28MouseX = (float)(W28_MODE_W() - 1);
        if (g_w28MouseX < 0.0f)
            g_w28MouseX = 0.0f;
        if (g_w28MouseY > (float)(W28_MODE_H() - 1))
            g_w28MouseY = (float)(W28_MODE_H() - 1);
        if (g_w28MouseY < 0.0f)
            g_w28MouseY = 0.0f;
        x = (int32_t)g_w28MouseX;
        y = (int32_t)g_w28MouseY;
        if (x >= 0 && x < W28_MODE_W() && y >= 0 && y < W28_MODE_H()) {
            pos[0] = (int32_t)(((uint32_t)y * 2u - (uint32_t)W28_MODE_H()) << 16) / W28_MODE_H();
            pos[1] = (int32_t)(((uint32_t)x * 2u - (uint32_t)W28_MODE_W()) << 16) / W28_MODE_W();
        }
    }
    return 0;
}

// FUNCTION: HGSIM 0x10086b99
void __cdecl Window_MessageStep(void)
{
    if (W28_ACTIVE() == 0)
        Input_WaitEvent();
    if (W28_QUIT() != 0)
        return;
    if (!g_open && !g_openFailed && Plat_GameWindow() != 0) {
        g_open = Input_Open(Plat_GameWindow());
        g_openFailed = !g_open;
    }
    W28_PumpKeys();
}
