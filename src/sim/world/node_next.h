/*
 * Functions of HGSIM.DLL in 0x100axxxx: reads of the first dword and of +8 of a structure.
 */
#ifndef HG_SIM_UNSORTED_100A_W2F_H
#define HG_SIM_UNSORTED_100A_W2F_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Returns the first dword of p. */
NodePtr __cdecl Node_Parent(NodePtr p);
/* Returns the dword at p+8. */
NodePtr __cdecl Node_Next(NodePtr p);

#endif
