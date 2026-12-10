#ifndef HG_SIM_RENDER_TEXTURE_SET_4_H
#define HG_SIM_RENDER_TEXTURE_SET_4_H
#include <stdint.h>
#include "../util/util.h"

/* ---- append / write into tables (util/record.c) ---- */

void __cdecl Texture_SetMode(short index, unsigned short value);

void __cdecl Scene_ResetSort(void);

#endif
