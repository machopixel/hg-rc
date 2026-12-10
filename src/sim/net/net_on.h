/*
 * Game functions of HGSIM.DLL around 0x10040000..0x1004ffff left "not attempted".
 */
#ifndef HG_SIM_UNSORTED_1004_W20_H
#define HG_SIM_UNSORTED_1004_W20_H

#include "../util/access.h"
#include "../data/hud.h"
#include "../gear/net_on.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The network "RG" (regeneration) message msg (byte +2: the unit id, +8 for a regenerated one). With [0x1015ecd0] == 1
 * (the host): a message about the own unit is ignored; for a kind-3 unit whose owner (+0xc) is a valid unit the id
 * becomes that owner, without one the unit's +0x164 is cleared and it is removed (Net_SendClaim); then a unit with
 * regenerations left ([+0x168] byte) uses one (id + 8 in the message, +0x164 = 1), and the 3 bytes are sent on
 * (Net_DpSend_1007e950 to the id's player, [0x1015d004] +0x16 words, at Net_PlayerOfObject's index). Otherwise, for the own
 * unit (id or id + 8) while [0x1015f200] is set: a regenerated one (id >= 8) restarts the own unit (Sky_SetNight,
 * Gear_Respawn, Camera_SetMode, the flags 0x1015fdba / fdbd / fdd0 and the state words cleared), else "Out of
 * regenerations" (Hud_ShowMessage) with [0x1015f208] / [0x1015ef10] set and the regenerations cleared with
 * [0x1017b8c4] +0xa; another unit below 8 loses its regenerations and +0x164; a regenerated kind-3 unit is
 * restarted (Gear_Respawn, Unit_SetupAfterLoad, its node reset, the flags 0x4800 of +0x1c cleared), "'%s' resurrected." is
 * shown and Net_SendClaim removes the old one.
 *
 * Deviation: in the two own-unit branches the original clears +0x164 of its gear pointer
 * [ebp-4] before ever setting it (a stale stack value left by the network dispatch); the C stores nothing there.
 * 1.2's rewritten version (0x1003474e) is the build's; the text above is 1.0's.
 */
void __cdecl Net_OnRegenerate(uint8_t *msg, int who);     /* 1.2: the sender too */

/*
 * Copies a packed record into obj: word obj+0x198 = src word +8, dwords
 * obj+0x180/0x184 = src dwords +0/+4, word obj+0x1a0 = src byte +0xa, words
 * obj+0x1a2/0x1a4 = src words +0xb/+0xd, word obj+0x1a6 = src signed byte +0xf, words
 * obj+0x1a8/0x1aa = src words +0x10/+0x12, dword obj+0x1ae = src word +0x14, then
 * obj words 0x1f8 and 0x1fa = 0xffff, dword 0x1fc = -1, dwords obj+0x23e/0x242 =
 * src dwords +0x16/+0x1a, calls Unit_RebuildActions(obj) and sets dword obj+0xf0 to word obj+0x1aa.
 */
void __cdecl Net_UnpackUnitOrders(UnitPtr obj, const void *src);

/*
 * With rec = 0x109e8b40[index] (nothing when index is outside 0..[0x1015dc64) or
 * rec is NULL), when rec[0x14] is 3 and rec[0xc] differs from [0x1017b8c8]:
 * Net_UnpackUnitOrders(rec, record + 3).
 */
void __cdecl Net_OnUnitOrders(const void *record, int32_t index);

#endif
