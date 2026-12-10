/*
 * Functions of 0x100a4f03..0x100abcb3 (the deferred scene list of the renderer, the resource archive slots at
 * 0x101c65e0, a direction value from the listener vector, object resets and builders).
 */
#ifndef HG_SIM_UNSORTED_100A_W8Y_H
#define HG_SIM_UNSORTED_100A_W8Y_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library's fabs (double in, st(0) out). */
#define W8Y_CALL_100fcb70 hg_fabs

struct ModelObject;
/*
 * Starts a deferred scene list (Scene_ResetSort) for the object list: nothing more when list is 0 or its +8 is 0 or
 * equal to its +4. Otherwise the count 0x1017d138 and 0x1017d13c are cleared, 0x101c9ea4 = 1, the write pointer
 * 0x101cc2ac = the list base 0x1017d168; 0x100a4933 is called for the objects chained by +0x20 from list+0x20
 * until one answers non-zero; then more than one entry is sorted (0x100a4700) and every entry's first dword is
 * drawn by 0x100a539e.
 */
void __cdecl Scene_DeferList(struct ModelObject *list);
/*
 * The same for a scene node tree (Scene_CollectTree), but the entries are only collected and sorted (from the list base,
 * 0x101c9ea4 left as it is) and their number goes to 0x1017d134 (cleared first).
 */
void __cdecl Scene_DeferTree(void *node);
/*
 * As Scene_DeferTree, but the entries are collected from index [0x101c9ea0] of the list (no
 * Scene_ResetSort), their number goes to 0x1017d130 (cleared first) and is added to 0x101c9ea0.
 */
void __cdecl Scene_DeferTreeAt(void *node);
/*
 * Walks a scene node tree (first child +4, next sibling +8) while 0x101c9ea4 is set and the count 0x1017d13c is
 * below the limit 0x1017d140 (signed). A node's object (+0x8c) whose kind word (+2) & 0xf0 is not 0x20 counts in
 * 0x101cc2b4; when its flags word (+0) has no 0x1000 and the display driver's test (slot 0x1014cb40) answers 0,
 * 0x101c7a9c counts it and Model_PickLod(object, float 0x101c7aa0) is called. The tests come before the children.
 */
struct SceneNode;
void __cdecl Scene_CollectTree(struct SceneNode *node);

/*
 * A signed value from -127 to 127 for the direction of a point, from the vector at 0x109b16c0 (z), 0x109b16c4
 * (x), 0x109b16c8 (y). With 0x109afdcc set: the dot product of (dx, dy, dz) with that vector. Otherwise with
 * e = vector - (px, py, pz) (each a float): 0x7f when all three |e| are below the float 0x1012ba74 (fabs of the
 * C library); else (dx, dy, dz) . e (a float) divided by the length Vec_Length(e). The value times the float
 * 0x1012ba7c is truncated (_ftol, low 16 bits) and limited to -127..127.
 */
int __cdecl Render_PlaneTest(float px, float py, float pz, float dx, float dy, float dz);

#endif
