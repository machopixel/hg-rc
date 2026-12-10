/* A target record (0x50 bytes, g_slotTable: the destructible scene things; Target_*). Every field sits at the
   offset the code read it at (checked below) with the type it was read with; an offset read two ways is an HgWord
   / HgHalf union (util/access.h); atNNN: read there, meaning not clear yet. */
#ifndef HG_SIM_DATA_TARGETRECORD_H
#define HG_SIM_DATA_TARGETRECORD_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

#pragma pack(push, 1)
typedef struct HG_MAY_ALIAS TargetRecord {
    HgHalf   flags; /* +0x0: its flag word (bit 2 hidden, bit 4 destroyed, 0x20 network-owned, 0x8000 debris; Target_UpdateAll) */
    uint32_t at002; /* +0x2: 1 / 2 by the parity of a negative count in its GT chunk */
    uint16_t groupBits; /* +0x6: one bit per group (network game) */
    HgWord   object; /* +0x8: its scene object (Target_UpdateAll: Sim_100b53bb of it) */
    HgWord   hits; /* +0xc: the damage it still takes (0 none counted) */
    uint32_t order; /* +0x10: the world file's order when it was read */
    uint32_t at014; /* +0x14: Match_Tally's score */
    char     name[0x16]; /* +0x18: from the GT chunk (Str_CopyN 0x16, the last byte cleared) */
    char     label[0x16]; /* +0x2e */
    uint32_t at044; /* +0x44 */
    uint32_t at048; /* +0x48 */
    uint32_t lastHit; /* +0x4c: the source of the last damage (0x80000000 none) */
} TargetRecord;
#pragma pack(pop)

typedef char TargetRecord_Size[sizeof(TargetRecord) == 0x50 ? 1 : -1];
typedef char TargetRecord_groupBits_At[offsetof(TargetRecord, groupBits) == 0x6 ? 1 : -1];
typedef char TargetRecord_object_At[offsetof(TargetRecord, object) == 0x8 ? 1 : -1];
typedef char TargetRecord_hits_At[offsetof(TargetRecord, hits) == 0xc ? 1 : -1];
typedef char TargetRecord_at014_At[offsetof(TargetRecord, at014) == 0x14 ? 1 : -1];
typedef char TargetRecord_name_At[offsetof(TargetRecord, name) == 0x18 ? 1 : -1];
typedef char TargetRecord_label_At[offsetof(TargetRecord, label) == 0x2e ? 1 : -1];
typedef char TargetRecord_at044_At[offsetof(TargetRecord, at044) == 0x44 ? 1 : -1];
typedef char TargetRecord_lastHit_At[offsetof(TargetRecord, lastHit) == 0x4c ? 1 : -1];

/* record i of g_slotTable */
#define TGT_AT(i) (&g_slotTable[(i)])

#endif
