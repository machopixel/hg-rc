/* The C runtime's character class table, number format, time zone names and dates, random seed and message box
   functions (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_CRT9_H
#define HG_SIM_DATA_CRT9_H


#include <stdint.h>

extern void * g_crtCtypeAt[2];  /* the class table, from its entry -1 (was 0x10159450) */
extern uint16_t g_crtCtype[258];  /* the character classes (entry 0 is EOF) (was 0x10159458) */
extern int32_t g_crtMbCurMax;  /* (was 0x1015965c) */
extern uint32_t g_crtRandSeed;  /* (was 0x101596f8) */
extern int32_t g_crtDaysBeforeMonth[14];  /* (was 0x1015c0d4) */
extern int32_t g_crtDaysBeforeMonthLeap[14];  /* (was 0x1015c10c) */
extern char g_crtModuleName[260];  /* (was 0x1017e9b8) */
extern const char *const g_fatalTexts[2];  /* (was 0x10151414) */

#endif
