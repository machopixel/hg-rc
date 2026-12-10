/*
 * Functions of HGSIM.DLL around 0x10098000..0x100a0000.
 */
#ifndef HG_SIM_UNSORTED_1009_W2H_H
#define HG_SIM_UNSORTED_1009_W2H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Copies eight dwords from the block at 0x101c4698..0x101c5124 to
 * 0x1014b9e8..0x1014bbfc: 0x101c47b0 to 0x1014bb94, 0x101c4750 to 0x1014bbac,
 * 0x101c4f64 to 0x1014bbc0, 0x101c4db8 to 0x1014bbd4, 0x101c510c to 0x1014bbe8,
 * 0x101c4fd8 to 0x1014bbfc, 0x101c5124 to 0x1014b9e8, 0x101c4698 to 0x1014b9ec.
 */
void __cdecl Menu_SetCombatTexts(void);

#endif
