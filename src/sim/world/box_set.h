#ifndef HG_SIM_WORLD_BOX_SET_H
#define HG_SIM_WORLD_BOX_SET_H
#include <stdint.h>

/*
 * Fills a box record (writes the dwords +0 .. +0x34): floats +0..+0x14 = the six arguments (min x, y, z then max x, y, z), floats
 * +0x18..+0x20 = max - min per axis, dwords +0x24, +0x28, +0x2c, +0x30, +0x34 = 0.
 */
struct Segment;
void __cdecl Box_Set(struct Segment *box, float minX, float minY, float minZ, float maxX, float maxY, float maxZ);

#endif
