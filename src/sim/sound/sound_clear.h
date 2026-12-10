#ifndef HG_SIM_SOUND_SOUND_CLEAR_H
#define HG_SIM_SOUND_SOUND_CLEAR_H
#include <stdint.h>
#include "../ai/fns.h"
#include "../gear/model_set.h"

/* [0x10a38de0] = 0 and clears the dword at +0 and the byte at +4 of the 256 entries (0x14 bytes each) of the table at 0x10a39200. */
void __cdecl Sound_ClearNames(void);

/* Address of the byte at +4 of entry `index` of the table at 0x10a39200 (entries are 0x14 bytes). */
uint8_t *__cdecl Sound_NameText(int index);

#endif
