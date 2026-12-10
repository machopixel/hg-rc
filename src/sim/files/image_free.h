#ifndef HG_SIM_FILES_IMAGE_FREE_H
#define HG_SIM_FILES_IMAGE_FREE_H
#include <stdint.h>
#include "../ai/image_free.h"
#include "../libm/hg_math.h"

/* Loads `name` into the record of `id` when that record is not in state 1 yet. */
void __cdecl Image_LoadById(const char *name, int id, int reload);

/* Frees all 0x80 records of 0x320 bytes at 0x10a1eaa0 that are in use. */
void __cdecl Image_FreeAll(void);

#endif
