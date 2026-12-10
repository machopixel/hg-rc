/* Words, records and buffers of the game code (were HGSIM.DLL .data / .bss). */
#include "records10.h"
#include "soundnames.h"
#include "formation.h"
#include "animfolder.h"

#if UINTPTR_MAX == 0xffffffffu
#endif
#include "menus.h"
#include "menus10.h"
#include "menus9.h"
#include "screen9.h"
#include "strings10.h"
#include "texts.h"

FxFades g_fxFades = {.top = 0, .fade15 = {0}, .fade16 = {0}, .fadeDe = {0}, .fade17 = {0}};
const AiProfile *g_actionRecordsAt = g_actionRecordsAtTarget;
OrderTable g_actionKindPairs[8] = {{13, 8, g_kindPairsTarget.forKind1}, {13, 8, g_kindPairsTarget.forKind1}, {13, 8, g_kindPairsTarget.forKind1}, {13, 8, g_kindPairsTarget.forKind1}, {13, 8, g_kindPairsTarget.forKind1}, {13, 8, g_kindPairsTarget.forKind1}, {13, 8, g_kindPairsTarget.forKind1}, {0, 0, 0}};
uint32_t g_selectFlags[16] = {0};
const char *g_worldNameAt = 0;
char g_screenshotText[136] = "";
AiProfile g_actionRecordsAtTarget[10] = {{0, 0, 0, 0x4b, 0x19, 0, 0}, {&g_actionKindPairs[0], 0x4e20, 0, 0x4b, 0x19, 0, 0}, {&g_actionKindPairs[1], 0x4e20, 0x1, 0x64, 0xf, 0, 0}, {&g_actionKindPairs[2], 0x3a98, 0x2, 0x4b, 0x19, 0x1, 0}, {&g_actionKindPairs[3], 0x3a98, 0x2, 0x4b, 0x3c, 0, 0}, {&g_actionKindPairs[4], 0x61a8, 0, 0x4b, 0x64, 0, 0}, {&g_actionKindPairs[5], 0x3a98, 0, 0x50, 0x55, 0, 0x1}, {&g_actionKindPairs[6], 0x61a8, 0, 0x4b, 0x19, 0, 0}, {&g_actionKindPairs[7], 0x7530, 0, 0x4b, 0x23, 0, 0x1}, {0, 0x8, 0, 0, 0, 0, 0}};
int32_t g_callIds[103] = {187, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 162, 188, 189, 190, 191, 192, 193, 212, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 194, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 400, 396, 397, 398, 399, 395, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366, 367, 368, 369, -1};
uint32_t g_soundDistances[10] = {0x26c2, 0x279f, 0x287c, 0x2958, 0x2a34, 0x2b11, 0x2bee, 0x2cca, 0x2da6, 0x2e83};
ActionSet * g_tableDefaults[12] = {&g_actionSets[0], &g_actionSets[1], &g_actionSets[2], &g_actionSets[3], &g_actionSets[4], &g_actionSets[5], &g_actionSets[6], &g_actionSets[7], &g_actionSets[8], &g_actionSets[9], &g_actionSets[10], &g_actionSets[11]};
int16_t g_slotTable1[16][2] = {{1, 1}, {8, 3}, {8, 3}, {7, 2}, {10, 5}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {9, 4}, {11, 6}};
int16_t g_slotTable3[16][2] = {{1, 1}, {8, 3}, {8, 3}, {7, 2}, {10, 5}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {9, 4}, {11, 6}};
int16_t g_slotTable6[16][2] = {{1, 1}, {8, 3}, {8, 3}, {7, 2}, {10, 5}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {9, 4}, {11, 6}};
int16_t g_slotTable2[16][2] = {{1, 1}, {8, 3}, {8, 3}, {7, 2}, {10, 5}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {9, 4}, {11, 6}};
int16_t g_slotTable4[16][2] = {{1, 1}, {8, 3}, {8, 3}, {7, 2}, {10, 5}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {9, 4}, {11, 6}};
int16_t g_slotTable5[16][2] = {{1, 1}, {8, 3}, {8, 3}, {7, 2}, {10, 5}, {1, 1}, {10, 5}, {1, 1}, {1, 1}, {12, 5}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {9, 4}, {11, 6}};
uint32_t g_restoreObjects = 0x1;
LanguageFonts g_languageFonts = {.names = {{"SIMFNTLO", "SIMFNTLO"}, {"SERPDEUS", "SERPDEUS"}}, .panels = {{.a = {0x0, 0x8000, 0x8000, 0x8000, 0x8000}, .b = {0x0, 0x0, 0x0, 0x10000, 0x10000}, .setup = {.duration = 0xb5, .rectA = &g_languageFonts.panels[0].a, .rectB = &g_languageFonts.panels[0].b, .out = &g_fontPanelOut[0]}, .pair = {.state = &g_fontPanelState[0], .setup = &g_languageFonts.panels[0].setup}}, {.a = {0x0, 0x8000, 0x8000, 0x8000, 0x8000}, .b = {0x0, 0x0, 0x0, 0x10000, 0x10000}, .setup = {.duration = 0xb5, .rectA = &g_languageFonts.panels[1].a, .rectB = &g_languageFonts.panels[1].b, .out = &g_fontPanelOut[1]}, .pair = {.state = &g_fontPanelState[1], .setup = &g_languageFonts.panels[1].setup}}}};
int32_t g_iniSectionPos = -1;
uint32_t g_quatNext[3] = {0x1, 0x2, 0x0};
float g_moveHeightLimit = 100000.0f;
float g_moveSlopeLimit = 0.125f;
int32_t g_loadTimer = -1;
LogPalette g_gdiPalette = {0x300, 0x100};
void * g_menuTextureModeList[4] = {0, (void *)0x2, &g_text.affine, &g_text.perspective};
uint8_t g_readoutRanks[127] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x0, 0x0, 0x0, 0x6a, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x12, 0x7, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x32, 0xee, 0x2, 0x0, 0x0, 0xbc, 0x2, 0x0, 0x0, 0x1, 0x0, 0x0, 0x0, 0x6a, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x12, 0x7, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x32, 0xf4, 0x1, 0x0, 0x0, 0xc2, 0x1, 0x0, 0x0, 0x1, 0x0, 0x0, 0x0, 0x6a, 0x1,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x12, 0x7, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x32, 0x2c, 0x1, 0x0, 0x0, 0xfa, 0x0, 0x0, 0x0, 0x1,
    0x0, 0x0, 0x0, 0x6a, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x12, 0x7, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x32, 0x96, 0x0, 0x0, 0x0,
    0x64, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0
};
uint32_t g_hudMapSaved = 0x1;
int32_t g_depthFar = 6400;
int32_t g_depthRange = 6400;
ViewRectBase *g_viewRectAt = &g_viewRectBase;
LayoutPoints *g_layoutPointsAt = &g_layoutPoints;
TexCoord g_polyTexCoordsA[4][3] = {{{0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}, {0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}}, {{0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}}, {{0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}, {0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}}, {{0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}}};
TexCoord g_polyTexCoordsB[4][3] = {{{0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}}, {{0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}}, {{0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}}, {{0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}}};
TexCoord g_polyTexCoordsC[4][4] = {{{0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}}, {{0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}}, {{0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}}, {{0x1.47ae140000000p-7f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.47ae140000000p-7f}, {0x1.fae1480000000p-1f, 0x1.fae1480000000p-1f}, {0x1.47ae140000000p-7f, 0x1.fae1480000000p-1f}}};
uint32_t g_archiveCache = 0xffffffff;
uint32_t g_sortArenaBytes = 0x400;
uint32_t g_nodeShade = 0x64;
uint32_t g_modelLoaded = 0x1;
OrderTable g_kindPairs[11] = {{0, 0, 0}, {13, 8, g_kindPairsTarget.forKind1}, {3, 2, g_kindPairsTarget.forKind2}, {1, 0, g_kindPairsTarget.forKind3}, {6, 2, g_kindPairsTarget.forKind4}, {13, 8, g_kindPairsTarget.forKind1}, {1, 0, g_kindPairsTarget.forKind3}, {1, 0, g_kindPairsTarget.forKind3}, {3, 2, g_kindPairsTarget.forKind2}, {13, 7, g_kindPairsTarget.forKind9}, {1, 0, g_kindPairsTarget.forKind3}};
OrderTable g_objectKindDefault = {13, 8, g_kindPairsTarget.forKind9};
OrderTable g_objectKindTarget = {10, 9, g_objectKindTargetTarget};
uint32_t g_keyToggle = 0x1;
uint32_t g_effectMode = 0x1;
int32_t g_rotateSteps[4] = {0};
uint32_t g_soundSetupDone = 0;
uint32_t g_refreshStep = 0;
uint32_t g_soundOn = 0;
int32_t g_entryCount = 0;
uint32_t g_entriesReady = 0;
int32_t g_screenshotNumber = 0;
uint32_t g_animBusy = 0;
struct NameNode * g_listBlock = {0};
uint32_t g_gdiWindow = 0;
uint32_t g_ddrawSurfaceA = 0;
uint32_t g_ddrawSurfaceB = 0;
uint32_t g_ddrawSurfaceC = 0;
uint32_t g_ddrawSurfaceD = 0;
uint32_t g_ddrawShown = 0;
void * g_radarPane = {0};
CopyBlock g_copyBlock = {.ringRandomAt = 0, .ringNoiseAt = 0, .ringRandomAtB = 0, .ringNoiseAtB = 0x0, .copyEntries = {0}, .spawnRecords = {0}};
uint32_t g_hudLabelAt = 0;
uint32_t g_hudTextAt = 0;
PaletteFade g_paletteFrom = {0};
PaletteRange g_paletteRange = {0};
uint32_t g_keep650 = 0;
struct ModelObject * g_lookObject = {0};
uint32_t g_stateOffset = 0;
const char * g_cmdOwnSide = {0};
const char * g_cmdOtherSide = {0};
MltRecord * g_listBlockA = {0};
TltRecord * g_listBlockB = {0};
uint32_t g_lookListLoaded = 0;
uint32_t g_lookListLoadedB = 0;
void * g_lookItems[28] = {0};
uint32_t g_selectWords[8] = {0};
LoadEntry g_loadEntries[127] = {0};
uint32_t g_loadWords[3] = {0};
uint32_t g_deferredLimit = 0;
int32_t g_nodeUsed = 0;
TransformNode g_nodeRecords[32] = {0};
uint32_t g_nodeSlotLinks[33] = {0};
AttachItem g_listItems[64] = {0};
int32_t g_noiseTable[128] = {0};
int32_t g_randomTable[127] = {0};
char g_objectBlockA[2][0x20] = {0};
uint32_t g_blitResult = 0;
uint32_t g_ddrawResult = 0;
int32_t g_gdiResult = 0;
uint32_t g_netReceiveSize = 0;
uint8_t g_palette2D[768] = {0};
uint8_t g_volumeTables[16][0x40] = {0};
DibHeader g_bitmapHeader = {0};
struct ModelObject * g_rayNode = {0};
ScreenRect g_panelRects2[30] = {0};
uint8_t g_cmdlineText[2] = {0};
int32_t g_recordsNext = 0;
AnimEntry g_recordsA[78] = {0};
AnimEntry g_recordsB[78] = {0};
AnimSlot g_loaderSlots[128] = {0};
AnimEntry g_recordsC[78] = {0};
const ActionSet * g_tableValues[13] = {0};
uint16_t g_callCounter[2] = {0};
struct ActionItem * g_actionStates[25][6] = {0};
int32_t g_nameEntryCount = 0;
CrtStream g_crtIob[20] = {
    {g_crtStdinBuffer, 0, g_crtStdinBuffer, 0x101, 0, 0, 0x1000, 0},
    {0, 0, 0, 2, 1, 0, 0, 0},
    {0, 0, 0, 2, 2, 0, 0, 0},
};
uint32_t g_crtErrnoMap[90] = {0x1, 0x16, 0x2, 0x2, 0x3, 0x2, 0x4, 0x18, 0x5, 0xd, 0x6, 0x9, 0x7, 0xc, 0x8, 0xc, 0x9, 0xc, 0xa, 0x7, 0xb, 0x8, 0xc, 0x16, 0xd, 0x16, 0xf, 0x2, 0x10, 0xd, 0x11, 0x12, 0x12, 0x2, 0x21, 0xd, 0x35, 0x2, 0x41, 0xd, 0x43, 0x2, 0x50, 0x11, 0x52, 0xd, 0x53, 0xd, 0x57, 0x16, 0x59, 0xb, 0x6c, 0xd, 0x6d, 0x20, 0x70, 0x1c, 0x72, 0x9, 0x6, 0x16, 0x80, 0xa, 0x81, 0xa, 0x82, 0x9, 0x83, 0x16, 0x84, 0xd, 0x91, 0x29, 0x9e, 0xd, 0xa1, 0x2, 0xa4, 0xb, 0xa7, 0xd, 0xb7, 0x11, 0xce, 0x2, 0xd7, 0xb, 0x718, 0xc};
uint8_t g_crtBadHandle[8] = {
    0xff, 0xff, 0xff, 0xff, 0x0, 0xa, 0x0, 0x0
};
char * g_crtEnvAt = {0};
uint32_t g_crtErrorMode = 0;
uint32_t g_crtAppType = 0;
uint8_t * g_crtHandleBlocks[64] = {0};
uint32_t g_crtHandleCount = 0;
const char * g_crtCommandLine = {0};
void ** g_crtStreams = {0};
int32_t g_crtStreamCount = 0;
char g_iniLine[136] = {0};
char g_iniKey[4] = {0};
char g_iniValue[4] = {0};
char g_errorTextB[256] = {0};
char g_hudLine[40] = {0};
char g_objectBlockB[0x20] = {0};
char g_objectBlockC[32] = {0};
char g_worldTitle[12] = {0};
SoundNameSrc g_tableSource[44] = {
        {11, 80, 1, -1}, {10, 80, 1, -1}, {60, 80, 1, -1}, {201, 10, 1, -1}, {109, 80, -1, -1}, {108, 80, -1, -1},
        {100, 80, -1, -1}, {101, 80, -1, -1}, {107, 80, -1, -1}, {99, 80, -1, -1}, {60, 80, -1, -1}, {71, 80, -1, -1},
        {1, 80, -1, -1}, {58, 80, -1, -1}, {64, 80, -1, -1}, {8, 80, -1, -1}, {183, 80, -1, -1}, {127, 80, -1, -1},
        {154, -1, -1, -1}, {135, 100, 1, -1}, {121, -1, 1, -1}, {98, 100, -1, -1}, {96, 80, -1, -1}, {158, 80, -1, -1},
        {162, 80, -1, -1}, {144, 100, -1, -1}, {177, 80, -1, -1}, {160, 80, -1, -1}, {164, 80, -1, -1}, {147, 80, -1, -1},
        {172, 80, -1, -1}, {175, 80, -1, -1}, {179, 80, -1, -1}, {152, 0, -1, -1}, {200, 0, 1, -1}, {206, 80, 2, -1},
        {145, 80, 2, -1}, {146, 80, 2, -1}, {169, 80, 2, -1}, {161, 80, 2, -1}, {126, 80, 2, -1}, {195, 80, 2, -1},
        {196, 80, 2, -1}, {148, 100, 4, -1}};
AnimFolderTable g_folderTable = {-1, 0x3, 0xf0, 0xffff, 0xffff};
ViewRectBase g_viewRectBase = {{0, 0}, g_viewRectBaseTarget, g_viewRectBaseTargetB, g_viewRectBaseTargetC};
LayoutPoints g_layoutPoints = {0x1, 0, 0xbf800000, g_strX, g_objectBlockA[1], {0x28f, 0x28f}};
OrderRecord g_objectKindTargetTarget[10] = {{14, 7, {17, 16, 16, 17, 17, 16, 16}}, {19, 1, {14, 0, 0, 0, 0, 0, 0}}, {25, 4, {19, 22, 14, 23, 0, 0, 0}}, {26, 4, {19, 23, 22, 14, 0, 0, 0}}, {27, 4, {19, 14, 23, 22, 0, 0, 0}}, {23, 6, {16, 22, 14, 23, 17, 23, 0}}, {22, 5, {17, 22, 14, 16, 17, 0, 0}}, {16, 3, {22, 23, 23, 0, 0, 0, 0}}, {17, 3, {22, 23, 22, 0, 0, 0, 0}}, {10, 1, {14, 0, 0, 0, 0, 0, 0}}};
KindOrderLists g_kindPairsTarget = {
        .forKind1 = {{1, 5, {19, 1, 2, 3, 4, 0, 0}}, {2, 5, {7, 8, 4, 19, 19, 0, 0}}, {3, 4, {7, 8, 19, 19, 0, 0, 0}}, {4, 4, {8, 7, 8, 19, 0, 0, 0}}, {19, 7, {3, 2, 8, 4, 1, 3, 8}}, {0, 7, {0, 1, 2, 3, 4, 4, 19}}, {24, 2, {7, 8, 0, 0, 0, 0, 0}}, {25, 3, {19, 2, 7, 0, 0, 0, 0}}, {7, 3, {20, 1, 8, 0, 0, 0, 0}}, {8, 5, {19, 1, 2, 3, 4, 0, 0}}, {27, 3, {19, 8, 7, 0, 0, 0, 0}}, {10, 3, {7, 7, 4, 0, 0, 0, 0}}, {26, 2, {3, 1, 0, 0, 0, 0, 0}}},
        .forKind3 = {{0, 1, {0, 0, 0, 0, 0, 0, 0}}},
        .forKind4 = {{0, 4, {2, 19, 3, 8, 0, 0, 0}}, {2, 4, {2, 19, 0, 3, 0, 0, 0}}, {3, 4, {2, 0, 19, 0, 0, 0, 0}}, {19, 3, {2, 0, 8, 0, 0, 0, 0}}, {8, 4, {2, 19, 3, 0, 0, 0, 0}}, {10, 1, {19, 0, 0, 0, 0, 0, 0}}},
        .kind4Unreached = {0, 0, {12, 1, 12, 0, 0, 0, 0}},
        .forKind2 = {{2, 2, {7, 13, 0, 0, 0, 0, 0}}, {7, 3, {13, 2, 13, 0, 0, 0, 0}}, {13, 3, {13, 2, 13, 0, 0, 0, 0}}},
        .forKind9 = {{0, 7, {0, 1, 2, 3, 4, 4, 4}}, {1, 6, {0, 1, 2, 3, 4, 4, 0}}, {2, 4, {7, 8, 4, 4, 0, 0, 0}}, {3, 4, {7, 8, 4, 4, 0, 0, 0}}, {4, 3, {5, 5, 8, 0, 0, 0, 0}}, {19, 7, {3, 2, 8, 4, 1, 3, 8}}, {5, 2, {7, 8, 0, 0, 0, 0, 0}}, {6, 1, {6, 0, 0, 0, 0, 0, 0}}, {7, 5, {0, 1, 2, 8, 4, 0, 0}}, {8, 6, {0, 1, 2, 3, 4, 4, 0}}, {9, 3, {0, 8, 7, 0, 0, 0, 0}}, {10, 4, {7, 7, 4, 4, 0, 0, 0}}},
        .forKind9Last = {11, 1, {3, 0, 0, 0, 0, 0}},
    };
AnimPairState g_fontPanelState[2] = {0};
ScreenRect g_fontPanelOut[2] = {0};
Emitter g_initBlocks[9] = {0};
uint8_t g_linkHead[56] = {0};
Formation g_groupNames[32] = {0};
Formation g_groupRows[16] = {0};
AnimFolderEntry g_folderEntries[96] = {0};
SoundName g_soundQueue[1200] = {0};
PathRecord g_planeRecords[64] = {0};
SoundFileName g_nameEntriesB[256] = {0};
uint8_t g_crtStdinBuffer[0x1000] = {0};
void * g_viewRectBaseTargetC[40] = {(uint8_t *)&g_screen.rect, 0, 0, 0, 0, (uint8_t *)&g_screen.rect, 0, 0, 0, 0, (uint8_t *)&g_screen.rect, 0, 0, 0, 0, (uint8_t *)&g_screen.rect, 0, 0, 0, 0, (uint8_t *)&g_screen.rect, 0, 0, 0, 0, (uint8_t *)&g_screen.rect, 0, 0, 0, 0, (uint8_t *)&g_screen.rect, 0, 0, 0, 0, (uint8_t *)&g_screen.rect, 0, 0, 0, 0};
uint8_t g_viewRectBaseTargetB[32] = {0};
uint8_t g_viewRectBaseTarget[32] = {0};
void * g_timerObjectsTargetDTargetB[8] = {0};
void * g_timerObjectsTargetBTarget[8] = {0};
void * g_timerObjectsTargetCTargetB[8] = {0};
void * g_panelMenuStacks[6][8] = {0};
