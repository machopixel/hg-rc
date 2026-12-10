/*
 * Glue between the sim and the renderer. The original stored the renderer plugin's
 * exports as function pointers in a table in the DLL's data
 * (0x109e3d24..0x109e3d64, one dword each); the C code calls them
 * through that table like the original. Slots used here:
 *   0x109e3d24 SetLumaTable      0x109e3d48 LockDisplay (out: dword, returns pointer)
 *   0x109e3d4c UnlockDisplay     0x109e3d50 RefreshDisplay
 *   0x109e3d54 PreloadTexture(texture **, key)
 * (names of the exports: docs/renderer/plugin-api.md).
 */
#ifndef HG_SIM_RENDER_W2M_H
#define HG_SIM_RENDER_W2M_H

#include <stddef.h>
#include <stdint.h>

#include "../hud/cache_load.h"
#include "../files/cache_load.h"

/* A slot of the plugin table read as a function of the given type. */
/* The cache loader (thunk 0x10003413): (file name, value of a global, 0) -> data or NULL. */
#define RENDER_LOAD(name, arg2) Cache_Load((char *)((name)), (char *)((arg2)), (uint32_t *)(0))

/* Texture description handed to PreloadTexture: size, 8-bit pixels, 256-entry palette, key index. */
typedef struct RenderTexture {
    int32_t width;
    int32_t height;
    void *pixels;
    void *palette;
    int32_t key;
} RenderTexture;

/*
 * Offers the textures of the table at 0x10ac1b00 (0x200 records of 14 bytes,
 * word 0 = texture-name group, word 8 bit 0 = in use) to PreloadTexture. Two
 * passes: names not starting with "WX" first, then those starting with "WX";
 * only textures whose width equals a size that halves after every group of
 * records (0x100, 0x80, ..) are offered, the size is not reset between passes.
 */
void __cdecl Render_PreloadTextures(void);

/*
 * Loads the files named at 0x1017d0d0 and 0x1017d0b0 (once, handles kept in
 * [0x1017d0fc] and [0x1017d100]; file = word width, word height, pixels) and
 * calls PreloadTexture for each file that is loaded.
 */
void __cdecl Render_PreloadFileTextures(void);

/*
 * Methods of the plugin-owned ("class 3") display driver, table 0x1014b838.
 * The 16-bit pixels are reached through LockDisplay; [g_displayLocked] says the
 * display is locked.
 */
/* Unlocks the display if it is locked, then refreshes it; returns 0. */
int __cdecl PluginDisp_UnlockRefresh(void);
/* Methods that only refresh the display; return 0. */
int __cdecl PluginDisp_Refresh_100877f9(void);
int __cdecl PluginDisp_Refresh_10087813(void);
/*
 * Marks the display locked, locks it and stores the pixel pointer in the first
 * dword and (LockDisplay's out value - 1) in the second dword of the record
 * that [0x1015e698] points to; returns 0.
 */
int __cdecl PluginDisp_Lock(void);

#endif
