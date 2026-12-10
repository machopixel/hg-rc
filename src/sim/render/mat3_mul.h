/*
 * Functions of HGSIM.DLL around 0x10052000..0x10060000. Floating point is done as the original's x87 did it (see
 * util/util_defs.h).
 */
#ifndef HG_SIM_UNSORTED_1005_W3Q_H
#define HG_SIM_UNSORTED_1005_W3Q_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Returns [0x10185bf4] - Render_Ftol(-((x - [0x10185bd4]) * f(p+0x58) / [0x10185be4] + f(p+0x70)) *
 * [0x10185be8] / f(p+0x64)), the dword at 0x10185bd4 being an integer and the rest floats.
 */
int __cdecl Render_RowForX(int x, const void *p);

#endif
