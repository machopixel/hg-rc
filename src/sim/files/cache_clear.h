#ifndef HG_SIM_FILES_CACHE_CLEAR_H
#define HG_SIM_FILES_CACHE_CLEAR_H
#include <stdint.h>
#include "../ai/cache_clear.h"

/* Formats "Items in cache: %li" with the dword at 0x109f13e0 and, when the text screen is enabled
   (dword at 0x10a3ade8), puts it at column 0x23, row 0x18; sets the flag at 0x1015d058 to 1. */
void __cdecl Cache_ShowItemCount(void);

/* Blanks the same text-screen field with 27 spaces and sets the flag at 0x1015d058 to 0. */
void __cdecl Cache_ClearItemCount(void);

#endif
