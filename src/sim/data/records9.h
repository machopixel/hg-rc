/* Record tables and buffers of the game code (were HGSIM.DLL .data / .bss; sizes up to the next known object where
   the code does not bound them). */
#ifndef HG_SIM_DATA_RECORDS9_H
#define HG_SIM_DATA_RECORDS9_H

#include "weapons.h"
#include "renderown.h"
#include "worldstate.h"
#include "filestate.h"
#include "missionstate.h"
#include "keynameset.h"
#include "fxstate.h"
#include "viewstate.h"
#include "panelslot.h"
#include "parttable.h"
#include "viewsaved.h"

#include <stdint.h>

/* a resource chunk's tag and size (Res_BuildSizes; 1.2 indexes the pairs by 8) */
typedef struct ChunkSize {
    uint32_t tag;
    uint32_t size;
} ChunkSize;

extern char g_panelSlotData2[256];  /* the second panel slot's text (was 0x101656c0) */
extern char g_panelSlotData[256];  /* the first panel slot's text (was 0x101657c0) */
extern uint8_t g_langCharPairs[16];  /* six (from, to) character pairs (was 0x10144220) */
extern void * g_langRecord;  /* the language record (was 0x10144230) */
extern void * g_slotPickObject;  /* the object the picked slot moves (was 0x1014bd88) */
extern ScreenPoint g_hudPoints[3];  /* the three screen sizes Screen_NearestMode picks from (was 0x1014d1b8) */
extern uint32_t g_hudItemsOwn;  /* kind-1 items of the own player drawn too (was 0x1014d1d8) */
extern int32_t g_nodeNext;  /* (was 0x101507f8) */
extern float g_nodeTransform[9];  /* scale, rotation, translation (was 0x10150800) */
extern uint32_t g_nodeTransformDefault[9];  /* (was 0x10150828) */
extern void * g_tarBlockAt;  /* the 0x200-byte tar block (was 0x10151ce4) */
extern uint32_t g_rangeInMetres;  /* toggled (was 0x10151cf8) */
extern int32_t g_chatTarget;  /* the order's target group, -2 none (was 0x10151d50) */
extern uint32_t g_sidePanelMode;  /* (was 0x10151d54) */
extern uint32_t g_readoutPending;  /* (was 0x1015da24) */
extern uint32_t g_readoutTime;  /* (was 0x1015da2c) */
extern char g_readoutText[16];  /* (was 0x1015da30) */
extern uint32_t g_modifierKeys[8];  /* (was 0x1015e650) */
extern uint32_t g_fullScreenBusy;  /* (was 0x1015e694) */
struct GfxImage;
extern struct GfxImage * g_paletteSource;  /* (was 0x1015e698) */
extern uint8_t g_displayPalette[768];  /* 256 (r, g, b) (was 0x1015e6a0) */
extern void * g_frameBuffer;  /* (was 0x1015e9a0) */
extern uint32_t g_renderMode;  /* (was 0x1015e9bc) */
extern uint32_t g_windowCoversDisplay;  /* (was 0x1015e9c0) */
extern int32_t g_displayWidth;  /* (was 0x1015e9c4) */
extern int32_t g_displayHeight;  /* (was 0x1015e9c8) */
extern uint32_t g_netLibrary;  /* the network library module (was 0x1015eb68) */
extern int32_t g_dayLimit;  /* (was 0x1015ebb4) */
extern int32_t g_dayCount;  /* (was 0x1015ebb8) */
extern uint32_t g_dayKeyHold;  /* (was 0x1015ebbc) */
/* a project file entry, one of g_projectFiles' 20-byte slots (ProjFile_FindEntry): its name and the next entry of
   its hash chain. 0x14 bytes on 32-bit; on 64-bit the link grows. */
typedef struct ProjFileEntry {
    char name[16];
    struct ProjFileEntry *next;
} ProjFileEntry;
#if UINTPTR_MAX == 0xffffffffu
typedef char ProjFileEntrySize[sizeof(ProjFileEntry) == 0x14 ? 1 : -1];
#endif
extern ProjFileEntry * g_projFileChains[101];  /* the project file hash chains (was 0x1017ad18) */
extern char g_projDirectory[256];  /* (was 0x1017aeb0) */
extern int32_t g_projFileCount;  /* (was 0x1017afb0) */
extern uint32_t g_resetWordA;  /* (was 0x1017d060) */
extern uint32_t g_resetWordB;  /* (was 0x1017d064) */
extern uint8_t g_tarBlock[512];  /* a tar header block (was 0x1017e2d0) */
/* the current tar member's header, parsed (Tar_ReadHeader); atNN: not set */
typedef struct TarStat {
    uint32_t gnu0;          /* +0x0: cleared */
    uint32_t at04;
    uint32_t mode;          /* +0x8: octal at +0x64 */
    uint32_t at0c;
    uint32_t uid;           /* +0x10: octal at +0x6c (not for ustar) */
    uint32_t gid;           /* +0x14: octal at +0x74 (not for ustar) */
    uint32_t at18;
    uint32_t size;          /* +0x1c: octal at +0x7c (was g_tarSize) */
    uint32_t at20;
    uint32_t mtime;         /* +0x24: octal at +0x88 */
} TarStat;
typedef char TarStatSize[sizeof(TarStat) == 0x28 ? 1 : -1];
extern TarStat g_tarStat;  /* (was 0x1017e4d0) */
extern char g_paletteNames[20][16];  /* 16-byte names; row 16 = the custom palette name, rows 16 / 17 = the special slots (was 0x10185620) */
extern uint32_t g_language;  /* the language's index (was 0x101c64f0) */
struct SceneNode;
extern char g_missionName[96];  /* (was 0x101c6520) */
/* the sine table (was 0x103719a0): 513 entries, 0..90 degrees, the last (0x103721a0) sin 90 = 1.0, which
   Trig_InitTables writes after its loop and Math_SinTable reads for angles near 90 (index 512) */
extern float g_sineTable[513];
extern int32_t g_slotsLast[25];  /* (was 0x109b8b60) */
extern uint8_t g_keyRepeatQueue[64];  /* (was 0x109b9480) */
typedef struct EntryBlock {
    uint32_t on;  /* the next time the sky phase is checked */
    uint32_t word;  /* 1: the next sky phase change is quick */
    uint8_t pad08[0x18];
    /* the 0x465 model entries (data/modelentry.h; 0x7e bytes each in 1.2, where the five pointers of an entry take 4
       bytes each) and two more bytes; the size is checked in modelentry.h */
    uint8_t table[0x465 * (0x7e + 5 * (sizeof(void *) - 4)) + 2];
} EntryBlock;
#if UINTPTR_MAX == 0xffffffffu
typedef char EntryBlockSize[sizeof(EntryBlock) == 0x229d8 ? 1 : -1];
#endif
extern EntryBlock g_entryBlock;  /* (was 0x109b9df8) */
extern uint16_t g_identityColours[512];  /* (was 0x109e38e8) */
extern WeaponCurve g_kindRecords[10];  /* 0xa8-byte records (was 0x10a3a600) */
extern uint32_t g_partKinds[17];  /* (was 0x10138d70) */
extern PartTable g_partTables[6];  /* per chassis: its part values and counts (was 0x10138db8) */
extern uint32_t g_pluginShown;  /* (was 0x1013a008) */
extern uint32_t g_pluginDriver;  /* (was 0x1013a00c) */
extern uint32_t g_pluginWord08;  /* (was 0x1013a010) */
extern uint32_t g_pluginViewport;  /* (was 0x1013a014) */
extern uint32_t g_pluginPick;  /* (was 0x1013a018) */
extern int32_t g_pluginIndex;  /* (was 0x1013a01c) */
extern int32_t g_volumeSaved;  /* (was 0x1013b98c) */
extern int32_t g_volumeScaled;  /* (was 0x1013b990) */
struct Unit;
extern struct Unit * g_units[32];  /* the units, by number (was 0x109e8b40); memory only */
extern void * g_cheatCodes[48];  /* (was 0x1013b380) */
/* g_cheatCodes as 16 entries: the code typed, the texts shown when it turns on / off
   (0 none; Cheat_DecodeTexts decodes them) */
typedef struct CheatCode {
    const char *code;
    const char *on;
    const char *off;
} CheatCode;
#if UINTPTR_MAX == 0xffffffffu   /* the 32-bit layout of g_cheatCodes (three texts per cheat) */
typedef char CheatCodeSize[sizeof(CheatCode) == 0xc ? 1 : -1];
#endif
#define CHEAT(i) (&((CheatCode *)(void *)g_cheatCodes)[(i)])
extern char g_cheatYZoxlDacikfclxkmcyors[24];  /* y\x7fzoxl\x7fdacikfclxkmcyors (was 0x1013b44c) */
extern char g_cheatCdFdoxhcfcSED[20];  /* Cd|\x7ffdoxhcfc~s*ED$ (was 0x1013b464) */
extern char g_cheatCdFdoxhcfcSELL[20];  /* Cd|\x7ffdoxhcfc~s*ELL$ (was 0x1013b478) */
extern char g_cheatCyoodlcxokdncyoodxkcdoooo[28];  /* cyoodlcxokdncyoodxkcdoooo (was 0x1013b48c) */
extern char g_cheatDfcgcOnKggeED[20];  /* _dfcgc~on*Kgge*ED$ (was 0x1013b4a8) */
extern char g_cheatDfcgcOnKggeELL[20];  /* _dfcgc~on*Kgge*ELL$ (was 0x1013b4bc) */
extern char g_cheatEoebbbfffooofffoooo[20];  /* eoebbbfffooofffoooo (was 0x1013b4d0) */
extern char g_cheatBokXkiacdmED[20];  /* Bok~*~xkiacdm*ED$ (was 0x1013b4e4) */
extern char g_cheatBokXkiacdmELL[20];  /* Bok~*~xkiacdm*ELL$ (was 0x1013b4f8) */
extern char g_cheatO[4];  /* }o (was 0x1013b50c) */
extern char g_cheatOIegcdmKIbkKmkcd[24];  /* ]o*iegcdm*k~*ibk*kmkcd$ (was 0x1013b510) */
extern char g_cheatC[4];  /* c~ (was 0x1013b528) */
extern char g_cheatCd[4];  /* cd (was 0x1013b52c) */
extern char g_cheatGzOY[12];  /* `\x7fgz`o~y (was 0x1013b530) */
extern char g_cheatXo[4];  /* xo (was 0x1013b53c) */
extern char g_cheatFcaoBoiegyKxhkhs[20];  /* fcao~boiegy~kxhkhs (was 0x1013b540) */
extern char g_cheatEd[4];  /* ed (was 0x1013b554) */
extern char g_cheatCgoIegzxoyycedAosOdkhfon[32];  /* ^cgo*iegzxoyyced*aos*odkhfon$ (was 0x1013b558) */
extern char g_cheatCgoIegzxoyycedAosNcykhfon[32];  /* ^cgo*iegzxoyyced*aos*ncykhfon$ (was 0x1013b578) */
extern char g_cheatH[4];  /* h\x7f (was 0x1013b598) */
extern char g_cheatHeDncdmYzboxoy[20];  /* He\x7fdncdm*yzboxoy$ (was 0x1013b59c) */
extern char g_cheatIx[4];  /* ix (was 0x1013b5b0) */
extern char g_cheatCdlcdcOGzOYED[24];  /* Cdlcdc~o*`\x7fgz`o~y*ED$ (was 0x1013b5b4) */
extern char g_cheatCdlcdcOGzOYELL[24];  /* Cdlcdc~o*`\x7fgz`o~y*ELL$ (was 0x1013b5cc) */
extern char g_cheatHobefngsmfexsfexs[20];  /* hobefngsmfexsfexs (was 0x1013b5e4) */
extern char g_cheatLxooOsoGenoEd[20];  /* lxoo'oso*geno*ed$ (was 0x1013b5f8) */
extern char g_cheatKZlch[8];  /* k`zlch (was 0x1013b60c) */
extern char g_cheatCgoOrzkdycedOdkhfon[24];  /* ~cgo*orzkdyced*odkhfon$ (was 0x1013b614) */
extern char g_cheatCgoOrzkdycedNcykhfon[28];  /* ~cgo*orzkdyced*ncykhfon$ (was 0x1013b62c) */
extern char g_cheatLf[4];  /* lf (was 0x1013b648) */
extern char g_cheatKEMxeZcdmOdkhfon[24];  /* K\x7f~eMxe\x7fzcdm*odkhfon$ (was 0x1013b64c) */
extern char g_cheatKEMxeZcdmNcykhfon[24];  /* K\x7f~eMxe\x7fzcdm*ncykhfon$ (was 0x1013b664) */
extern char g_cheatK[4];  /* }k (was 0x1013b67c) */
extern char g_cheatFokncdmXoiCifoOdkhfon[28];  /* Fokncdm*Xoi~cifo*odkhfon$ (was 0x1013b680) */
extern char g_cheatFokncdmXoiCifoNcykhfon[28];  /* Fokncdm*Xoi~cifo*ncykhfon$ (was 0x1013b69c) */
extern char g_cheatLxlxkKgokgokgokgoo[20];  /* lxlxk}kgokgokgokgoo (was 0x1013b6b8) */

#include "keynames.h"       /* g_langCharMaps (a packed struct), the key names */
#endif
