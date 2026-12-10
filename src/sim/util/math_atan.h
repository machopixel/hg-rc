#ifndef HG_SIM_UTIL_MATH_ATAN_H
#define HG_SIM_UTIL_MATH_ATAN_H
#include <stdint.h>
#include "../gear/obj_tree.h"
#include "../libm/hg_math.h"

/* The C library fread (0x100fe830) and fclose (0x100fd760) of the DLL. */
/* The node-tree walks (Obj_TreeCentre / Obj_TreeBoundsAlt): they fill three out
 * values (floats) for the node. */

/*
 * Table sine: the angle a (float) is reduced with the floats at g_mathTiny..g_mathHalf and looked up in the
 * float table at 0x103719a0 (index truncated with _ftol). |a| below [g_mathTiny] (or NaN) gives the float at
 * g_mathZero. Returned in st(0).
 */
float __cdecl Math_SinTable(float a);

/*
 * Table arctangent of (x, y) in the units of the constants at g_mathTiny..g_mathAtanSteps (45.0 for |x| == |y|),
 * looked up in the float table at g_atanTable; the special cases for a near-zero x or y return the floats at
 * g_math45, g_math180, g_mathZero, g_mathMinus90 and g_math90. Returned in st(0).
 */
float __cdecl Math_AtanTable(float x, float y);

#endif
