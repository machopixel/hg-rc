/*
 * Functions of HGSIM.DLL in 0x1009xxxx.
 *
 * The screen layout: 0x1014c4c8 is a table of 6 pointers to "view" records
 * (one per mode 0..5, the current mode is the dword 0x1015d1ac). A view record
 * has a pointer to its rect at +0, a dword at +8 (an index), points at +0x58,
 * +0x60 and +0x68, a pointer to a child record at +0x14 (whose +4 points to a
 * table of rect pointers at +4, +8, +0xc), and four dwords at +0x7c..+0x88 that
 * are indices into the table at 0x1014bf08. Rects are as in view/view.h.
 */
#ifndef HG_SIM_UNSORTED_1009_W3T_H
#define HG_SIM_UNSORTED_1009_W3T_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif
