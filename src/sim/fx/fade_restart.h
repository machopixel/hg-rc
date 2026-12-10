#ifndef HG_SIM_FX_FADE_RESTART_H
#define HG_SIM_FX_FADE_RESTART_H
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_ensure.h"

/* For a non-zero key: copies the 5 dwords at 0x1015dc48 over the first of the 0x80 entries (20 bytes at 0x109f09e0) whose dword +4 equals the key; then calls 0x10028fb0(key, value). */
void __cdecl Fade_Restart(NodePtr key, ObjectDoneRt done);

#endif
