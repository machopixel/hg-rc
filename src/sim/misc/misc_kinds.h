#ifndef HG_SIM_MISC_MISC_KINDS_H
#define HG_SIM_MISC_MISC_KINDS_H
#include <stdint.h>
#include "../routines.h"

/* ---- misc/misc_kinds.c: the collision tests of an object kind, by name ---- */
int W7l_HasPointTest(uint32_t kind);

int W7l_PointTest(uint32_t kind, void *obj, float x, float y, float z);

int W7l_HasSegmentTest(uint32_t kind);

int W7l_SegmentTest(uint32_t kind, void *obj, void *seg);

int W7l_HasContactPoint(uint32_t kind);

#endif
