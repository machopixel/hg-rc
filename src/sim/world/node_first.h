#ifndef HG_SIM_WORLD_NODE_FIRST_H
#define HG_SIM_WORLD_NODE_FIRST_H
#include "../util/access.h"
#include <stdint.h>
#include "../files/draw_alloc.h"
#include "../routines.h"

/* The dword at p+4. */
NodePtr __cdecl Node_FirstChild(NodePtr p);

#endif
