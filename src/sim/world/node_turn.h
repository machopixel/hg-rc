/*
 * Functions at 0x100axxxx: scene nodes (matrices local +0xc, +0x3c, world +0x4c, flags +0x94, parent +0, first child
 * +4, next sibling +8, object +0x8c), the object that follows the camera on a grid (0x100a9300 / 0x100a94fa), the
 * attachments list (0x100ac001), archive records of 0x14a bytes at 0x101c65e0, the deferred draw list flush
 * (0x100a4c45), the screen layout refresh (0x100ab920) and a file opener.
 *
 * Floating point: computed in double and stored to float where the original stores a float, truncations by
 * Render_Ftol (world/bits_of.h); bit-exact.
 */
#ifndef HG_SIM_UNSORTED_100A_W7O_H
#define HG_SIM_UNSORTED_100A_W7O_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* C library function of a double, result in st(0). */
#define W7O_CALL_100fcb70_A hg_fabs

/*
 * For the node and all below it: clears bit 0 of +0x94, +0x4c = parent +0x4c * local +0xc (Mat3x4_Multiply;
 * without a parent a copy of +0xc), sets bit 0x8000, hands +0x4c to the object +0x8c (Obj_TransformVectors) and stores
 * the node in the object's +0x28.
 */
void __cdecl Node_UpdateWorld(NodePtr node);
/*
 * Moves the node under `parent` (detaching it first with Node_Detach when it has a parent) keeping where it is:
 * local +0xc = inverse(parent +0x4c) * node +0x4c, +0x3c refreshed, bit 0x4000 set and bit 0 cleared in +0x94,
 * the parent marked changed; the object's word +0x24 is taken from the parent's object; Node_Update(parent).
 */
void __cdecl Node_Reparent(NodePtr node, NodePtr parent);
/*
 * Walks the siblings (+8) and children (+4) of the node: a node whose object +0x8c has the word +0x26 equal to
 * key is removed with everything below it (Node_FreeTree(children), Node_Free(node)).
 */
void __cdecl Node_RemoveKey(NodePtr node, uint32_t key);

/*
 * Places the follower node: the largest extent of its model's vertices in x and z (truncated) gives the grid
 * step [0x1017d1a4] (a third of it for a node without children; rounded up to a multiple of 0x4000) and the
 * distance [0x1017d1a0] = (step + step / 8) / 2; stores the node in [0x1017d1b8] and resets the state.
 */
void __cdecl Follower_Place(NodePtr node);
/*
 * When the follower is on: the grid cell of the camera (truncated position / step, rounded to the nearest cell
 * once the camera is more than [0x1017d1a0] away from the last place when [0x1017d1b4] is set); when it
 * changed, moves the follower node to cell * step (x, 0, z).
 */
void __cdecl Follower_Update(void);
/*
 * The attachments list [0x1017d1d0] (next +0x10, kind +4, source +8, node +0x30): kind 1 follows the source's
 * position (+0x58, +0x7c + the float at 0x1012baa0, +0x60), kind 2 the ground height (Cell_TestPoint) under the
 * source object's node position, kind 6 counts its time +0x28 up by [0x1015dc80] and fades +0x2c, and at the
 * end of its time (+0x20) its index +0 is removed afterwards (Attach_Unlink, at most 64 per call).
 */
void __cdecl Attach_UpdateAll(void);

#endif
