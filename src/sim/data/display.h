/* The display set-up's texts, named. */
#ifndef HG_SIM_DATA_DISPLAY_H
#define HG_SIM_DATA_DISPLAY_H

#include <stdint.h>

/* the display state: show-window flag, driver set-up arguments, the GDI picture marks, the pixel count */
extern uint32_t g_displayShowPending;  /* (was 0x1013a2c8) */
extern uint32_t g_cmdLineXMode;  /* (was 0x1017b3bc) */
extern uint32_t g_displayDcOpen;  /* (was 0x1017b3c0) */
extern uint32_t g_displayBitmap;  /* (was 0x1017b3c4) */
extern uint32_t g_screenPixels;  /* (was 0x109e3ce8) */

/* The screen's pixel format (Screen_SetFormat fills it: the four channel masks, then each mask's bit count and shift;
   Pixel_Split reads a pixel's channels through it) (was 0x109e3880..0x109e38af; 1.2 0x107edf60) */
typedef struct ScreenFormat {
    uint32_t mask[4];
    uint32_t bits[4];
    uint32_t shift[4];
} ScreenFormat;
extern ScreenFormat g_screenFormat;

/* The display drivers (was 0x1014a138, 0x10149e58, 0x1014af28, 0x1014b838: the kind, the mode, the window style,
   then the routines, called by kind in platform/drivers.c) and the current one (was [0x1015e688]). */
enum { DISPLAY_KIND_DDRAW = 0, DISPLAY_KIND_DISPDIB = 1, DISPLAY_KIND_GDI = 2, DISPLAY_KIND_PLUGIN = 3 };
typedef struct DisplayDriver {
    uint32_t kind;              /* DISPLAY_KIND_* */
    uint32_t mode;              /* 2 windowed (GDI), 1 the others */
    uint32_t style;             /* the window style */
} DisplayDriver;
/* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
// extern DisplayDriver g_displayDdraw;
// extern DisplayDriver g_displayDispDib;
extern DisplayDriver g_displayGdi;
extern DisplayDriver g_displayPlugin;
extern DisplayDriver * g_displayDriver;
/* The screen drivers (was 0x1014a160, 0x1014a188, 0x1014a1b0, 0x1014a1d8, 0x10149e80, 0x1014af50, 0x1014b860: the
   kind, its display driver, whether it can still be tried, a zero word, then the routines) and the current one
   (was [0x1015e68c]). */
enum { SCREEN_KIND_GDI = 5, SCREEN_KIND_PLUGIN = 6 };
typedef struct ScreenDriver {
    uint32_t kind;              /* 0..3 DirectDraw, 4 DispDib, SCREEN_KIND_GDI, SCREEN_KIND_PLUGIN */
    uint32_t display;           /* its display driver: Display_OfIndex */
    uint32_t available;         /* cleared when its mode cannot be set (Display_SetMode) */
    uint32_t word0c;
} ScreenDriver;
/* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
// extern ScreenDriver g_screenDdraw0;
// extern ScreenDriver g_screenDdraw1;
// extern ScreenDriver g_screenDdraw2;
// extern ScreenDriver g_screenDdraw3;
// extern ScreenDriver g_screenDispDib;
extern ScreenDriver g_screenGdi;
extern ScreenDriver g_screenPlugin;
extern ScreenDriver * g_screenDriver;
/* the screen driver ToggleFullScreen goes back to from the windowed one (never set) (was 0x1015e690) */
extern ScreenDriver * g_screenDriverSaved;

#endif
