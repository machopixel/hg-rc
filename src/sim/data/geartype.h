/* The gear type and gear option tables (1.2's read-only data).
 *
 * GearType: 470 rows of 0xaa bytes from R +0x574 (1.2 0x100eb824). 1.2 indexes them from 0x100eb828 = row 0 + 4
 * (imul 0xaa: GearStat_* 0x1003cf00 / 0x1003d3fd / 0x1003d4c5 / 0x1003d525, GearFlags 0x1003e20c / 0x1003e35d), so
 * 1.2's member +N is +N + 4 here. Rows 0..432 carry a name; 433..469 are unnamed rows of the same layout. Members are
 * named by their offset where their meaning is not known; reservedNNN: never read.
 *
 * GearOption: 0x98-byte rows from R +0x13d90 (1.2 0x100ff040; imul 0x98 in the same functions, the fixed rows 34..45 in
 * GearFlags). 51 whole rows, then the first 0x38 bytes of a 52nd row (gearOptionsTail) up to g_pofSegments.
 */
#ifndef HG_SIM_DATA_GEARTYPE_H
#define HG_SIM_DATA_GEARTYPE_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct GearType {
    uint32_t at000;             /* +0x0: 0 or 1 */
    uint32_t at004;             /* +0x4 */
    uint32_t at008;             /* +0x8 (1.2 0x100eb82c + row) */
    char name[0x16];            /* +0xc */
    uint32_t at022;             /* +0x22 */
    uint32_t at026;             /* +0x26 */
    uint32_t at02a;             /* +0x2a */
    uint32_t at02e;             /* +0x2e */
    uint32_t at032;             /* +0x32 */
    uint32_t at036;             /* +0x36 */
    uint32_t at03a;             /* +0x3a */
    uint32_t at03e;             /* +0x3e */
    uint32_t at042;             /* +0x42 */
    uint8_t reserved046[0x64];  /* +0x46 */
} GearType;

typedef struct GearOption {
    uint32_t at000;             /* +0x0 */
    uint32_t at004;             /* +0x4 */
    uint32_t at008;             /* +0x8 */
    uint32_t at00c;             /* +0xc */
    uint32_t at010;             /* +0x10 */
    uint32_t at014;             /* +0x14 */
    uint32_t at018;             /* +0x18 */
    float at01c;                /* +0x1c: read as a float (GearStat_SumOptions18 0x1003d479) */
    uint32_t at020;             /* +0x20 */
    uint32_t at024;             /* +0x24 */
    uint32_t at028;             /* +0x28 */
    uint32_t at02c;             /* +0x2c */
    uint32_t at030;             /* +0x30 */
    uint32_t at034;             /* +0x34 */
    uint8_t reserved038[0x60];  /* +0x38 */
} GearOption;
/* the first 0x38 bytes of a row: the 52nd row is cut there by g_pofSegments (gearOptionsTail). Our GearStat_Sum1e
   (1.0 0x1004c221) reads its +0xc (1.0's constant row 51 + 0xc); no 1.2 reference to that address was found */
typedef struct GearOptionPart {
    uint32_t at000, at004, at008, at00c, at010, at014, at018;
    float at01c;
    uint32_t at020, at024, at028, at02c, at030, at034;
} GearOptionPart;
#pragma pack(pop)

typedef char GearType_Size[sizeof(GearType) == 0xaa ? 1 : -1];
typedef char GearType_at022_At[offsetof(GearType, at022) == 0x22 ? 1 : -1];
typedef char GearOption_Size[sizeof(GearOption) == 0x98 ? 1 : -1];
typedef char GearOptionPart_Size[sizeof(GearOptionPart) == 0x38 ? 1 : -1];
/* The gear option table as 1.2 has it in memory: 51 whole rows and the first 0x38 bytes of a 52nd, which the next
   table cuts off. GearStat_Sum1e reads that partial row (row51.at00c), so the two stay one object. */
#pragma pack(push, 1)
typedef struct GearOptionTable {
    GearOption rows[51];
    GearOptionPart row51;
} GearOptionTable;
#pragma pack(pop)
typedef char GearOptionTable_Size[sizeof(GearOptionTable) == 51 * 0x98 + 0x38 ? 1 : -1];
typedef char GearOption_reserved038_At[offsetof(GearOption, reserved038) == 0x38 ? 1 : -1];

/* 1.2's compact copies of three gear-type columns and two gear-option columns (read-only block 0x10101d90 / 0x10103398;
 * 1.2 reads them in GearStat_Sum1e / SumSecond_* / FlagSum1e and Gear_BuildFromDesign; equal row for row to the full
 * tables, which the port reads) */
typedef struct GearTypeStats {
    int32_t at022;              /* GearType.at022 */
    int32_t at026;              /* GearType.at026 */
    int32_t at042;              /* GearType.at042 */
} GearTypeStats;
typedef struct GearOptionStats {
    int32_t at00c;              /* GearOption.at00c (row 51: g_gearOptionTable.row51.at00c) */
    int32_t at010;              /* GearOption.at010 */
} GearOptionStats;
typedef char GearTypeStats_Size[sizeof(GearTypeStats) == 12 ? 1 : -1];
typedef char GearOptionStats_Size[sizeof(GearOptionStats) == 8 ? 1 : -1];

#endif
