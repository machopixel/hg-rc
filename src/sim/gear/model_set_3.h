#ifndef HG_SIM_GEAR_MODEL_SET_3_H
#define HG_SIM_GEAR_MODEL_SET_3_H
#include "../util/access.h"
#include <stdint.h>
#include "../util/util.h"

/* ---- record fields (util/field.c) ---- */

void __cdecl Model_SetBlock(MdlPtr obj, struct MeshBlock *value);

/* obj+0x30 = value */
void __cdecl Model_SetFlags2(MdlPtr obj, unsigned short v);

/* if obj: ushort obj+2 = v */
NodePtr __cdecl Model_Owner(MdlPtr obj);

/* return obj+0x28 */
void __cdecl Model_SetOwner(MdlPtr obj, NodePtr value);

#endif
