/*
 * Small functions in 0x10027df4..0x1002d349.
 */
#ifndef HG_SIM_UNSORTED_1002_W5B_H
#define HG_SIM_UNSORTED_1002_W5B_H

#include "../util/access.h"
#include <stdint.h>
#include "../routines.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* For a non-NULL obj: runs itself on Node_FirstChild(obj) and on Node_Next(obj) when they are not 0, then 0x10028d9f(obj, a, b). */
void __cdecl Obj_ReleaseTree(void *obj, ObjectDoneRt done, int b);
/* When obj[0x98] is not 0: 0x10031acd(obj[0x98], obj[0x2c], a, b, c) & 1, else Mesh_FindFloor(obj, a, b, c). */
int __cdecl Obj_HeightTest(MdlPtr obj, float a, float b, float c);

#endif
