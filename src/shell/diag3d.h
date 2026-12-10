/*
 * The shell's 3D diagnostics (the port's). Off unless hgrc.cfg /
 * hgrc_extra.cfg has the word "shell3dlog"; then the gear views (view3d.cpp) write to debug.log, for some of their
 * frames, what each stage of drawing did: the camera and the model's place, how many models the library tested and
 * why it dropped them, how many polygons it kept, how many went to the renderer, whether the view's rectangle changed
 * in the picture, and whether something drew over it before the picture was shown.
 */
#ifndef HG_SHELL_DIAG3D_H
#define HG_SHELL_DIAG3D_H

#include <cstdint>

struct ShellRect;
struct ShellSurface;

int Diag3d_On();                                 /* the switch, read once */

/* the counts of one draw (reset by Diag3d_BeginDraw) */
void Diag3d_Tested(int result);                  /* a model offered to the view test: 0 in view, else its plane */
void Diag3d_Hidden();                            /* a model skipped as hidden (flag 0x1000) */
void Diag3d_RenderCall();                        /* one call into the renderer */
void Diag3d_Kept(int32_t polys);                 /* the polygons kept to be drawn */

/* a gear view's draw: begun (whether this one is logged), its line written, the picture checked after it */
int Diag3d_BeginDraw();
void Diag3d_Log(const char *fmt, ...);
uint32_t Diag3d_Sum(const ShellSurface *surface, const ShellRect *rect);
void Diag3d_EndDraw(const ShellSurface *surface, const ShellRect *rect, uint32_t before);

/* the picture about to be shown: a logged draw's rectangle compared with what it held right after the draw */
void Diag3d_BeforeShow(const ShellSurface *surface);

#endif
