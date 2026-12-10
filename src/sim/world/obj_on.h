#ifndef HG_SIM_WORLD_OBJ_ON_H
#define HG_SIM_WORLD_OBJ_ON_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/ai_set.h"
#include "../libm/hg_math.h"

/* With Obj_HasContactPoint(obj) non-zero and the float at g_collide.push[1] at least 0.766f (g_state0Point766) returns 1, else whether the high nibble of the byte at obj+2 is 5. */
int __cdecl Obj_OnSteepGround(MdlPtr obj);

#endif
