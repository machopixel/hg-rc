#ifndef HG_SIM_NET_NET_ON_10_H
#define HG_SIM_NET_NET_ON_10_H
#include <stdint.h>
#include "../view/camera_reset.h"

/*
 * p is an 8-byte record: byte +2, word +3 (the kind), word +5. A kind of 0 calls 0x10016632(byte); a kind of 7
 * calls 0x10016de7(byte, word); any other kind does nothing.
 */
void __cdecl Net_OnGroupOrder(const uint8_t *p);

/*
 * Nothing when [0x1017b8c8] == idx. Otherwise formats "'%s' %s" with the name at slot idx + 0x124 (pointer table
 * 0x109e8b40) and the string [0x101c49f8], passes the text to Hud_ShowMessage(text, [0x109b98c0], 0x712, 0x50), sets
 * [0x101655ac] to idx & 0xff and [0x1015ec74] to 1 when it was 0. 1.2 also took a first argument it never read (the
 * receive buffer); dropped.
 */
void __cdecl Net_OnSuccess(int idx);

#endif
