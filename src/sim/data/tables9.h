/* Small tables and flags of the game code: animation bones, world file tags, chunk tags (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_TABLES9_H
#define HG_SIM_DATA_TABLES9_H


#include <stdint.h>

extern char g_animBoneIds[4][0x20];  /* four 0x20-byte bone names (8 letters used) (was 0x101316b8) */
extern uint32_t g_animBoneRashOn;  /* the RASH bone follows the animation (was 0x10131738) */
extern float g_quatIdentity[4];  /* (0, 0, 0, 1) (was 0x10131740) */
extern char g_animNames[3][22][12];  /* 12-byte names, 22 per group (was 0x10131954) */
/* the dismounts' animation names: [soldier kind][movement], 12 bytes each (was 0x10131d20) */
extern const char g_dismountAnimNames[3][16][12];
typedef char DismountAnimNamesSize[sizeof(g_dismountAnimNames) == 0x240 ? 1 : -1];
extern uint32_t g_chunkTags[10];  /* the ten chunk kinds the chunk statistics count (was 0x10134f80) */
extern uint32_t g_tagPofChunk;  /* "POF_" as a word (was 0x101352e4) */
typedef struct WorldChunks {
    void *names[74];  /* the names of the world chunk kinds */
    uint32_t after[2];  /* read as names 74 and 75 */
    uint32_t tags[97];  /* the world file chunk tags ("BWD", "REV", "DTBL", ...; 11 "STBL", 50 "INCL", 51 "GRP", 52 "GPS") */
} WorldChunks;
extern const WorldChunks g_worldChunks;  /* (was 0x101348b8) */
extern void * g_keyNames[125];  /* the keys' names (was 0x10143808) */
extern void * g_fileExtensions[54];  /* the file kinds' extensions (was 0x1014ceb4) */
/* the file kinds: index into g_fileExtensions (its initializer in data/tables9.c gives the order; the entries
   from 27 on are the lower-case names) */
enum {
    FX_WAV = 0,
    FX_XEL = 1,
    FX_XYC = 2,
    FX_SHP = 3,
    FX_FONT = 4,
    FX_MENU = 5,
    FX_DISP = 6,
    FX_XMID = 7,
    FX_COL = 8,
    FX_TABL = 9,
    FX_WTB = 10,
    FX_TEXT = 11,
    FX_X3DI = 12,
    FX_MGI = 13,
    FX_HDI = 14,
    FX_CPIT = 15,
    FX_VPT = 16,
    FX_MPIT = 17,
    FX_BWD = 18,
    FX_VER = 19,
    FX_AIT = 20,
    FX_MEK = 21,
    FX_TBL = 22,
    FX_MUS = 23,
    FX_GIF = 24,
    FX_NTXT = 25,
    FX_PCX = 26,
    FX_SFL = 27,
    FX_XEL_12 = 28,
    FX_XYC_12 = 29,
    FX_SHP_12 = 30,
    FX_FNT = 31,
    FX_DLL = 32,
    FX_DLLB = 33,
    FX_XMI = 34,
    FX_COL_12 = 35,
    FX_TBL_12 = 36,
    FX_WTB_12 = 37,
    FX_XXT = 38,
    FX_X3DI_12 = 39,
    FX_MGI_12 = 40,
    FX_HDI_12 = 41,
    FX_CPI = 42,
    FX_VPI = 43,
    FX_PIT = 44,
    FX_BWD_12 = 45,
    FX_AIT_12 = 46,
    FX_MEK_12 = 47,
    FX_LUM = 48,
    FX_MUS_12 = 49,
    FX_GIF_12 = 50,
    FX_TXT = 51,
    FX_PCX_12 = 52,
    FX_LUT = 53,
};
/* the extension of a file kind, as the dword the code passes */
#define FILE_EXT32(k) ((uint32_t)(uintptr_t)g_fileExtensions[(k)])
/* the same extension as a pointer (no dword round trip where the code wants the text) */
#define FILE_EXT(k) ((const char *)g_fileExtensions[(k)])
extern char g_fileExtWAV[4];  /* WAV (was 0x1014cf90) */
extern char g_fileExtXEL[4];  /* XEL (was 0x1014cf94) */
extern char g_fileExtXYC[4];  /* XYC (was 0x1014cf98) */
extern char g_fileExtSHP[4];  /* SHP (was 0x1014cf9c) */
extern char g_fileExtFONT[8];  /* FONT (was 0x1014cfa0) */
extern char g_fileExtMENU[8];  /* MENU (was 0x1014cfa8) */
extern char g_fileExtDISP[8];  /* DISP (was 0x1014cfb0) */
extern char g_fileExtXMID[8];  /* XMID (was 0x1014cfb8) */
extern char g_fileExtCOL[4];  /* COL (was 0x1014cfc0) */
extern char g_fileExtTABL[8];  /* TABL (was 0x1014cfc4) */
extern char g_fileExtWTB[4];  /* WTB (was 0x1014cfcc) */
extern char g_fileExtTEXT[8];  /* TEXT (was 0x1014cfd0) */
extern char g_fileExt3DI[4];  /* 3DI (was 0x1014cfd8) */
extern char g_fileExtMGI[4];  /* MGI (was 0x1014cfdc) */
extern char g_fileExtHDI[4];  /* HDI (was 0x1014cfe0) */
extern char g_fileExtCPIT[8];  /* CPIT (was 0x1014cfe4) */
extern char g_fileExtVPT[4];  /* VPT (was 0x1014cfec) */
extern char g_fileExtMPIT[8];  /* MPIT (was 0x1014cff0) */
extern char g_fileExtBWD[4];  /* BWD (was 0x1014cff8) */
extern char g_fileExtVER[4];  /* VER (was 0x1014cffc) */
extern char g_fileExtAIT[4];  /* AIT (was 0x1014d000) */
extern char g_fileExtMEK[4];  /* MEK (was 0x1014d004) */
extern char g_fileExtTBL[4];  /* TBL (was 0x1014d008) */
extern char g_fileExtMUS[4];  /* MUS (was 0x1014d00c) */
extern char g_fileExtGIF[4];  /* GIF (was 0x1014d010) */
extern char g_fileExtNTXT[8];  /* NTXT (was 0x1014d014) */
extern char g_fileExtPCX[4];  /* PCX (was 0x1014d01c) */
extern char g_fileExtSfl[8];  /* .sfl (was 0x1014d020) */
extern char g_fileExtXel[8];  /* .xel (was 0x1014d028) */
extern char g_fileExtXyc[8];  /* .xyc (was 0x1014d030) */
extern char g_fileExtShp[8];  /* .shp (was 0x1014d038) */
extern char g_fileExtFnt[8];  /* .fnt (was 0x1014d040) */
extern char g_fileExtDll[8];  /* .dll (was 0x1014d048) */
extern char g_fileExtDllB[8];  /* .dll (was 0x1014d050) */
extern char g_fileExtXmi[8];  /* .xmi (was 0x1014d058) */
extern char g_fileExtCol[8];  /* .col (was 0x1014d060) */
extern char g_fileExtTbl[8];  /* .tbl (was 0x1014d068) */
extern char g_fileExtWtb[8];  /* .wtb (was 0x1014d070) */
extern char g_fileExtXxt[8];  /* .xxt (was 0x1014d078) */
extern char g_fileExt3di[8];  /* .3di (was 0x1014d080) */
extern char g_fileExtMgi[8];  /* .mgi (was 0x1014d088) */
extern char g_fileExtHdi[8];  /* .hdi (was 0x1014d090) */
extern char g_fileExtCpi[8];  /* .cpi (was 0x1014d098) */
extern char g_fileExtVpi[8];  /* .vpi (was 0x1014d0a0) */
extern char g_fileExtPit[8];  /* .pit (was 0x1014d0a8) */
extern char g_fileExtBwd[8];  /* .bwd (was 0x1014d0b0) */
extern char g_fileExtAit[8];  /* .ait (was 0x1014d0b8) */
extern char g_fileExtMek[8];  /* .mek (was 0x1014d0c0) */
extern char g_fileExtLum[8];  /* .lum (was 0x1014d0c8) */
extern char g_fileExtMus[8];  /* .mus (was 0x1014d0d0) */
extern char g_fileExtGif[8];  /* .gif (was 0x1014d0d8) */
extern char g_fileExtTxt[8];  /* .txt (was 0x1014d0e0) */
extern char g_fileExtPcx[8];  /* .pcx (was 0x1014d0e8) */
extern char g_fileExtLut[8];  /* .lut (was 0x1014d0f0) */

#endif
