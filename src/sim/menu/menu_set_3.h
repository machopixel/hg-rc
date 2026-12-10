/*
 * The text tables filled from the UI text pointers that Text_InitStrings (files/text_init.h) resolves.
 */
#ifndef HG_SIM_UNSORTED_1000_W9A_H
#define HG_SIM_UNSORTED_1000_W9A_H
#include "../sound/menu_set.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Copies 134 text pointers of the 0x101c4558..0x101c5150 block (the formation, order, status and
 * squad-channel texts, e.g. [0x101c5044] "Echelon Left", [0x101c4790] "Attack My Target",
 * [0x101c5150] "Status:", [0x101c4b98] "NO SQUAD MATE") into fixed dwords of the records at
 * 0x1012df80..0x1012ef10, and stores the addresses of the three text buffers 0x101c4a40,
 * 0x101c5180 and 0x101c4860 at 0x1012e51c, 0x1012e544 and 0x1012e56c. Called by Text_InitStrings.
 */
void __cdecl Menu_SetFormationTexts(void);

/*
 * The three functions below do the same with different numbers: when value < 8 (signed), Unit_FindBySlot(value) is not -1
 * and the record it names has a dword +0x28 that points to a block whose dword +0x4f0 is 2, then
 * dword [0x1012ff58 + 4 * value] = N and 0x10016117(value, M) runs. The second argument is not used.
 */
/* N = 2, M = 0xf. */
void __cdecl Menu_SetMode2(int value, int unused);

/* N = 3, M = 5. */
void __cdecl Menu_SetMode3(int value, int unused);

/* N = 6, M = 0xb. */
void __cdecl Menu_SetMode6(int value, int unused);

/*
 * mode 0 picks 1 when only slot 1 is usable (Unit_SlotUsable), 2 when only slot 2 is, and returns when neither is;
 * mode 1 and 2 return when their slot is not usable. Otherwise [0x1015d100] = mode and 0x100200d1(mode, 0) runs.
 */
void __cdecl Menu_SetSlotMode(int mode);

#endif
