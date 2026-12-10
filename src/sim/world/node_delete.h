/*
 * The function at 0x100b5b76.
 */
#ifndef HG_SIM_UNSORTED_100B_W5X_H
#define HG_SIM_UNSORTED_100B_W5X_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * With obj non-NULL runs 0x100aab03(obj, f) where f is the function at 0x100010f5 when Node_Object(obj)
 * (the dword at obj+0x8c) is non-zero, else NULL.
 */
void __cdecl Node_DeleteTree(NodePtr obj);

#endif
