/*
 * The display and screen drivers by name. The original kept two tables of routine addresses current ([0x1015e688] the
 * display driver, [0x1015e68c] the screen driver) and called slot +0x10..+0x20 of them; each table is now a named
 * record of its data words (data/display.h) and these dispatchers call the routines of the current driver's kind by
 * name. Only the GDI and the renderer (plugin) drivers have routines left: DirectDraw and DispDib are not part of the
 * port (their kinds are never chosen: Display_SetMode is called with modes 5 and 6 only, and the fall-back chain
 * stops at 6); for them nothing is called.
 */
#ifndef HG_SIM_PLATFORM_DRIVERS_H
#define HG_SIM_PLATFORM_DRIVERS_H

#include <stdint.h>

#ifndef _WIN32
#ifndef __cdecl
#define __cdecl
#endif
#endif

/* the display driver (slots +0x10..+0x20 of the original's table) */
int __cdecl Display_Start(void);
int __cdecl Display_SetPalette(int start, int count, const uint8_t *rgb, int flag);
int __cdecl Display_SetPalette2D(const uint8_t *rgb);
int __cdecl Display_Fade(uint8_t *target, int steps);
int __cdecl Display_Ask(void);
/* the screen driver (slots +0x10..+0x20) */
struct GfxScreenImage;
int __cdecl Screen_Open(struct GfxScreenImage *out, int width, int height);
int __cdecl Screen_Close(void);
int __cdecl Screen_Present(void);
int __cdecl Screen_CopyRect(int x0, int y0, int x1, int y1);
int __cdecl Screen_Refresh(int x0, int y0, int x1, int y1);

/* the original's two lists of the drivers (0x1013a298: display drivers by index, 0x1013a2a8: screen drivers by kind) */
struct DisplayDriver;
struct ScreenDriver;
struct DisplayDriver *Display_OfIndex(uint32_t index);
struct ScreenDriver *Screen_OfKind(uint32_t kind);

/* The input drivers: the original kept three routine blocks (0x10143d68 keyboard, 0x10149cc0 mouse, 0x101426f0
   joystick) in the list [0x1013f150] and each open device's block in its driver word; those words now hold the
   driver's kind, and these call its routines by name (the joystick has none but the count). */
enum { INPUT_DRIVER_NONE = 0, INPUT_DRIVER_KEYBOARD = 1, INPUT_DRIVER_MOUSE = 2, INPUT_DRIVER_JOYSTICK = 3 };
uint32_t Input_DriverOf(int index);                          /* the list [0x1013f150]: 0 keyboard, 1 mouse, 2 joystick */
int __cdecl Input_DriverCount(uint32_t kind);                   /* +0x00 */
int __cdecl Input_DriverName(uint32_t kind, uint32_t index, uint8_t *device);   /* +0x04 */
int __cdecl Input_DriverOpen(uint32_t kind, uint8_t *device);   /* +0x08 */
int __cdecl Input_DriverClose(uint32_t kind, void *device);     /* +0x0c */
int __cdecl Input_DriverPoll(uint32_t kind, uint32_t state, uint32_t arg);              /* +0x10 */
int __cdecl Input_DriverRead(uint32_t kind, uint32_t state, int32_t *a, void *b);    /* +0x14 */
int __cdecl Input_DriverKey(uint32_t kind, int16_t *key);       /* +0x18 */
int __cdecl Input_DriverFlush(uint32_t kind);                   /* +0x1c */

#endif
