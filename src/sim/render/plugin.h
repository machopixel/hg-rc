/*
 * The renderer's entry points by name. The original fetched them from the plugin library into
 * [0x109e3d24..0x109e3d60] and called through those words; the renderer (HGVK, src/plugins/hgvk) is built into
 * HG.EXE, so the game calls its entries by name. Nothing is loaded or chosen any more and g_renderDriver's entry
 * words are unused.
 */
#ifndef HG_SIM_RENDER_PLUGIN_H
#define HG_SIM_RENDER_PLUGIN_H

#ifndef _WIN32
#ifndef __cdecl
#define __cdecl
#endif
#endif

struct FirstDeviceParams;   /* first_device.h */
int __cdecl FirstDevice(struct FirstDeviceParams *params);
void __cdecl LastDevice(void);
int __cdecl SetState(unsigned code, unsigned value);
int __cdecl SetTexturePalette(int unused, const unsigned *palette);
int __cdecl Render(int mode, void *surf, void *verts, int count, void *tex);
int __cdecl RenderRefresh(void);
int __cdecl PreloadTexture(void *tex, int keyed);
int __cdecl RestoreDevice(void);
int __cdecl LostDeviceDisplay(void);
void *__cdecl LockDisplay(int *pitch);
void __cdecl UnlockDisplay(void);
void __cdecl RefreshDisplay(void);

/* the plugin's Render, through the sub-pixel positions when they are on */
int __cdecl Plugin_Render(int mode, void *surf, void *verts, int count, void *tex);

#endif
