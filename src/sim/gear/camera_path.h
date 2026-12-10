/*
 * Functions at 0x10044296 and 0x1004c965.
 */
#ifndef HG_SIM_UNSORTED_1004_W3O_H
#define HG_SIM_UNSORTED_1004_W3O_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * (int)( float(S) * m0 * m1 * m2 * m3 * m4 ) where S is the dword at 0x101116b2 + a * 0xaa
 * plus the dword at 0x10124eb8 + 0x98 * k for the five k = GearWord_Field0Plus18(b), GearWord_Field1Plus18(b),
 * GearWord_Field2Plus18(b), GearWord_Field3Plus1D(b), GearWord_Field4Plus20(b), and m is the float at 0x10124ebc + 0x98 * k
 * of the same five; every product is rounded to float.
 */
int __cdecl GearStat_Product(int a, int b);

#endif
