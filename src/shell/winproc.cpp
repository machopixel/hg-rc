/*
 * The shell's window procedure (HGSHELL 1.2 export ShellWindowProc, 0x1002f4b4): turns the window's messages into
 * the current screen's events. The messages keep Windows' numbers, as the sim's window procedure does (plat.h); the
 * Windows calls it made go through the platform layer (BeginPaint / EndPaint: Plat_WindowPainted, PostQuitMessage:
 * Plat_RequestQuit, DefWindowProcA: Plat_WindowDefault).
 */
#include <cstdint>

#include "display.h"
#include "framework.h"
#include "shell.h"
extern "C" {
#include "../platform/plat.h"
}

/* 1.2's window message numbers */
enum {
    MSG_DESTROY = 0x0002,
    MSG_SETFOCUS = 0x0007,
    MSG_KILLFOCUS = 0x0008,
    MSG_PAINT = 0x000f,
    MSG_SETCURSOR = 0x0020,
    MSG_KEYDOWN = 0x0100,
    MSG_KEYUP = 0x0101,
    MSG_CHAR = 0x0102,
    MSG_TIMER = 0x0113,
    MSG_MOUSEFIRST = 0x0200      /* 0x200 move .. 0x206 right double click */
};

int g_shellQuit;          // 0x10247748: the window was destroyed
int g_shellPopupMovie;    // 0x10247754: a movie plays in its own popup window
int g_shellMovieMode;     // 0x10247758: a movie plays in the game window
int g_shellButtonDown;    // 0x1024775c: the left button is down
int g_shellKeyDown;       // 0x10247760: a key is down
int g_shellStopMovie;     // 0x10247710: the popup movie is to stop

static int g_lastPointer;  /* the last pointer message's event data (see MSG_TIMER) */

/* The focused item of the current screen, for a key: screens of kind 0 and 3 have items (1.2 calls their slot
   0x30). Its slot 0x40 (the item's rectangle) is read and not used, as in 1.2. */
static void TouchFocusedItem(ShellScreen *screen)
{
    ShellItem *item = nullptr;
    int kind = screen->Kind();
    ShellRect rect;

    if (kind == 0)
        item = static_cast<ItemScreen *>(screen)->Focused();
    else if (kind == 3)
        item = static_cast<ItemScreen *>(screen)->Focused();
    if (item != nullptr)
        item->GetRect(&rect);
}

/* 0x1002f4b4 */
int32_t ShellWindowProc(void *window, uint32_t message, uint32_t wParam, uint32_t lParam)
{
    ShellScreen *screen = nullptr;
    ShellEvent event;

    if (g_shellDisplay != nullptr) {
        ShellApp *app = g_shellDisplay->App();

        if (app != nullptr)
            screen = app->Current();
    }
    if (screen != nullptr) {
        switch (message) {
        case MSG_SETCURSOR:
            if (g_shellDisplay != nullptr && !g_shellMovieMode)
                g_shellDisplay->Cursor()->Show();
            break;
        case MSG_SETFOCUS:
            g_shellDisplay->SetFocus(1);
            g_shellDisplay->SetPaletteDirty();
            break;
        case MSG_KILLFOCUS:
            g_shellDisplay->SetFocus(0);
            break;
        case MSG_CHAR:
            if (g_shellDisplay->HasFocus()) {
                if (g_shellMovieMode) {
                    g_shellDisplay->StopMovie();
                } else if (g_shellPopupMovie) {
                    g_shellStopMovie = 1;
                } else {
                    TouchFocusedItem(screen);
                    event.type = 0x14;
                    event.data = (int)(wParam & 0xffff);
                    screen->Event(&event);
                    return 0;
                }
            }
            break;
        case MSG_KEYUP:
            g_shellKeyDown = 0;
            break;
        case MSG_KEYDOWN:
            g_shellKeyDown = 1;
            if (g_shellDisplay->HasFocus() && !g_shellMovieMode && !g_shellPopupMovie) {
                TouchFocusedItem(screen);
                event.type = 0x13;
                event.data = (int)(wParam & 0xffff);
                screen->Event(&event);
                return 0;
            }
            break;
        case MSG_MOUSEFIRST + 0:   /* move */
            if (g_shellDisplay->HasFocus() && !g_shellPopupMovie) {
                event.type = 4;
                event.data = (int)g_shellDisplay->PicturePoint(lParam);
                g_lastPointer = event.data;
                screen->Event(&event);
            }
            break;
        case MSG_MOUSEFIRST + 1:   /* left button down */
            g_shellButtonDown = 1;
            if (g_shellDisplay->HasFocus()) {
                if (g_shellMovieMode) {
                    g_shellDisplay->StopMovie();
                } else if (g_shellPopupMovie) {
                    g_shellStopMovie = 1;
                } else {
                    event.type = 8;
                    event.data = (int)g_shellDisplay->PicturePoint(lParam);
                    g_lastPointer = event.data;
                    screen->Event(&event);
                }
            }
            break;
        case MSG_MOUSEFIRST + 2:   /* left button up */
            g_shellButtonDown = 0;
            if (g_shellDisplay->HasFocus() && !g_shellPopupMovie) {
                event.type = 9;
                event.data = (int)g_shellDisplay->PicturePoint(lParam);
                g_lastPointer = event.data;
                screen->Event(&event);
            }
            break;
        case MSG_MOUSEFIRST + 3:   /* left double click, right down / up / double click */
        case MSG_MOUSEFIRST + 4:
        case MSG_MOUSEFIRST + 5:
        case MSG_MOUSEFIRST + 6:
            if (g_shellDisplay->HasFocus()) {
                if (g_shellPopupMovie) {
                    g_shellStopMovie = 1;
                } else {
                    event.type = 0xa + (int)(message - (MSG_MOUSEFIRST + 3));
                    event.data = (int)g_shellDisplay->PicturePoint(lParam);
                    g_lastPointer = event.data;
                    screen->Event(&event);
                }
            }
            break;
        case MSG_TIMER:
            /* the timer's number is the event. 1.2 left the data word unset: a leftover of an earlier message's
               event; here the last pointer message's, which the lists' repeat timer reads as where the pointer is
               (with 0 it took the pointer for gone) */
            if (g_shellDisplay->HasFocus()) {
                event.type = (int)(wParam & 0xffff);
                event.data = g_lastPointer;
                screen->Event(&event);
            }
            break;
        case MSG_PAINT:
            if (g_shellDisplay->HasFocus()) {
                if (!g_shellMovieMode)
                    g_shellDisplay->Present();
                Plat_WindowPainted(window);
                return 0;
            }
            break;
        case MSG_DESTROY:
            Plat_RequestQuit();
            g_shellQuit = 1;
            return 0;
        }
    }
    /* 1.2 passes the message and wParam cut to 16 bits */
    return Plat_WindowDefault(window, message & 0xffff, wParam & 0xffff, lParam);
}

/*
 * 1.2's SetTimer / KillTimer on the shell's window (only the lists' arrow repeat, timer 0x15, 200 ms): the platform
 * layer has no window timers, so the shell keeps its own and the display's update (once per pass of the main loop)
 * hands a due one to the window procedure as the WM_TIMER Windows would have queued.
 */
struct ShellTimer {
    int id;            /* 0: free */
    uint32_t period;
    uint32_t due;
};

static ShellTimer g_shellTimers[4];

void Shell_SetTimer(int id, uint32_t ms)
{
    ShellTimer *slot = nullptr;

    for (ShellTimer &timer : g_shellTimers) {
        if (timer.id == id) {
            slot = &timer;
            break;
        }
        if (timer.id == 0 && slot == nullptr)
            slot = &timer;
    }
    if (slot == nullptr)
        return;
    slot->id = id;
    slot->period = ms;
    slot->due = Plat_TicksMs() + ms;
}

void Shell_KillTimer(int id)
{
    for (ShellTimer &timer : g_shellTimers) {
        if (timer.id == id)
            timer.id = 0;
    }
}

void Shell_RunTimers()
{
    uint32_t now = Plat_TicksMs();

    for (ShellTimer &timer : g_shellTimers) {
        if (timer.id != 0 && (int32_t)(now - timer.due) >= 0) {
            timer.due = now + timer.period;
            ShellWindowProc(g_shellWindow, MSG_TIMER, (uint32_t)timer.id, 0);
        }
    }
}

void Shell_ResetTimers()
{
    for (ShellTimer &timer : g_shellTimers)
        timer.id = 0;
    g_lastPointer = 0;
}
