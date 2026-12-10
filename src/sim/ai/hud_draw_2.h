/*
 * Functions of HGSIM.DLL at 0x100ca670 (target selection stepping) and 0x100cd70f (the mission list of the HUD).
 * Callees (original addresses): 0x100cada2 (who, index, flags) -> int; the height of a font
 * 0x100ecce0; the text drawers 0x100f2f01 / 0x100f1e10 / 0x100ecea6 (surface, x, y, font, text, out rectangle).
 */
#ifndef HG_SIM_UNSORTED_100C_W9G_H
#define HG_SIM_UNSORTED_100C_W9G_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef int(__cdecl *W9gPickFn)(int who, int index, uint32_t flags);
typedef int32_t(__cdecl *W9gHeightFn)(uint32_t font);
typedef void(__cdecl *W9gText6Fn)(uint32_t surface, int32_t x, int32_t y, uint32_t font, const char *text,
                                   void *out);

/* ---- ai/target_step_2.c ---- */
/*
 * Steps the selection of the entity `obj` by `delta`: the selection is its dword +0x118 when flags is 1 (set to
 * 0x100 when it was -1; the original then goes on with an unset local), else +0xf0; kind bits 0xf00 (0x100 /
 * 0x200 / 0x400: Nav_Check / 0x100cada2 / Target_CheckObject on (entity +4, index, flags)), index bits 0xff. With
 * delta 0 or the 0x1000 bit it restarts at 0x200 / 0 with delta 1. Each answer -2 moves to the next kind at 0, -1
 * to the previous kind at its last entry ([0x1015dc68], [0x1017e5a8], [0x1015dc64] - 1), 1 accepts, anything
 * else adds delta; at most [0x1015dc64] + [0x1015dc68] + [0x1017e5a8] + 3 tries. Accepted: kind | index to
 * +0x118 (kind 0x100) or +0xf0; not accepted with kind 0x100: bit 0x1000 of +0x118. Then, unless +0x118 has
 * bit 0x100, when the block's (+0x28) dword +0x50c is set, byte +0x46 of the record +0x54 = 1. The current
 * entity ([0x1017b8c8]) clears [0x1017e5b0] first.
 */
void __cdecl Target_StepSelection(UnitPtr obj, int32_t delta, uint32_t flags);

#endif
