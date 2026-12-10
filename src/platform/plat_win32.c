/*
 * The Windows backend of the platform layer (plat.h): what is left of the window procedure's plumbing (the launcher
 * makes the game window the Windows way), the pointer and the clock the window messages are compared with. The
 * screen services are SDL3's (plat_window.c), which wraps that same window.
 */
#include <windows.h>
#include <mmsystem.h>

#include <SDL3/SDL.h>

#include "plat.h"

const char *Plat_CommandLine(void)
{
    return GetCommandLineA();
}

void *Plat_LoadedLibrary(const char *name)
{
    return (void *)GetModuleHandleA(name);
}

void Plat_UnloadLibrary(void *library)
{
    while (library != NULL && FreeLibrary((HMODULE)library))
        ;
}

uint32_t Plat_TimeZone(void *info)
{
    return (uint32_t)GetTimeZoneInformation((TIME_ZONE_INFORMATION *)info);
}

void Plat_WindowPainted(void *window)
{
    ValidateRect((HWND)window, NULL);
}

intptr_t Plat_WindowDefault(void *window, uint32_t message, uintptr_t wParam, intptr_t lParam)
{
    return (intptr_t)DefWindowProcA((HWND)window, message, (WPARAM)wParam, (LPARAM)lParam);
}

uint32_t Plat_EventTime(void)
{
    return (uint32_t)GetMessageTime();
}

void Plat_RequestQuit(void)
{
    PostQuitMessage(0);
}

/* Plat_WindowShow and the other screen services: plat_window.c (SDL3). */

/*
 * The pointer as the game had it: Windows' display count (ShowCursor), which hides it over the window whatever has
 * the focus. SDL3's own hiding (SDL_HideCursor) holds only while SDL sees the mouse in the window, and the game drops
 * the mouse messages while the pointer is hidden, so after Alt+Tab Windows showed the window class's arrow again.
 */
void Plat_CursorVisible(int visible)
{
    /* up to 0 to show, below 0 to hide */
    if (visible) {
        while (ShowCursor(TRUE) < 0) {
        }
    } else {
        while (ShowCursor(FALSE) >= 0) {
        }
    }
}

int Plat_CursorShown(void)
{
    int count = ShowCursor(TRUE);

    ShowCursor(FALSE);
    return count > 0;       /* the count was 0 or more before */
}

int32_t Plat_WindowSend(void *window, uint32_t message, uint32_t wParam, uint32_t lParam)
{
    return (int32_t)SendMessageA((HWND)window, message, (WPARAM)wParam, (LPARAM)(int32_t)lParam);
}

int Plat_DropEvent(void)
{
    MSG msg;

    return PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE) != 0;
}

int Plat_PeekMessage(PlatMessage *msg, uint32_t first, uint32_t last)
{
    MSG *m = (MSG *)msg->os;    /* sizeof(MSG) <= 48 */

    if (!PeekMessageA(m, NULL, first, last, PM_REMOVE))
        return 0;
    msg->window = m->hwnd;
    msg->message = m->message;
    return 1;
}

/* When SDL3 wraps the window, its window procedure also queues SDL events for the messages dispatched; the shell
 * reads none, so SDL's queue is flushed when SDL video is up, as display_sdl3.c's Present does. */
void Plat_DispatchMessage(PlatMessage *msg)
{
    MSG *m = (MSG *)msg->os;

    TranslateMessage(m);
    DispatchMessageA(m);
    if (SDL_WasInit(SDL_INIT_VIDEO))
        SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
}

void Plat_KeyboardState(uint8_t *keys)
{
    GetKeyboardState(keys);
}

uint32_t Plat_MouseState(void *window, int32_t *x, int32_t *y)
{
    POINT p;
    uint32_t buttons = 0;

    if (GetCursorPos(&p)) {
        ScreenToClient((HWND)window, &p);
        *x = p.x;
        *y = p.y;
    }
    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
        buttons |= PLAT_MOUSE_LEFT;
    if (GetAsyncKeyState(VK_RBUTTON) & 0x8000)
        buttons |= PLAT_MOUSE_RIGHT;
    if (GetAsyncKeyState(VK_MBUTTON) & 0x8000)
        buttons |= PLAT_MOUSE_MIDDLE;
    return buttons;
}

void Plat_CursorImage(void *window, const uint8_t *andMask, const uint8_t *xorMask, int width, int height,
                      int hotX, int hotY)
{
    static HCURSOR cursor;

    if (cursor == NULL)
        cursor = CreateCursor(GetModuleHandleA(NULL), hotX, hotY, width, height, andMask, xorMask);
    if (cursor == NULL)
        return;
    SetClassLongPtrA((HWND)window, GCLP_HCURSOR, (LONG_PTR)cursor);
    SetCursor(cursor);
}

uint32_t Plat_TimeMs(void)
{
    return (uint32_t)timeGetTime();
}

/* Plat_IniInt / Plat_IniString: plat_ini.c (our own reader, every system). Files: plat_file.c. The coarse clock,
   debug text, folders and libraries: plat_system.c (SDL3); the keys: input_sdl3.c (round P1 / P2). */
