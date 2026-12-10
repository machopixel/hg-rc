/* Network packets as their receivers read them, and the unit-orders block Net_PackUnitOrders writes. Packed, as the
   bytes come off the wire. The first two bytes of a packet (its header) are not read
   by these receivers. atNNN: not clear yet. */
#ifndef HG_SIM_DATA_NETPACKETS_H
#define HG_SIM_DATA_NETPACKETS_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#pragma pack(push, 1)
/* Net_OnUnitFlags: a unit's selected weapon slots */
typedef struct NetUnitSlotsPacket {
    uint8_t at000[2];
    uint8_t unit;           /* +0x2 */
    uint16_t slots;         /* +0x3: bit i: slot i selected (the handler shifts it out) */
} NetUnitSlotsPacket;

/* Net_OnSideCounts */
typedef struct NetSideCountsPacket {
    uint8_t at000[2];
    uint8_t side0;          /* +0x2 */
    uint8_t at003;
    uint8_t side1;          /* +0x4 */
} NetSideCountsPacket;

/* Net_PackUnitOrders: a unit's order state, each field the Unit field of the same name (data/units.h) */
typedef struct NetUnitOrders {
    uint32_t at180[2];      /* +0x0 */
    uint16_t at198;         /* +0x8 */
    uint8_t at1a0;          /* +0xa */
    uint16_t at1a2;         /* +0xb */
    uint16_t at1a4;         /* +0xd */
    uint8_t orderState;     /* +0xf */
    uint16_t orderKey;      /* +0x10 */
    uint16_t partnerKey;    /* +0x12 */
    uint16_t orderFlags;    /* +0x14 */
    uint32_t at23e;         /* +0x16 */
    uint32_t at242;         /* +0x1a */
} NetUnitOrders;
#pragma pack(pop)

typedef char NetUnitSlotsPacket_Size[sizeof(NetUnitSlotsPacket) == 5 ? 1 : -1];
typedef char NetUnitOrders_at23e_At[offsetof(NetUnitOrders, at23e) == 0x16 ? 1 : -1];
typedef char NetUnitOrders_Size[sizeof(NetUnitOrders) == 0x1e ? 1 : -1];

#endif
