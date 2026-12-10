/* An AI action profile (0x1c bytes; g_actionRecordsAt points at them, indexed by the unit's at1b9; Unit_SetHeading
   copies one into the unit) and its order table (Ai_OrderKey / Ai_FindOrderRecord): a
   count and 0x12-byte records, each a key, a count of choices and up to 7 choices. Names are by use; atNN where
   only copied. */
#ifndef HG_SIM_DATA_AIPROFILE_H
#define HG_SIM_DATA_AIPROFILE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

typedef struct AiProfile {
    const struct OrderTable *orders; /* +0x0: its OrderTable (a kind-1 unit's at27c) */
    uint32_t at04;          /* +0x4: the unit's at278 */
    int32_t at08;           /* +0x8: the unit's at1c2; non-zero selects weapon group 0 */
    int32_t percent;        /* +0xc: the unit's at1e4 = percent / 100 * 65 */
    uint32_t at10;          /* +0x10: the unit's at1e8 */
    uint32_t at14;          /* +0x14: the unit's at1f0 */
    uint32_t at18;          /* +0x18: the unit's at1f4 */
} AiProfile;

#pragma pack(push, 2)
typedef struct OrderRecord {
    int16_t key;            /* +0x0 */
    int16_t count;          /* +0x2: choices */
    uint16_t choices[7];    /* +0x4 */
} OrderRecord;
#pragma pack(pop)

/* The lists of the kind order tables (g_kindPairs, g_objectKindDefault, the action tables; 1.2 0x10123998, 0x2b0
   bytes), by the kinds whose table points at them. 1.2 reads them only through an OrderTable, bounded by its count
   (Ai_OrderKey 0x100a6888: Rand(count - at02); its search 0x100a6a0f: i < count). Each list's tail bytes are zero. */
/* the first 0x10 bytes of an OrderRecord (choices 0..5) */
typedef struct OrderRecordPart {
    int16_t key;
    int16_t count;
    uint16_t choices[6];
} OrderRecordPart;

typedef struct KindOrderLists {
    OrderRecord forKind1[13];   /* +0x0: kinds 1 and 5, the action tables */
    uint8_t pad0ea[6];
    OrderRecord forKind3[1];    /* +0xf0: kinds 3, 6, 7, 10 */
    uint8_t pad102[6];
    OrderRecord forKind4[6];    /* +0x108: kind 4 */
    OrderRecord kind4Unreached; /* +0x174: a 7th record past kind 4's count of 6; no table, pointer or 1.2 code reaches it */
    uint8_t pad186[10];
    OrderRecord forKind2[3];    /* +0x190: kinds 2 and 8 */
    uint8_t pad1c6[2];
    OrderRecord forKind9[12];   /* +0x1c8: kind 9, g_objectKindDefault (count 13) */
    OrderRecordPart forKind9Last; /* +0x2a0: their 13th record; its choices[6] would be the next 2 bytes (g_kindPairs[0]'s
                                     zero count). Its count is 1, so 1.2 reads only key, count and choices[0] */
} KindOrderLists;

typedef struct OrderTable {
    int16_t count;          /* +0x0: records */
    int16_t at02;           /* +0x2: taken off count for a random pick */
    const OrderRecord *records; /* +0x4: the OrderRecords */
} OrderTable;

#if UINTPTR_MAX == 0xffffffffu
typedef char AiProfile_Size[sizeof(AiProfile) == 0x1c ? 1 : -1];
#endif
typedef char OrderRecord_Size[sizeof(OrderRecord) == 0x12 ? 1 : -1];
typedef char OrderRecordPart_Size[sizeof(OrderRecordPart) == 0x10 ? 1 : -1];
typedef char KindOrderLists_Size[sizeof(KindOrderLists) == 0x2b0 ? 1 : -1];
typedef char KindOrderLists_forKind2_At[offsetof(KindOrderLists, forKind2) == 0x190 ? 1 : -1];
typedef char KindOrderLists_forKind9_At[offsetof(KindOrderLists, forKind9) == 0x1c8 ? 1 : -1];
#if UINTPTR_MAX == 0xffffffffu
typedef char OrderTable_Size[sizeof(OrderTable) == 8 ? 1 : -1];
#endif

#define AIPROF(x) ((const AiProfile *)(x))
#define ORDERS(x) ((const OrderTable *)(x))
/* record i of an order table */
#define ORDER_REC(t, i) (&((const OrderRecord *)ORDERS(t)->records)[(i)])

#endif
