/*
 * Small functions of HGSIM.DLL at 0x10074c3d and 0x100788ba.
 */
#ifndef HG_SIM_UNSORTED_1007_W5Z_H
#define HG_SIM_UNSORTED_1007_W5Z_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* When the signed word at obj+4 and the dword at obj+0x30 are not 0: sets obj+0xf8 from dword 0x109e89d8 and calls the original 0x1002c8cb(dword at obj+0xec, 0, 0, 0). */
void __cdecl HudObj_ReplayIf(HudPtr obj);

#endif
