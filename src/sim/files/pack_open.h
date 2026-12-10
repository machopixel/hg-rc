#ifndef HG_SIM_FILES_PACK_OPEN_H
#define HG_SIM_FILES_PACK_OPEN_H
#include <stdint.h>
#include "../data/filerec.h"
#include "../world/node_world.h"

/*
 * r = 0x100feb20([p], a, b); when r is non-zero returns it, else stores 0x100fe970([p]) at p+4 and returns 0.
 */
int __cdecl Pack_Open(FileRec *p, uint32_t a, uint32_t b);

#endif
