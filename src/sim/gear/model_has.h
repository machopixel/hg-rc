#ifndef HG_SIM_GEAR_MODEL_HAS_H
#define HG_SIM_GEAR_MODEL_HAS_H
#include "../util/access.h"
#include <stdint.h>
#include "../fx/view_request.h"

struct NavPoint;
/*
 * 1 when bit 5 of the signed word at obj+0x24 is set and ((1 << (bit & 31)) |
 * the sign-extended word at obj+0x26) is not 0; otherwise 0.
 */
int __cdecl Model_HasBit(const struct NavPoint *obj, int bit);

#endif
