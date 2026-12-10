/* The force-feedback request table and its texts. */
#include "force.h"

typedef char ForceTableSize[sizeof(ForceTable) == 0xc0 ? 1 : -1];
ForceTable g_forceTable = {0xc0};
