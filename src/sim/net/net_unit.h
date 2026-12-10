#ifndef HG_SIM_NET_NET_UNIT_H
#define HG_SIM_NET_NET_UNIT_H
#include <stdint.h>
#include "../misc/fns.h"
#include "../misc/fns_1004.h"
#include "../view/view.h"

/*
 * id[0] indexes the object pointers at 0x109e8b40, id[1] is the kind. Returns 1
 * unless kind is 2, [0x1015ec58] is non-zero and the key slot that
 * Net_PlayerOfObject(id[0]) selects does not hold 0xfa01; then the object decides:
 * 1 if its +0x160 is non-zero, else 1 only when Target_FlagsOf(id) is non-zero,
 * the byte its +0x168 points to is 0 and its +0x164 is 0.
 */
int __cdecl Net_UnitIsLocal(const unsigned char *id);

#endif
