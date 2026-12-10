/* the scene's state: sky images, fog colour, the sort list, the node walk, the object lists, the deferred tables. */
#include "scene.h"

/* g_drawHookA / g_drawHookB (1.0 0x1017d15c / 0x1017d160, 1.2 0x1014b9e4 / 0x1014b9e8) were deleted as dead code. */
ModelPairs g_modelPairs;
int32_t g_fogColourA = 0;
int32_t g_fogColourB = 0;
int32_t g_fogColourC = 0;
int32_t g_fogSwitch = 0;
uint32_t g_skyVertexTurn = 0;
uint32_t g_drawObjectWord = 0;
uint32_t g_polyLimit = 0;
uint32_t g_insetOn = 0;
struct TarArchive * g_archiveTable = {0};
struct SortEntry * g_sortListStart = 0;
uint8_t * g_sortBase = 0;
uint8_t * g_sortTop = 0;
uint8_t * g_sortNext = 0;
uint32_t g_sortCapacity = 0;
uint32_t g_nodeTrack = 0;
struct SceneNode * g_nodeRoot = {0};
uint32_t g_listCount = 0;
uint32_t * g_deferredKeys = 0;
uint32_t * g_deferredIds = 0;
uint32_t * g_nodeIndexTable = 0;
uint32_t * g_nodeValueTable = 0;
uint32_t g_slotValue = 0;
uint32_t g_slotCount = 0;
char g_skyTextureName[0x20] = {0};
char g_horizonTextureName[0x20] = {0};
char g_textKeyEmpty[4] = {0};
