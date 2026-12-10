/*
 * Functions at 0x10029ab3..0x1002fb3d.
 */
#ifndef HG_SIM_UNSORTED_1002_W5C_H
#define HG_SIM_UNSORTED_1002_W5C_H

#include "../util/access.h"
#include <stdint.h>
#include "../routines.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Calls 0x1002ce45; when it reports success stores its third result in *out and resets the dwords g_collide.normal..g_collide.normal[2] (0, 1.0f, 0); returns the success flag. */
int __cdecl Obj_FloorUnderBox(MdlPtr obj, float x, float y, float z, float *out);

#endif
