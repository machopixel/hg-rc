#ifndef HG_SIM_MISC_INI_FIND_H
#define HG_SIM_MISC_INI_FIND_H
#include <stdint.h>
#include "../hud/hud_draw_8.h"

/* misc/ini_find.c */
int __cdecl Ini_FindSection(const char *section);

char *__cdecl Ini_GetValue(const char *key, int raw);

#endif
