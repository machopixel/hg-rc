/*
 * The shell's own polygon front end to the Vulkan renderer. 1.2's
 * shell handed its 3D library's polygons to the RASTER plugin i76draw.dll, whose Render placed them inside
 * the 3D view's box of the menu picture from the library's screen sizes record; hgvk's Render (the game's) ignores that
 * record. This is a copy of hgvk.c's Render front end with i76draw's placement; the vertices go to the same Vulkan back
 * end (src/plugins/hgvk/vk.h), and ShellEngine_RenderRefresh still draws the batch into the picture.
 */
#ifndef HG_SHELL_SHELL_RENDER_H
#define HG_SHELL_SHELL_RENDER_H

/*
 * i76draw's Render (0x10003a70): a polygon of count 36-byte renderer vertices in mode (1.2's RASTER numbering, as
 * src/sim/render/render_modes.h), placed and clipped by the screen sizes record sizes (0x1025c7a0: +0x10 left, +0x14
 * top, +0x18 right, +0x1c bottom of the view's box in the picture); tex as hgvk's Render takes it. 0 when drawn or
 * dropped, 1 when its texture could not be read.
 */
int ShellRender_Polygon(int mode, const void *sizes, const void *verts, int count, const void *tex);

/*
 * 1.2's pixel and line writers 0x1017eb6c / 0x1017ed1d: a point (mode 0x14) or a line (mode 0x12, two corners), placed
 * and clipped by the drawing surface record screen (0x1025c7c0: image record, left, top, right, bottom).
 */
/* 1.2's texture description for the renderer: {width, height, pixels, palette, key, +0x14, +0x18 flag} */
struct RasterTexture {
    int32_t width;
    int32_t height;
    void *pixels;
    void *palette;
    int32_t key;
    int32_t unset14;
    int32_t flag;
};

void ShellRender_Pixels(int mode, const void *screen, const void *verts, int count);

/*
 * The run of 1.2's line drawer 0x1017ed1d: count renderer vertices at its pixels (in the picture, placed and clipped
 * by gfx.h Gfx_LineRun), drawn as points of corner 0's colour at the pixels' centres, in painter's order.
 */
void ShellRender_Run(const void *verts, int count);

#endif
