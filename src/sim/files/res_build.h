#ifndef HG_SIM_FILES_RES_BUILD_H
#define HG_SIM_FILES_RES_BUILD_H
#include <stdint.h>
#include "../routines.h"
#include "../world/collide_segment.h"

struct ResNode;
/*
 * Frees a node of the hash table [0x1015dc30] (0x3f1 buckets by id word +0 plus the four signed bytes of the
 * name +4, chained at +8): word +2 = 0, Res_Unlink(node), unlink, HeapFree and [0x109f13e0] - 1. A node that
 * is not in its bucket is reported (TapSystemError 0x20, and the text through Hud_ShowMessage when [0x1015f1e8])
 * and Res_CollectUnused runs when it is [0x109f13f0]; it is not freed.
 */
void __cdecl Res_FreeNode(struct ResNode *node);

#endif
