#ifndef HG_SIM_MISC_ACTIONCALLS_H
#define HG_SIM_MISC_ACTIONCALLS_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/actioncalls.h"
#include "../routines.h"

/* An object's state routine `routine` (a number): routine(obj, action). */
void __cdecl Action_State(ActionStateRt routine, UnitPtr obj, uint32_t action);

/* An action entry's kind routine: routine(obj, key, sel). */
uint32_t __cdecl Action_Kind(ActionKindRt routine, UnitPtr obj, uint32_t key, uint32_t sel);

/* An action entry's routine: routine(obj, entry). */
int __cdecl Action_Entry(ActionEntryRt routine, UnitPtr obj, void *entry);

#endif
