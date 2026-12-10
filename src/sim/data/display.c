/* The display set-up's texts. */
#include "display.h"

/* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
// DisplayDriver g_displayDdraw = {DISPLAY_KIND_DDRAW, 1, 0x80000000u};
// DisplayDriver g_displayDispDib = {DISPLAY_KIND_DISPDIB, 1, 0x80000000u};
// ScreenDriver g_screenDdraw0 = {0, 0, 1, 0};
// ScreenDriver g_screenDdraw1 = {1, 0, 1, 0};
// ScreenDriver g_screenDdraw2 = {2, 0, 1, 0};
// ScreenDriver g_screenDdraw3 = {3, 0, 1, 0};
// ScreenDriver g_screenDispDib = {4, 1, 1, 0};
ScreenDriver g_screenGdi = {SCREEN_KIND_GDI, 2, 1, 0};
ScreenDriver g_screenPlugin = {SCREEN_KIND_PLUGIN, 3, 1, 0};
uint32_t g_displayShowPending = 0x1;
DisplayDriver g_displayGdi = {DISPLAY_KIND_GDI, 2, 0xca0000u};
DisplayDriver g_displayPlugin = {DISPLAY_KIND_PLUGIN, 1, 0x80000000u};
DisplayDriver * g_displayDriver = {0};
ScreenDriver * g_screenDriver = {0};
ScreenDriver * g_screenDriverSaved = {0};
uint32_t g_cmdLineXMode = 0;
uint32_t g_displayDcOpen = 0;
uint32_t g_displayBitmap = 0;
ScreenFormat g_screenFormat = {0};
uint32_t g_screenPixels = 0;
