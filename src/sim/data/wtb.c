/* The WTB reader's tag prefixes, log modes and messages. */
#include "wtb.h"
WtbReader g_wtb = {
    .firstLog = 1,
    .scale = {{1.0f}, {1.0f}, {1.0f}},
};
uint32_t g_layerMap[8] = {0, 1, 2, 3, 4, 5, 6, 7};
uint32_t g_modelLayer = 4;
struct LookNode * g_lookList[LOOK_BUCKETS] = {0};
ModelOwner g_modelOwner = {0};
void * g_wtbLog = {0};
char g_wtbLogPath[64] = {0};
