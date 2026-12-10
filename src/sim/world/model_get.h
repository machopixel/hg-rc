/*
 * Small functions around 0x1000716a..0x1000ede4: field accessors, table lookups and the release of an object
 * (Obj_Delete unlinks it with the link functions of world/cell_insert.h).
 */
#ifndef HG_SIM_UNSORTED_1000_W2L_H
#define HG_SIM_UNSORTED_1000_W2L_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* For a non-NULL obj: Cell_Remove(obj), then Cell_InsertExtra(obj). */
void __cdecl Obj_Remove(MdlPtr obj);
/*
 * owner = Model_Owner(obj); when non-zero Node_SetObject(owner, 0). Clears the dword 0x1017e678 when it is obj.
 * Then Obj_Remove(obj).
 */
void __cdecl Obj_Delete(MdlPtr obj);

#endif
