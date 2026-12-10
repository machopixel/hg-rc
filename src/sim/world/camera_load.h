/*
 * Additions to the view area: functions that call Rect_Interpolate, Mat3_Transpose and ObjList_Unlink.
 */
#ifndef HG_SIM_VIEW_W2D_H
#define HG_SIM_VIEW_W2D_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Unlinks a node from its list (ObjList_Unlink), sets bit 0x800 of its flag
 * word and, when the dword g_world.currentCell is non-zero, also unlinks it from the
 * second list made of the links at +0xc and +0x10. Does nothing for a null
 * node or one that already has bit 0x800.
 */
void __cdecl Cell_Hide(MdlPtr node);

#endif
