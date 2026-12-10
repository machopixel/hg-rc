/*
 * The display and screen drivers' routines called by name (drivers.h).
 */
#include "drivers.h"
#include "../data/display.h"
#include "../data/input.h"
#include "../input/input_key.h"
#include "../input/input_key_2.h"
#include "../input/input_setup_2.h"
#include "../input/keyboard_driver.h"
#include "../input/keyboard_driver_2.h"
#include "../input/keyboard_driver_3.h"
#include "../input/keyboard_flush.h"
#include "../input/mouse_driver.h"
#include "../input/mouse_driver_2.h"
#include "../input/mouse_driver_3.h"
#include "../menu/screen_stretch.h"
#include "../render/display_plugin.h"
#include "../render/palette_clear.h"
#include "../render/palette_fade_2.h"
#include "../render/palette_set_2.h"
#include "../win/gdi_set.h"
#include "../win/win_aux.h"
#include "../menu/screen_present.h"

/* the GDI drivers (display kind 2, screen kind 5) */
int __cdecl Gdi_SetupBitmap(struct GfxScreenImage *out, int width, int height);
int __cdecl Gdi_ReleaseBitmap(void);
int __cdecl Screen_PresentBitmap(void);
int __cdecl Gdi_BitBltRect(int a, int b, int c, int d);
int __cdecl Screen_Stretch(int x0, int y0, int x1, int y1);
int __cdecl Gdi_SetPaletteIf(int a, int b, const uint8_t *c, int d);
int __cdecl Palette_Set(const uint8_t *rgb);
int32_t __cdecl Palette_FadeTo(uint8_t *target, int32_t steps);
int __cdecl Screen_PublishBuffer(void);
/* the renderer's drivers (display kind 3, screen kind 6) */
int __cdecl Screen_SetVoodooFormat(void);
void __cdecl Palette_ClearSource(void);
int __cdecl PluginDisp_UnlockRefresh(void);
int __cdecl PluginDisp_Refresh_10087813(void);
int __cdecl PluginDisp_Refresh_100877f9(void);
void __cdecl Display_PluginStart(void);
int __cdecl Palette_SetRange(int start, int count, const uint8_t *rgb);
int __cdecl Palette_SetAll(const uint8_t *rgb);
int __cdecl Palette_SetDisplay(const uint8_t *rgb);
int __cdecl PluginDisp_Lock(void);

/* The routines return nothing in a few places (Display_PluginStart, Palette_ClearSource): their callers got the routine's
   leftover eax; here 0. */

int __cdecl Display_Start(void)
{
    switch (g_displayDriver->kind) {
    case DISPLAY_KIND_GDI:
        return Gdi_ReleaseBitmap();
    case DISPLAY_KIND_PLUGIN:
        Display_PluginStart();
        break;
    }
    return 0;
}

int __cdecl Display_SetPalette(int start, int count, const uint8_t *rgb, int flag)
{
    switch (g_displayDriver->kind) {
    case DISPLAY_KIND_GDI:
        return Gdi_SetPaletteIf(start, count, rgb, flag);
    case DISPLAY_KIND_PLUGIN:
        return Palette_SetRange(start, count, rgb);
    }
    return 0;
}

int __cdecl Display_SetPalette2D(const uint8_t *rgb)
{
    switch (g_displayDriver->kind) {
    case DISPLAY_KIND_GDI:
        return Palette_Set(rgb);
    case DISPLAY_KIND_PLUGIN:
        return Palette_SetAll(rgb);
    }
    return 0;
}

int __cdecl Display_Fade(uint8_t *target, int steps)
{
    switch (g_displayDriver->kind) {
    case DISPLAY_KIND_GDI:
        return (int)Palette_FadeTo(target, steps);
    case DISPLAY_KIND_PLUGIN:
        return Palette_SetDisplay(target);      /* reads the colours only */
    }
    return 0;
}

int __cdecl Display_Ask(void)
{
    switch (g_displayDriver->kind) {
    case DISPLAY_KIND_GDI:
        return Screen_PublishBuffer();
    case DISPLAY_KIND_PLUGIN:
        return PluginDisp_Lock();
    }
    return 0;
}

int __cdecl Screen_Open(struct GfxScreenImage *out, int width, int height)
{
    switch (g_screenDriver->kind) {
    case SCREEN_KIND_GDI:
        return Gdi_SetupBitmap(out, width, height);
    case SCREEN_KIND_PLUGIN:
        return Screen_SetVoodooFormat();
    }
    return 0;
}

int __cdecl Screen_Close(void)
{
    switch (g_screenDriver->kind) {
    case SCREEN_KIND_GDI:
        return Gdi_ReleaseBitmap();
    case SCREEN_KIND_PLUGIN:
        Palette_ClearSource();
        break;
    }
    return 0;
}

int __cdecl Screen_Present(void)
{
    switch (g_screenDriver->kind) {
    case SCREEN_KIND_GDI:
        return Screen_PresentBitmap();
    case SCREEN_KIND_PLUGIN:
        return PluginDisp_UnlockRefresh();
    }
    return 0;
}

int __cdecl Screen_CopyRect(int x0, int y0, int x1, int y1)
{
    switch (g_screenDriver->kind) {
    case SCREEN_KIND_GDI:
        return Gdi_BitBltRect(x0, y0, x1, y1);
    case SCREEN_KIND_PLUGIN:
        return PluginDisp_Refresh_10087813();
    }
    return 0;
}

int __cdecl Screen_Refresh(int x0, int y0, int x1, int y1)
{
    switch (g_screenDriver->kind) {
    case SCREEN_KIND_GDI:
        return Screen_Stretch(x0, y0, x1, y1);
    case SCREEN_KIND_PLUGIN:
        return PluginDisp_Refresh_100877f9();
    }
    return 0;
}

/* the original's two lists of the drivers (0x1013a298 by index, 0x1013a2a8 by kind), by name */
DisplayDriver *Display_OfIndex(uint32_t index)
{
    switch (index) {
    /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//     case 0:
//         return &g_displayDdraw;
//     case 1:
//         return &g_displayDispDib;
    case 2:
        return &g_displayGdi;
    case 3:
        return &g_displayPlugin;
    }
    return 0;
}

ScreenDriver *Screen_OfKind(uint32_t kind)
{
    switch (kind) {
    /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//     case 0:
//         return &g_screenDdraw0;
//     case 1:
//         return &g_screenDdraw1;
//     case 2:
//         return &g_screenDdraw2;
//     case 3:
//         return &g_screenDdraw3;
//     case 4:
//         return &g_screenDispDib;
    case SCREEN_KIND_GDI:
        return &g_screenGdi;
    case SCREEN_KIND_PLUGIN:
        return &g_screenPlugin;
    }
    return 0;
}

/* ---- the input drivers ---- */
int __cdecl Keyboard_DriverCount(void);
int __cdecl Input_SetupKeyboard(uint32_t unused, char *rec);
int __cdecl Keyboard_DriverOpen(void);
int __cdecl Keyboard_DriverClose(void);
int __cdecl Keyboard_DriverPoll(void);
int __cdecl Input_ModifierKeys(uint32_t a, int32_t *b, uint32_t *out);
int __cdecl Input_KeyRingPop(uint16_t *out);
int __cdecl Keyboard_Flush(void);
int __cdecl Mouse_DriverCount(void);
int __cdecl Input_SetupMouse(uint32_t unused, uint8_t *obj);
int __cdecl Mouse_DriverOpen(void);
int __cdecl Mouse_Release(void);
int __cdecl Mouse_Recentre(int unused, int axis);
int __cdecl Mouse_Read(int unused, int32_t *pos, uint32_t *buttons);
int __cdecl Mouse_DriverKey(void);
int __cdecl Mouse_DriverFlush(void);
uint32_t __cdecl Win_JoyGetNumDevs(void);

uint32_t Input_DriverOf(int index)
{
    switch (index) {
    case 0:
        return g_inputDriverKeyboard;
    case 1:
        return g_inputDriverMouse;
    case 2:
        return g_inputDriverJoystick;
    }
    return 0;
}

int __cdecl Input_DriverCount(uint32_t kind)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Keyboard_DriverCount();
    case INPUT_DRIVER_MOUSE:
        return Mouse_DriverCount();
    case INPUT_DRIVER_JOYSTICK:
        return (int)Win_JoyGetNumDevs();
    }
    return 0;
}

int __cdecl Input_DriverName(uint32_t kind, uint32_t index, uint8_t *device)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Input_SetupKeyboard(index, (char *)device);
    case INPUT_DRIVER_MOUSE:
        return Input_SetupMouse(index, device);
    }
    return 0;
}

int __cdecl Input_DriverOpen(uint32_t kind, uint8_t *device)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Keyboard_DriverOpen();          /* reads no argument */
    case INPUT_DRIVER_MOUSE:
        return Mouse_DriverOpen();
    }
    (void)device;
    return 0;
}

int __cdecl Input_DriverClose(uint32_t kind, void *device)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Keyboard_DriverClose();
    case INPUT_DRIVER_MOUSE:
        return Mouse_Release();
    }
    (void)device;
    return 0;
}

int __cdecl Input_DriverPoll(uint32_t kind, uint32_t state, uint32_t arg)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Keyboard_DriverPoll();
    case INPUT_DRIVER_MOUSE:
        return Mouse_Recentre((int)state, (int)arg);
    }
    return 0;
}

int __cdecl Input_DriverRead(uint32_t kind, uint32_t state, int32_t *a, void *b)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Input_ModifierKeys(state, a, (uint32_t *)b);
    case INPUT_DRIVER_MOUSE:
        return Mouse_Read((int)state, a, (uint32_t *)b);
    }
    return 0;
}

int __cdecl Input_DriverKey(uint32_t kind, int16_t *key)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Input_KeyRingPop((uint16_t *)key);
    case INPUT_DRIVER_MOUSE:
        return Mouse_DriverKey();
    }
    return 0;
}

int __cdecl Input_DriverFlush(uint32_t kind)
{
    switch (kind) {
    case INPUT_DRIVER_KEYBOARD:
        return Keyboard_Flush();
    case INPUT_DRIVER_MOUSE:
        return Mouse_DriverFlush();
    }
    return 0;
}
