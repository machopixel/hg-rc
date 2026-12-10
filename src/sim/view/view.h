/*
 * Functions of HGSIM.DLL around the view: the display size the game draws into, rectangle and point maths in 16.16
 * fixed point against that size, 3x4 matrices, and the small object lists the view code walks.
 *
 * The display size: when the display is set up the DLL stores the screen
 * width - 1 at 0x109e3e14 and the height - 1 at 0x109e3de0 (written from
 * 0x1017b918 / 0x1017b91c next to the display surface description). The
 * rectangle functions below scale by those two values.
 *
 * A "rect" is five dwords (ScreenRect, screen_types.h): field 0 is not touched by any function here, then
 * x0, y0, x1, y1 at offsets 4, 8, 0xC, 0x10 (left, top, right, bottom); a point two (ScreenPoint, x and y). Coordinates are 16.16 fixed point
 * (one = 0x10000), the products round to nearest.
 */
#ifndef HG_SIM_VIEW_H
#define HG_SIM_VIEW_H
#include "../util/access.h"
#include "../world/camera_load.h"

#include <stdint.h>

#include "screen_types.h"
#include "../util/list_insert.h"
#include "../util/rect_scale_5.h"
#include "../world/world_all.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- viewrect.c ---- */
/* out = rect with x0/x1 scaled by the display width - 1 and y0/y1 by the height - 1. Returns out. */
ScreenRect *__cdecl View_ScaleRect(void *unused, const ScreenRect *rect, ScreenRect *out);
/* out.x = point.x * (width - 1), out.y = point.y * (height - 1). Returns out. */
ScreenPoint *__cdecl View_ScalePoint(void *unused, const ScreenPoint *point, ScreenPoint *out);
/* out = the rect moved to the middle of the display (its size is kept). Returns out. */
ScreenRect *__cdecl View_CenterRect(void *unused, const ScreenRect *rect, ScreenRect *out);

/* ---- matrix.c ---- */
/* Copies the 3x3 part of a 3x4 float matrix transposed. */
void __cdecl Mat3_Transpose(const uint32_t *src, uint32_t *dst);
/* Unlinks a node and clears its two links. */
void __cdecl ObjList_Unlink(MdlPtr node);
/* 3x3 identity with a zero fourth row (12 floats). */
void __cdecl Mat3x4_SetIdentity(uint32_t *m);

#endif
