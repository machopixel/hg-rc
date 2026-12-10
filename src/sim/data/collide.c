/* The collision tests' shared results. */
#include "collide.h"

typedef char CollideStateSize[sizeof(CollideState) == 0x69c ? 1 : -1];
CollideState g_collide = {0};
