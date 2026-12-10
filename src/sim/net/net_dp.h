/*
 * Functions of HGSIM.DLL around 0x10070000..0x10080000.
 *
 * Both functions forwarded to ANET's dpSend (bound by name into the dword at 0x1015eab4); they now call the
 * network helper HgNet_Send (src/net/hgnet.h).
 */
#ifndef HG_SIM_UNSORTED_1007_W3P_H
#define HG_SIM_UNSORTED_1007_W3P_H

#include <stdint.h>
#include "../../net/hgnet.h"


/*
 * HgNet_Send(session [0x1015ecd4], own key [0x1013acac], HGNET_ID_ALL, flag, buf, len) (1.2: dpSend); returns its
 * result. (1.2 pushed the key in a register that still held len's upper half; dpSend took only the 16-bit id.)
 */
int __cdecl Net_DpSend_1007e920(void *buf, int len, int flag);

/*
 * HgNet_Send(session, own key [0x1013acac], to, flag, buf, len) (1.2: dpSend); returns its result. (Same register
 * leftovers as above in 1.2, of buf and len; dropped.)
 */
int __cdecl Net_DpSend_1007e950(NetPlayerId to, void *buf, int len, int flag);

#endif
