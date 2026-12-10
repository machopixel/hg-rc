/* The table maths' constants and the arctangent table, named (were HGSIM.DLL data). */
#ifndef HG_SIM_DATA_MATH_H
#define HG_SIM_DATA_MATH_H


#include <stdint.h>

/* The constants of the table sine / arctangent and the vector maths (were .rdata 0x1012b870..0x1012b8ab). */
extern const float g_mathTiny;  /* 1e-7: below it a value counts as 0 (was 0x1012b870) */

/* The arctangent in degrees of i / 512 for i = 0..0x200 (float bits; Trig_InitTables fills it, the last one 45.0)
   (was 0x103721c0..0x103729c3) */
extern float g_atanTable[0x201];

#endif
