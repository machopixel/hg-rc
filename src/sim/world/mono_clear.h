/*
 * Functions in 0x10031ed3..0x10034dc2.
 */
#ifndef HG_SIM_UNSORTED_1003_W6D_H
#define HG_SIM_UNSORTED_1003_W6D_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/*
 * Tries the four dwords obj[0x1c..0x28] with 0x10031ce0(dword, b, copy of seg): of the hits the one whose length
 * (Segment_Length) is smallest is copied back to seg (0x38 bytes) and 1 is returned; 0 without a hit shorter than
 * 3.3999999521e38 (0x101112ec).
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct QuadNode;
struct Segment;
int __cdecl Obj_ClosestHit(struct QuadNode *obj, struct MeshBlock *b, struct Segment *seg);
/*
 * For every cell listed by World_AllCells (when [g_world.currentCell] is set): walks its objects (+8 list): kind 0x90 (word
 * +2 & 0xf0) goes through Node_LinkCellsTree of its tree (+0x28, kept in [0x1015e544]) and the walk restarts at the cell's
 * first object; kind 0x70 gets Cell_Unlink and Cell_Hide; any other with +0x34 == 4 gets Cell_Hide.
 */
void __cdecl World_LinkCells(void);

#endif
