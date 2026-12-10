/* Words, records and buffers of the game code (were HGSIM.DLL .data / .bss). */
#ifndef HG_SIM_DATA_RECORDS10_H
#define HG_SIM_DATA_RECORDS10_H

#include "pathrecord.h"
#include "emitter.h"
#include "vertex.h"
#include "palettefade.h"
#include "animslot.h"
#include "loadentry.h"
#include "looknode.h"
#include "dibheader.h"
#include "renderown.h"
#include "menustate.h"
#include "worldstate.h"
#include "missionstate.h"
#include "aistate.h"
#include "weaponstate.h"
#include "soundstate.h"
#include "fxstate.h"
#include "fxdata.h"
#include "viewstate.h"
#include "hudstate.h"
#include "../util/access.h"

#include <stdint.h>

#include "crtstream.h"
#include "aiprofile.h"
#include "logpalette.h"
#include "attach.h"
#include "transformnode.h"

#include "../view/screen_types.h"

typedef struct CopyBlock {
    int32_t ringRandomAt;
    int32_t ringNoiseAt;
    int32_t ringRandomAtB;
    uint32_t ringNoiseAtB;
    uint8_t pad10[0x4];
    uint8_t copyEntries[552];  /* 0x16-byte (value, 9-byte text, 9-byte text) entries */
    struct NodeCopy *spawnRecords[26];
} CopyBlock;
extern CopyBlock g_copyBlock;  /* (was 0x1017cd38) */
typedef struct FxFades {
    int32_t top;  /* the free list top */
    uint8_t pad04[0x4];
    uint8_t fade15[16];
    uint8_t fade16[16];
    uint8_t fadeDe[8];
    uint8_t fade17[8];
} FxFades;
typedef char FxFadesSize[sizeof(FxFades) == 0x38 ? 1 : -1];
struct NameNode;
extern FxFades g_fxFades;                     /* (was 0x10215ae8) */
extern int32_t g_callIds[103];  /* ids by slot (w5z_calls) (was 0x1012da40) */
extern uint32_t g_soundDistances[10];  /* the sound distance words by `which` (Sound_PlayNamedSlot) (was 0x1012df30) */
extern struct ActionSet * g_tableDefaults[12];  /* copied to g_tableValues (was 0x101302e8) */
extern const AiProfile *g_actionRecordsAt;                 /* the 0x1c-byte action records (was 0x10130cd4) */
extern int16_t g_slotTable1[16][2];  /* slot selection table (Unit_SetActionSet) (was 0x10130cd8) */
extern int16_t g_slotTable3[16][2];  /* (was 0x10130d18) */
extern int16_t g_slotTable6[16][2];  /* (was 0x10130d58) */
extern int16_t g_slotTable2[16][2];  /* (was 0x10130d98) */
extern int16_t g_slotTable4[16][2];  /* (was 0x10130dd8) */
extern int16_t g_slotTable5[16][2];  /* (was 0x10130e18) */
extern uint32_t g_restoreObjects;  /* (was 0x101355b8) */
extern int32_t g_iniSectionPos;  /* (was 0x1013f10c) */
extern uint32_t g_quatNext[3];  /* 1, 2, 0 (was 0x10144cd8) */
extern float g_moveHeightLimit;  /* set from the world file (World_ReadFile) (was 0x101453bc) */
extern float g_moveSlopeLimit;  /* set from the world file (World_ReadFile) (was 0x101453c0) */
extern int32_t g_loadTimer;  /* (was 0x10149948) */
extern LogPalette g_gdiPalette;  /* the window's GDI palette (data/logpalette.h) (was 0x1014ab20) */
extern void * g_menuTextureModeList[4];  /* routine 0, count 2, the two texts (affine, perspective) (was 0x1014b9e0) */
extern uint8_t g_readoutRanks[127];  /* 0x1d-byte rank rows (+0 limit, +4 range) for ranks 0..4 (every user clamps) (was 0x1014be6d) */
extern uint32_t g_hudMapSaved;  /* (was 0x1014bef4) */
extern int32_t g_depthFar;  /* (was 0x1014befc) */
extern int32_t g_depthRange;  /* (was 0x1014bf00) */
/* The base view record (1.2 data, five dwords): a point (Screen_Refresh scales it in place through g_viewRectAt) and
   three pointers no code of the port reads. */
typedef struct ViewRectBase {
    ScreenPoint point;          /* +0x0 */
    uint8_t *at08;              /* +0x8 */
    uint8_t *at0c;              /* +0xc */
    void *at10;                 /* +0x10 */
} ViewRectBase;
/* The layout record (1.2 data, seven dwords): View_LayoutAll scales its point in place through g_layoutPointsAt; the
   words before it are not read by the port. */
typedef struct LayoutPoints {
    int32_t at00;               /* +0x0: 1 */
    int32_t at04;               /* +0x4 */
    uint32_t at08;              /* +0x8: the bits of -1.0 */
    char *at0c;                 /* +0xc: "x" */
    char *at10;                 /* +0x10: the second readout text */
    ScreenPoint point;          /* +0x14 */
} LayoutPoints;
extern ViewRectBase g_viewRectBase;  /* the base view rectangle (was 0x1014bfd0) */
extern ViewRectBase *g_viewRectAt;  /* the view rectangle in use (was 0x1014bfe4) */
extern LayoutPoints g_layoutPoints;  /* (was 0x1014c050) */
extern LayoutPoints *g_layoutPointsAt;  /* (was 0x1014c06c) */
extern TexCoord g_polyTexCoordsA[4][3];  /* per type, a triangle's three (u, v) (was 0x1014cd30) */
extern TexCoord g_polyTexCoordsB[4][3];  /* (was 0x1014cd90) */
extern TexCoord g_polyTexCoordsC[4][4];  /* per type, a quad's four (u, v) (was 0x1014cdf0) */
extern uint32_t g_archiveCache;  /* (was 0x1014cf8c) */
extern uint32_t g_sortArenaBytes;  /* (was 0x1014d1a4) */
extern uint32_t g_nodeShade;  /* (was 0x1014d1a8) */
extern uint32_t g_modelLoaded;  /* (was 0x1015084c) */
extern OrderTable g_kindPairs[11];  /* the order table per unit kind (data/aiprofile.h; was 0x10151ae0) */
extern OrderTable g_objectKindDefault;  /* (was 0x10151b38) */
extern OrderTable g_actionKindPairs[8];        /* the action profiles' order tables (was g_strEmptyL, 0x10151b48: not a text); 1.2's copy is g_blockActionOrders */
extern OrderTable g_objectKindTarget;  /* (was 0x10151b40) */
extern uint32_t g_keyToggle;  /* (was 0x10152414) */
extern uint32_t g_effectMode;  /* (was 0x10152418) */
extern int32_t g_rotateSteps[4];  /* (was 0x10154ffc) */
extern uint32_t g_crtErrnoMap[90];  /* (OS error, errno) pairs (was 0x101599e0) */
extern CrtStream g_crtIob[20];  /* the static streams: [0] stdin, [1] stdout, [2] stderr (was 0x10159b48) */
extern uint8_t g_crtStdinBuffer[0x1000];  /* stdin's buffer (was 0x10ac3ba0) */
extern uint8_t g_crtBadHandle[8];  /* the handle entry used for handle -1 (handle word, flags at +4) (was 0x10159dc8) */
extern uint32_t g_selectFlags[16];              /* a word per unit (was 0x1015d120) */
extern uint32_t g_soundSetupDone;  /* (was 0x1015d530) */
extern char g_worldTitle[12];  /* (was 0x1015daf0) */
extern const char *g_worldNameAt;                  /* (was 0x1015dafc) */
extern char g_hudLine[40];  /* (was 0x1015dba0) */
extern uint32_t g_refreshStep;  /* (was 0x1015e9cc) */
extern char g_screenshotText[136];              /* (was 0x1015e9e0) */
extern uint32_t g_soundOn;  /* (was 0x1015ea7c) */
extern int32_t g_entryCount;  /* (was 0x1015ea80) */
extern uint32_t g_entriesReady;  /* (was 0x1015ea84) */
extern int32_t g_screenshotNumber;  /* (was 0x1015f150) */
extern uint32_t g_animBusy;  /* (was 0x1015f3a8) */
extern struct NameNode * g_listBlock;  /* (was 0x1015f3b0) */
extern char g_iniLine[136];  /* (was 0x1015f3b8) */
extern char g_iniKey[4];  /* (was 0x1015f440) */
extern char g_iniValue[4];  /* (was 0x1015f444) */
extern char g_errorTextB[256];  /* (was 0x1015f468) */
extern uint32_t g_gdiWindow;  /* (was 0x1017b35c) */
extern uint32_t g_ddrawSurfaceA;  /* (was 0x1017b7c8) */
extern uint32_t g_ddrawSurfaceB;  /* (was 0x1017b7cc) */
extern uint32_t g_ddrawSurfaceC;  /* (was 0x1017b7d0) */
extern uint32_t g_ddrawSurfaceD;  /* (was 0x1017b7d4) */
extern uint32_t g_ddrawShown;  /* (was 0x1017b7d8) */
extern void * g_radarPane;  /* (was 0x1017cca0) */
extern uint32_t g_hudLabelAt;  /* (was 0x1017e5f4) */
extern uint32_t g_hudTextAt;  /* (was 0x1017e5f8) */
extern PaletteFade g_paletteFrom;  /* the palette fade, data/palettefade.h (was 0x1017e620) */
extern PaletteRange g_paletteRange;  /* the colour range, data/palettefade.h (was 0x1017e640) */
extern uint32_t g_keep650;  /* (was 0x1017e650) */
extern struct ModelObject * g_lookObject;  /* (was 0x1017e678) */
extern uint32_t g_stateOffset;  /* (was 0x1017e6a8) */
extern const char * g_cmdOwnSide;  /* (was 0x1017e6b0) */
extern const char * g_cmdOtherSide;  /* (was 0x1017e6b4) */
extern MltRecord * g_listBlockA;  /* (was 0x1017e6bc) */
extern TltRecord * g_listBlockB;  /* (was 0x1017e6c0) */
extern uint32_t g_lookListLoaded;  /* (was 0x1017e6c4) */
extern uint32_t g_lookListLoadedB;  /* (was 0x1017e6c8) */
extern void * g_lookItems[28];  /* the material hash: lists by first letter A..Z, the rest at 0x1a (Look_Find), filled by W8z_LoadList (was 0x1017e6d0) */
extern char * g_crtEnvAt;  /* (was 0x1017e8f4) */
extern uint32_t g_crtErrorMode;  /* (was 0x1017e8fc) */
extern uint32_t g_crtAppType;  /* (was 0x1017e900) */
extern Emitter g_initBlocks[9];  /* the 9 emitters (1.2 Emitter_InitAll: cmp 9 / imul 0x80c) (was 0x10180a00) */
extern uint32_t g_selectWords[8];  /* (was 0x101853c0) */
extern LoadEntry g_loadEntries[127];  /* data/loadentry.h: row * 16 + i (was 0x10199464) */
extern uint32_t g_loadWords[3];  /* (was 0x1019a070) */
extern uint32_t g_deferredLimit;  /* (was 0x101a1160) */
extern int32_t g_nodeUsed;  /* (was 0x101a1168) */
extern TransformNode g_nodeRecords[32];  /* data/transformnode.h (was 0x101a1180) */
extern uint32_t g_nodeSlotLinks[33];  /* (was 0x101c421c) */
extern AttachItem g_listItems[64];  /* data/attach.h (was 0x101c57e0) */
extern int32_t g_noiseTable[128];  /* (was 0x101cfce0) */
extern int32_t g_randomTable[127];  /* (was 0x101cffc0) */
extern char g_objectBlockB[0x20];  /* (was 0x101d02a0) */
extern char g_objectBlockA[2][0x20];  /* two readout texts (was 0x101d02c0; a third row was the second view's saved pane) */
extern char g_objectBlockC[32];  /* a readout text (was 0x101d0340; its last 20 bytes were the first view's saved pane: g_viewSavedPane) */
extern uint32_t g_blitResult;  /* (was 0x103729c4) */
extern uint32_t g_ddrawResult;  /* (was 0x10372b94) */
extern int32_t g_gdiResult;  /* (was 0x10372d8c) */
extern uint32_t g_netReceiveSize;  /* (was 0x10372d98) */
extern uint8_t g_linkHead[56];  /* the link list head record (was 0x109b6880) */
/* the 16 group rows of 0x74 bytes (+0x10, +0x30, +0x50 per index) (was 0x109b8420). The original also reached row
   0's +0x50 as 0x109b8470 */
extern uint8_t g_palette2D[768];  /* (was 0x109b8c00) */
extern uint8_t g_volumeTables[16][0x40];  /* per volume, 0x40 levels (was 0x109b9080) */
extern DibHeader g_bitmapHeader;  /* data/dibheader.h (was 0x109e38c0) */
extern struct ModelObject * g_rayNode;  /* (was 0x109e8230) */
extern ScreenRect g_panelRects2[30];  /* 30 rectangles (was 0x109e8660) */
extern uint8_t g_cmdlineText[2];  /* (was 0x109e8afe) */
extern int32_t g_recordsNext;  /* (was 0x109f4228) */
extern AnimEntry g_recordsA[78];  /* 0x18-byte records (was 0x109f4240) */
extern PathRecord g_planeRecords[64];  /* 0x744-byte records (was 0x10a00040) */
extern AnimEntry g_recordsB[78];  /* (was 0x10a1e340) */
extern AnimSlot g_loaderSlots[128];  /* 0x320-byte slots (was 0x10a1eaa0) */
extern AnimEntry g_recordsC[78];  /* (was 0x10a382e0) */
extern const struct ActionSet * g_tableValues[13];  /* word 0 cleared on its own; Unit_SetActionSet indexes all of them (was 0x10a38a40) */
extern uint16_t g_callCounter[2];  /* (was 0x10a38a74) */
extern struct ActionItem * g_actionStates[25][6];  /* per unit number (at most 25: 1.2 World_ReadFile caps at 0x19), its open actions ended by 0 (was 0x10a38a80) */
extern void * g_panelMenuStacks[6][8];  /* the menu stacks (8 menus each) of g_timerObjectsTarget's six panels (data/textpanels.h) */
extern int32_t g_nameEntryCount;  /* (was 0x10a38de0) */
extern uint8_t * g_crtHandleBlocks[64];  /* (was 0x10ac3720) */
extern uint32_t g_crtHandleCount;  /* (was 0x10ac385c) */
extern void ** g_crtStreams;  /* (was 0x10ac3860) */
extern int32_t g_crtStreamCount;  /* (was 0x10ac4ba0) */
extern const char * g_crtCommandLine;  /* (was 0x10ac4ba4) */
extern AiProfile g_actionRecordsAtTarget[10];   /* the action profiles (was 0x10130bd0: 9 records and two more words, 0 and 8, kept as the start of a 10th) */
extern uint8_t g_viewRectBaseTarget[32];  /* pointed at by g_viewRectBase (was 0x1017cc80) */
extern uint8_t g_viewRectBaseTargetB[32];  /* pointed at by g_viewRectBase (was 0x1017cc60) */
extern void * g_viewRectBaseTargetC[40];  /* pointed at by g_viewRectBase (was 0x1014bf30) */
extern KindOrderLists g_kindPairsTarget;  /* the lists of g_kindPairs (data/aiprofile.h; was 0x10151830) */
extern OrderRecord g_objectKindTargetTarget[10];  /* the list of g_objectKindTarget (was 0x10151778) */
extern void * g_timerObjectsTargetBTarget[8];  /* pointed at by g_timerObjectsTargetB (was 0x1096fba0) */
extern void * g_timerObjectsTargetCTargetB[8];  /* pointed at by g_timerObjectsTargetC (was 0x109afb80) */
extern void * g_timerObjectsTargetDTargetB[8];  /* pointed at by g_timerObjectsTargetD (was 0x10198fa0) */

#include "viewlayout.h"     /* the view layouts (were g_objectBlock1Target / 1 / 2 / 3, g_viewModeLayouts) */

#include "callslots.h"      /* g_callSlotStates */
#include "unitactions.h"    /* g_actionSets */
#include "textpanels.h"     /* the text panels (g_timerObjects) */
/* per language the status font and the HUD font names (9 bytes each), then the two panels the fonts' widgets use
   (the panels' +0x124 call words, g_cockpit.call124, point at their pairs) (was 0x101380a0) */
/* what the fonts' two panels' pairs write and keep (were the byte blocks g_languageFontsTarget / TargetB) */
extern ScreenRect g_fontPanelOut[2];
extern AnimPairState g_fontPanelState[2];
typedef struct LanguageFonts {
    char names[2][2][9];        /* per language (0 / 1): its status font and its HUD font (1.2: one 9-byte name every 9 bytes) */
    uint8_t spare[4];
    ViewPanel panels[2];
} LanguageFonts;
extern LanguageFonts g_languageFonts;

#endif
