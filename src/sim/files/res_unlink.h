#ifndef HG_SIM_FILES_RES_UNLINK_H
#define HG_SIM_FILES_RES_UNLINK_H
#include <stdint.h>
#include "../hud/hudobj_set.h"

struct ResNode;
/*
 * Unlinks a node from the doubly linked list made of the pointers at +0xc and
 * +0x10 (each one's +0x10 / +0xc points back). When the node is the dword
 * 0x109f13f0 that dword takes the node's +0xc link; when it is 0x109f13f4 that
 * one takes the +0x10 link. Sets the word at +2 to 1 and clears both links.
 * Does nothing when the word at +2 is already 1.
 */
void __cdecl Res_Unlink(struct ResNode *node);

#endif
