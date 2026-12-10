/*
 * Functions of HGSIM.DLL around 0x10008000..0x1000d000. Floating point is done as the original's x87 did it (see
 * util/util_defs.h).
 */
#ifndef HG_SIM_UNSORTED_1000_W3Q_H
#define HG_SIM_UNSORTED_1000_W3Q_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Calls fn(node) for every node of the list whose first node is the dword at list+8; the
 * next pointer of a node is its dword +8 (read before fn is called). Does nothing when
 * list is null.
 */
void __cdecl List_ForEach(const void *list, void(__cdecl *fn)(void *node));

#endif
