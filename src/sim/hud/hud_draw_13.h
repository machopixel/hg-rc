/*
 * The radar pane title of HGSIM.DLL at 0x1009a137. Floating point: the pane centre is made as (float)int and
 * truncated back through Render_Ftol, bit-exact.
 *
 * Callees (original addresses): 0x100ba7d5 (name, key, 0) -> shape 0x100f0205 / 0x100e91dc (pane, shape, 0, x, y):
 * the text blit
 */
#ifndef HG_SIM_UNSORTED_1009_W9D_H
#define HG_SIM_UNSORTED_1009_W9D_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef void *(__cdecl *W9dRadarShapeFn)(void *name, void *key, int zero);
typedef int(__cdecl *W9dBlitFn)(void *pane, void *shape, uint32_t zero, uint32_t x, uint32_t y);


struct ViewLayout;
/* ---- hud/hud_draw_14.c ---- */
/*
 * Hud_MarkNavPoints(obj), then unless [0x1015d1ac] is 4: the first 8 characters of the text *(obj[0x70]) (the end
 * mark goes to [len + 1], len at most 7) make a shape through 0x100ba7d5 with the key [0x1014cec0]; when there
 * is one it is blitted at the centre of the pane obj[0] (((+0xc - +4 + 1) >> 1, (+0x10 - +8 + 1) >> 1) through
 * float), Name_Release(label, key) and Hud_MarkUnits(obj) follow. Always ends with Hud_MarkTarget(obj).
 */
void __cdecl Hud_DrawNavLabel(struct ViewLayout *obj);

#endif
