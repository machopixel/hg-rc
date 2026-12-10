/*
 * The shell's 3D engine (1.2: started by ShellMain through 0x10178e55, stopped through 0x10178f9b; the squad
 * briefing's gear, the gear editor and the briefing figures draw with it). 1.2's shell had its own statically linked
 * copy of the sim's 3D library (HGSHELL 0x10035bc3 .. 0x1005c500); the port has it too (lib3d.h). Its polygons go to
 * the Vulkan renderer, which draws them into the menu picture at the moment
 * 1.2 drew them (ShellEngine_RenderRefresh).
 */
#ifndef HG_SHELL_ENGINE_H
#define HG_SHELL_ENGINE_H

#include <cstdint>

struct ShellRect;
struct ShellSurface;

int ShellEngine_Start();    // 0x10178e55: nonzero when the engine started
void ShellEngine_Stop();    // 0x10178f9b

/* the library's records 1.2 handed the 3D views (its globals): the copy's (lib3d.h) */
void *ShellEngine_Camera();         // [0x102045e0]: the current camera (the main camera 0x10204500)
void *ShellEngine_ScreenRect();     // 0x1025c7c0: the drawing surface record
void *ShellEngine_RenderOptions();  // 0x102045e8: the render options
void *ShellEngine_ScreenSizes();    // 0x1025c7a0: the screen's sizes

/*
 * The port's: the screen's colours (the 32-bit menu surface's colour table) as the library's palette (0x1025d420),
 * which its polygon routine turns colour indices and texels into; 1.2's software renderer wrote the indices into the
 * 8-bit menu picture, shown through the same screen palette. Called before a 3D view's polygons are drawn.
 */
void ShellEngine_SetPalette(const uint32_t *colours);

/*
 * The 3D driver's frame end ([0x1027b654], the RASTER plugin's RenderRefresh) at a 3D view: the polygons drawn
 * since the last one are put into the menu surface inside rect (x1, y1 included) over what is there, as 1.2's
 * software renderer had drawn them straight into it; then the renderer's RenderRefresh.
 */
void ShellEngine_RenderRefresh(ShellSurface *surface, const ShellRect *rect);

#endif
