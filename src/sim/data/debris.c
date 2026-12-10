/* The debris pieces and the side offsets. */
#include "debris.h"

const SideOffset g_sideOffsetNone = {{0.0f}, {0.0f}};
const SideOffset g_sideOffsets[16] = {{{0.0f}, {1.0f}}, {{2.0f}, {1.0f}}, {{1.0f}, {1.0f}}, {{1.0f}, {2.0f}}, {{1.0f}, {0.0f}}, {{1.0f}, {-2.0f}}, {{1.0f}, {-1.0f}}, {{2.0f}, {-1.0f}}, {{0.0f}, {-1.0f}}, {{-2.0f}, {-1.0f}}, {{-1.0f}, {-1.0f}}, {{-1.0f}, {-2.0f}}, {{-1.0f}, {0.0f}}, {{-1.0f}, {2.0f}}, {{-1.0f}, {1.0f}}, {{-2.0f}, {1.0f}}};
DebrisRecord g_debris[DEBRIS] = {0};
