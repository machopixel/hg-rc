#ifndef HG_SIM_GEAR_GEAR_LOAD_H
#define HG_SIM_GEAR_GEAR_LOAD_H
#include <stdint.h>
#include "../hud/hud_draw_8.h"

/* gear/gear_load.c */
struct DesignRecord;
struct DesignRecord *__cdecl Gear_LoadDesign(const char *name);


int __cdecl Log_Open(void);

int __cdecl Log_Close(void);

#endif
