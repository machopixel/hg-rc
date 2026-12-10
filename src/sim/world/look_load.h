#ifndef HG_SIM_WORLD_LOOK_LOAD_H
#define HG_SIM_WORLD_LOOK_LOAD_H
#include <stdint.h>
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../fx/palette_load.h"

/*
 * Loads the name with extension "MLT" (0x100ba7d5); for a resource with 0 at +0 adds its [+0x28] records of
 * 0x60 bytes (from +0x2c) as heap nodes (0x38 bytes: copy pointer +0x34, first dword +0x10, name +0x14) to the
 * list 0x1017e6d0 (Look_Insert; rejected nodes are freed) and the count 0x1017e6c4. Returns 1 when loaded.
 */
int __cdecl Look_LoadMlt(const char *name);

/* The same for "TLT" resources (+0 must be 1, records of 0x48 bytes, the dword and name at +0x20), list
 * g_lookList, count 0x1017e6c8. */
int __cdecl Look_LoadTlt(const char *name);

#endif
