/*
 * A two-variable reset (0x1009bd47).
 */
#ifndef HG_SIM_UNSORTED_1009_W9H_H
#define HG_SIM_UNSORTED_1009_W9H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- view/view_reset.c ---- */
/* [0x1015d104] = 0 and [0x1015d1c8] = 0. */
void __cdecl View_ResetMode(void);

#endif
