/* A part table (g_partTables: 6 of 0x24c bytes; Gear_CountParts). Per part kind (g_partKinds: 0..6) up to 20 part
   values, then the count of each kind. 1.2 0x1004e34c / 0x1004e399 (imul 0x24c), 0x1004e35c ([row + kind * 4 + 0x230]),
   0x1004e3a9 (imul 0x50). */
#ifndef HG_SIM_DATA_PARTTABLE_H
#define HG_SIM_DATA_PARTTABLE_H

#include <stddef.h>
#include <stdint.h>

#define PART_KINDS 7
#define PART_VALUES 20

typedef struct PartTable {
    uint32_t parts[PART_KINDS][PART_VALUES];   /* +0x0: kind k's values at +k * 0x50 */
    uint32_t counts[PART_KINDS];               /* +0x230: values in use per kind */
} PartTable;

typedef char PartTable_Size[sizeof(PartTable) == 0x24c ? 1 : -1];
typedef char PartTable_counts_At[offsetof(PartTable, counts) == 0x230 ? 1 : -1];

#endif
