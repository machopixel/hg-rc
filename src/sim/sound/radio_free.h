#ifndef HG_SIM_SOUND_RADIO_FREE_H
#define HG_SIM_SOUND_RADIO_FREE_H
#include <stdint.h>
#include "../ai/image_free.h"
#include "../libm/hg_math.h"

/* Clears the dwords at +0 and +0x67, frees +0x24 and +0x28; returns the old dword at +0x67. */
struct RadioRequest;
struct RadioRequest *__cdecl Radio_FreeEntry(struct RadioRequest *obj);

#endif
