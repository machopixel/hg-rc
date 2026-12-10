/*
 * Functions in 0x10010b92..0x1001fee5.
 */
#ifndef HG_SIM_UNSORTED_1001_W6D_H
#define HG_SIM_UNSORTED_1001_W6D_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library fabs of the DLL (0x100fcb70), on a double. */
#define W6D_FABS hg_fabs

/*
 * Transforms the points (0, 0, -1000) and (0, 0, -1300) with the matrix Node_WorldMatrix(obj[0x48]) and calls
 * 0x10095e0a(first point, second point - first point).
 */
void __cdecl Unit_AimRay(UnitPtr obj);
/*
 * For the record PTRTAB(key & 0xff) without bit 0x10 in its word +0x1c the answer is 1, with it 0, when flag is 0
 * or the word obj[0x1da] >= [0x1015dc78]. Otherwise the answer is 1, except when value > the float obj[0xd4],
 * key has bit 0x200, the record has bit 0x10 and 0x1000a6f0(obj, 1) is 0: then 0 and the word [0x10a38a74] counts
 * up; and obj[0x1da] becomes [0x1015dc78] + 0x21f.
 */
/*
 * Four calls Nav_Add(obj[4], ...) with the point of the target selected by the word obj[0x1a8] moved by
 * -r and +r along x and along z, r being Unit_KeyRange of that word (or the dword obj[0x1d2] for group 0x400,
 * the larger of it and the sum of the floats +0x53c of both objects + 3000 for group 0x200), then
 * Unit_SetTargetStep(obj, 0x100). Nothing for other groups.
 */
void __cdecl Nav_AddAround(UnitPtr obj);
/*
 * Unless the record PTRTAB(index) already has word +0x1a8 == flags | 0x200 and word +0x1a6 == 3, prints a line
 * (format 0x10131364 with [0x1015dc78], record[8], index, flags) with Debug_FileText; then sets +0x1aa to
 * flags | 0x200 and +0x1a6 to 3. Nothing for a record other than the current one ([0x1017b8c8]) when
 * [0x1015ecd0] is 0, or when its dword +0x14 is 3 and its +0xc is the current one.
 */
void __cdecl Unit_SetFlagsNamed(int index, uint32_t flags);

#endif
