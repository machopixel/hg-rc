/* The gear design tables (were HGSIM.DLL .rdata: records of 0xaa and 0x98 bytes, not yet typed). */
#ifndef HG_SIM_DATA_GEAR_H
#define HG_SIM_DATA_GEAR_H

#include "geartype.h"

#include <stdint.h>

extern const GearType g_gearTypes[470];  /* data/geartype.h (was 0x10111684) */
extern const GearOptionTable g_gearOptionTable;  /* the 51 option rows and the partial 52nd (data/geartype.h; was 0x10124ea0) */

/* The five stat columns the gear stat sums read, each a gear type member paired with a gear option member
   (GearStat_SumFirst_* / SumSecond_* / Sum3_* / Sum1_*, gearstat_sum.c and gearstat_sum3.c). */
typedef enum GearStatColumn { GEAR_COL_022, GEAR_COL_026, GEAR_COL_032, GEAR_COL_03E, GEAR_COL_042 } GearStatColumn;

static inline uint32_t GearType_Column(int row, GearStatColumn c)
{
    switch (c) {
    case GEAR_COL_022: return g_gearTypes[row].at022;
    case GEAR_COL_026: return g_gearTypes[row].at026;
    case GEAR_COL_032: return g_gearTypes[row].at032;
    case GEAR_COL_03E: return g_gearTypes[row].at03e;
    default: return g_gearTypes[row].at042;
    }
}

static inline uint32_t GearOption_Column(int row, GearStatColumn c)
{
    switch (c) {
    case GEAR_COL_022: return g_gearOptionTable.rows[row].at00c;
    case GEAR_COL_026: return g_gearOptionTable.rows[row].at010;
    case GEAR_COL_032: return g_gearOptionTable.rows[row].at020;
    case GEAR_COL_03E: return g_gearOptionTable.rows[row].at028;
    default: return g_gearOptionTable.rows[row].at02c;
    }
}

#endif
