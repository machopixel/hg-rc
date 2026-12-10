/*
 * Leaf functions of HGSIM.DLL around 0x10010000..0x10020000.
 */
#ifndef HG_SIM_UNSORTED_1001_W2J_H
#define HG_SIM_UNSORTED_1001_W2J_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Fixes up a mode: probes Unit_SlotUsable(1) and Unit_SlotUsable(2). A mode of 0
 * becomes 1 when only probe 1 passes, 2 when only probe 2 passes and stays 0
 * when both do; -1 when neither does. A mode of 1 (2) gives -1 when probe 1
 * (2) fails. Any other mode is returned as it is.
 */
int __cdecl Debug_FixUnitMode(int mode);

#endif
