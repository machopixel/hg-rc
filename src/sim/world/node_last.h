/*
 * Two accessors around 0x100a9b00..0x100ab000.
 */
#ifndef HG_SIM_UNSORTED_100a_W2I_H
#define HG_SIM_UNSORTED_100a_W2I_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

char *__cdecl Node_NamePtr(NodePtr obj); /* the name at +0x90 */
/*
 * Follows the dword at +8 of each node starting with the one at +4 of `node`;
 * returns the last non-NULL node, or NULL when node[4] is 0.
 */
NodePtr __cdecl Node_LastChild(NodePtr node);

#endif
