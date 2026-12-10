/*
 * Functions of HGSIM.DLL at 0x100d2669..0x100daa08.
 *
 * The x87 arithmetic of the originals runs with 53-bit precision (control word 0x27f); it is done here in double
 * with every float store kept where the original rounds, so the results are the same bit for bit.
 *
 * Callees (original addresses):
 *   0x100ba7d5 (name, extension, out) -> resource      0x100bb2b0 is Name_Release
 *   0x100f01ea (index) -> value                         0x10062386 ()
 *   0x100eda16 (record, record, step, value) -> value   0x100eb070 (record, value)
 *   0x100e85cb (pane, x, y) -> colour index             0x100e86a1 / 0x100ef727 (pane, x0, y0, x1, y1, 0, colour)
 *   0x100d965e (x, y, z, vx, vy, vz, owner)             0x100b9203 (name, extension)
 * 0x100e4579 / 0x100e4622 / 0x100e45e7 / 0x100e469b   the timers
 * and through pointers: the routines at [0x1015e688] + 0x14 / 0x18 / 0x1c and [0x1015e68c] + 0x18, the
 * renderer plugin slot 0x109e3d44.
 */
#ifndef HG_SIM_UNSORTED_100D_W8Z_H
#define HG_SIM_UNSORTED_100D_W8Z_H

#include "../util/access.h"
#include <stdint.h>
#include "../files/crt_f.h"
#include "../crt/hg_winheap.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

typedef uint32_t(__cdecl *W8zResource3Fn)(const char *name, const char *ext, void *out);
typedef uint32_t(__cdecl *W8zIndexFn)(uint32_t index);
typedef void(__cdecl *W8zVoidFn)(void);
typedef uint32_t(__cdecl *W8zStepFn)(void *a, void *b, int32_t step, uint32_t value);
typedef void(__cdecl *W8zFinishFn)(void *a, uint32_t value);
typedef int(__cdecl *W8zPixelFn)(void *pane, int32_t x, int32_t y);
typedef int(__cdecl *W8zLineFn)(void *pane, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int mode, uint32_t colour);
typedef void(__cdecl *W8zSpawnFn)(float x, float y, float z, float vx, float vy, float vz, void *owner);
typedef int(__cdecl *W8zNamePairFn)(const char *name, const char *ext);
typedef int(__cdecl *W8zTimerAllocFn)(unsigned which);
typedef int(__cdecl *W8zTimerFn)(unsigned timer);
typedef void(__cdecl *W8zTimerVoidFn)(unsigned timer);
typedef void(__cdecl *W8zDrv4Fn)(uint32_t a, uint32_t b, void *data, uint32_t d);
typedef void(__cdecl *W8zDrv1Fn)(void *data);
typedef void(__cdecl *W8zDrv2Fn)(void *data, uint32_t b);
typedef void(__cdecl *W8zSlotFn)(uint32_t a, void *table);
/*
 * For the two points at obj+0x12 and obj+0x3c (three floats each) moved by the position of the object
 * [obj+0x552]: when the point is on screen, draws a line from it along the vector obj+0x56e / [0x1012bd6c] with a
 * colour next to the one 0x100e85cb finds under it (through 0x100ef727). 0 for no object, else 1.
 */
int __cdecl Fx_DrawLine(FxPtr obj);
/* The same for the first point only, vector and colour table from the record [obj+0x57a] (colour by depth). */
int __cdecl Fx_DrawPoint(FxPtr obj);
/*
 * For the nine emitters at 0x10180a00 (0x80c bytes each, in use when +0 is not 0): adds [0x1015dc80] times the
 * rate +0xf8 to the fraction +0xf4 and spawns its whole part (Fx_NewMuzzleFlash for [0x1015245c] = 1, 0x100d965e for 2)
 * at +0xc..+0x14 plus the camera [0x1014cae0] plus a random spread of +0xe4..+0xec.
 */
void __cdecl Emitter_TickAll(void);

#endif
