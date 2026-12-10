/*
 * Functions of HGSIM.DLL from 0x100903e0..0x1009e5ac: an object pool (0x57e-byte objects from 0x10217c20, free stack
 * of object numbers at 0x10216b80 with its top index in [0x10215ae8]), two constructors on it, and small setters that
 * call setters of other areas.
 */
#ifndef HG_SIM_W2G_1009_H
#define HG_SIM_W2G_1009_H
#include "../util/access.h"
#include "../weapon/fx_new.h"

#include <stdint.h>
#include "../routines.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Appends the object to the end of the doubly linked list (first [g_fxPool.first], last [g_fxPool.last]; previous at +0, next at +4). Does nothing for null. */
void __cdecl Fx_ListAppend(FxPtr obj);
/*
 * When the stack top [0x10215ae8] is >= 0 and ([0x1014b9b8] is set or `force`
 * is non-zero): appends the object whose number is on top (Fx_ListAppend),
 * pops it and returns it. Otherwise returns null.
 */
FxPtr __cdecl Fx_Take(int force);
/* o = Fx_Take(force); when o is not null: its update routine = a, draw routine = b, argument = c (FX_UPDATE / FX_DRAW /
   FX_ARG: 1.0 +0x556 / +0x55a / +0x57a, 1.2 +0x336 / +0x33a / +0x366). Returns o. */
FxPtr __cdecl Fx_New(FxUpdateRt a, FxDrawRt b, void *c, int force);
/* An effect record's update / draw routine by name (fx/fx_family.c). */
int __cdecl Fx_Update(FxUpdateRt routine, FxPtr rec);
int __cdecl Fx_Draw(FxDrawRt routine, FxPtr rec);
/* 1 when the argument is non-zero, else 0. */
int __cdecl Fx_IsSet(const void *value);
/*
 * Unless [g_fxCount] + 1 >= [g_fxPool.capacity]: o = Fx_New(0x10001433,
 * 0x10002e78, `arg`, 1) (two code addresses of the DLL) and, when o is not
 * null, sets o's word +0x10 = 1, +0x562 = param, +0x566 = 0, resets the
 * block o[0x552][0x8c] (floats +0x44, +0x48, +0x4c, +0x50 = 1.0, +0x38,
 * +0x3c, +0x40 = 0), counts up [g_fxCount], o[0x55e] = [0x1015dc78],
 * the word at o + 0x2a = 1 and o[0xc] = 0xd. The second argument is not used.
 */
void __cdecl Fx_NewSpark(void *arg, const void *unused, uint32_t param);
/* Same with the code addresses 0x10003049 and 0x10002077, o[0x566] = param2. */
void __cdecl Fx_NewSpark2(void *arg, const void *unused, uint32_t param, uint32_t param2);

/* Unless [g_fxCount] + 1 >= [g_fxPool.capacity]: makes an object with Fx_New(0x100027fc, 0x10001785, 0, 0) (the
 * two code addresses at the preferred base) at x, y, z moving with v: its node (+0x552)->+0x8c record gets the
 * length of v * [0x1012b994] (Vec_Length) at +0x50, x, y, z at +0x44 and 0 at +0x38..+0x40; +0x56e..+0x576 =
 * v / [0x1012b968]; the node is set up (Node_RelinkMovedTree, Node_SetLocalPosition(node, x, y, z), Node_Update), [g_fxCount]
 * counts it, +0x55e = [0x1015dc78], the ten 0x2a-byte points from +0x12 get word +0x18 = 1 and the positions
 * 2, 3, .. 11 times v / [0x1012b958] (added up in float), and +0xc = 1. */
void __cdecl Fx_NewSmoke(uint32_t x, uint32_t y, uint32_t z, float vx, float vy, float vz);

#endif
