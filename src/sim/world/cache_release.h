/*
 * Functions of HGSIM.DLL at 0x100b43ce (link records) and 0x100b9203 (resource cache).
 */
#ifndef HG_SIM_UNSORTED_100B_W9E_H
#define HG_SIM_UNSORTED_100B_W9E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- world/sceneobj_link.c ---- */
/*
 * Closes the link record `index` (0x88 bytes each at 0x101a2100) and activates its successor (dword +0x20): -1 when
 * the record has no target (dword +0x24). Else the record gets the flags 0x200 and 0x800, its target (0x50 bytes each
 * at 0x109e9ba0) the flag 4 and dword +8 = -1, SceneObj_ListClear(index); when the record owns an object (dword
 * +0x28) its node (dword +0x2c, when set) gives the matrix (Node_WorldMatrix, 0x30 bytes), Node_Matrix's 0x30 bytes
 * and the position (Node_LocalPoint), the object is released with Obj_Delete and both dwords cleared. The successor
 * loses the flag 0x800; when 0x100b48de(successor, its dword +0x10) says 0 its flags are reduced to the bit 0x800 and
 * -1 is returned; else its node (when set) gets the matrix (Node_SetWorldQuat and Node_SetLocal) and position
 * (Node_SetRotation), SceneObj_RunTimers(successor) and Node_UpdateWorld(node). Returns the successor. The original
 * passes the position of the closed node even when no node gave one (uninitialised stack): this version passes zeros
 * then.
 */
int __cdecl SceneObj_Link(int index);

#endif
