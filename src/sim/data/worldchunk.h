/* The chunks of a world file (.WLD / the nested PITF / VPTF files), as World_ReadFile's W15_Chunk reads them. Each
   chunk starts with its tag and size; the fields after them are named
   from what the loader does with them (atNNN: not read). Packed: the files put 32-bit values at odd offsets. Each
   layout is checked below; the loader holds a chunk as bytes and views it through WCHUNK(c, Type). */
#ifndef HG_SIM_DATA_WORLDCHUNK_H
#define HG_SIM_DATA_WORLDCHUNK_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct WcHead {
    uint32_t tag;               /* +0x0: g_worldChunks.tags[n] */
    uint32_t size;              /* +0x4: of the whole chunk */
} WcHead;

/* tags[1]: the file header (its version, byte-swapped, must not be older than the game's version tag) */
typedef struct WcVersion {
    WcHead head;
    uint32_t version;           /* +0x8 */
} WcVersion;

/* tags[2]: the chunk counts added to g_chunkCounts, and the byte total added to g_chunkBytes */
typedef struct WcCounts {
    WcHead head;
    uint16_t counts[8];         /* +0x8 */
    uint32_t bytes;             /* +0x18 */
} WcCounts;

/* PLNT: the planet. The no* words are 0 to turn the thing on. */
typedef struct WcPlnt {
    WcHead head;
    int32_t gravity;            /* +0x8: 16.16, times g_world0Point0296 (the network game's own value wins) */
    uint32_t at00c;
    uint32_t yearDays;          /* +0x10 */
    uint32_t dayLength;         /* +0x14: 0 means 1 */
    uint32_t at018, at01c, at020;
    uint32_t temperature;       /* +0x24 (the network game's own value wins) */
    int32_t heightLimit;        /* +0x28: g_moveHeightLimit when > 0 */
    uint32_t depthFar;          /* +0x2c: with depthOffset, set when either is not 0 */
    uint32_t depthOffset;       /* +0x30 */
    int32_t slopeLimit;         /* +0x34: 16.16, g_moveSlopeLimit when > 0 */
    uint32_t noDayKey;          /* +0x38 */
    uint32_t shadeByLevel;      /* +0x3c */
    uint32_t noEffectCamera;    /* +0x40 */
    uint32_t noSky;             /* +0x44 */
    uint32_t noGround;          /* +0x48 */
    uint32_t noHorizon;         /* +0x4c */
} WcPlnt;

/* DAYS (tags[6]) */
typedef struct WcDays {
    WcHead head;
    uint32_t at008;
    int16_t dayLimit;           /* +0xc */
} WcDays;

/* tags[10]: the sky's phase and the day count */
typedef struct WcSky {
    WcHead head;
    uint32_t at008, at00c;
    uint32_t skyPhase;          /* +0x10 (the network game's own value wins) */
    int16_t dayCount;           /* +0x14 */
} WcSky;

/* LITE: the sun. 999999 three times: no lights; 0xd9038 three times: no lights, but always lit. */
typedef struct WcLite {
    WcHead head;
    uint32_t at008, at00c;
    int32_t light[3];           /* +0x10: the light direction */
    uint16_t cameraWord;        /* +0x1c: the camera's +0x2a */
    uint16_t lightOn;           /* +0x1e: g_mainCamera.lightOn (the direction is normalised when set) */
    uint32_t falloff;           /* +0x20: g_renderOptions.lightFalloff (effects held when > 0) */
} WcLite;

/* VWSP: the view rects, (size - 8) / 0x20 file records right after the 8-byte header, at most 8. They are decoded
   with the chunk reader (world/wc_reader.h) into WcViewRect, below the packed structs (1.2 read the dword +0x8 as their
   address). */
#define WC_VIEW_RECT_FILE_SIZE 0x20     /* slot, x, y, width, height, then 0xc unused bytes */

/* VWST: the main camera's start: position and the four rotation words (16.16) */
typedef struct WcVwst {
    WcHead head;
    int32_t x, y, z;            /* +0x8 */
    int32_t rot[4];             /* +0x14 */
} WcVwst;

/* An object key and up to two small values (SCRG, GP: the gear kind, tags[18] / 32 / 39 / 41 / 42 / 43 / 46 / 60). */
typedef struct WcKey {
    WcHead head;
    int16_t key;                /* +0x8: World_AddOffset gives the object */
    int16_t value;              /* +0xa */
    int16_t value2;             /* +0xc */
} WcKey;

/* A key word, then a name that runs on, zero-ended, from +0xa (WC_TEXT) (PITF / VPTF: the nested file; tags[63..65]:
   titles). */
typedef struct WcName {
    WcHead head;
    uint16_t key;               /* +0x8 */
} WcName;

/* Up to nine 32-bit values (tags[22] / [23], tags[59]: near and far, tags[61]: the order, MLIT, CAMO). */
typedef struct WcInts {
    WcHead head;
    int32_t v[9];               /* +0x8 */
} WcInts;

/* GT: a game thing (g_slotTable, TGT) on the objects key0 / key1 */
typedef struct WcGt {
    WcHead head;
    int16_t key0, key1;         /* +0x8: -1 none */
    uint8_t at00c[0xc];
    int16_t count;              /* +0x18: < 0: negated, its low bit picks the kind; 32000: none */
    uint16_t flags;             /* +0x1a: the objective flags (World_WidenFlags) */
    uint16_t thingFlags;        /* +0x1c: the thing's flags */
    uint16_t at01e;
    char name[0x16];            /* +0x20 */
    char label[0x16];           /* +0x36 */
} WcGt;

/* NAVP: a nav point at a position */
typedef struct WcNavp {
    WcHead head;
    int32_t pos[3];             /* +0x8: transformed by Model_TransformPoint */
    int32_t value;              /* +0x14: 16.16, NavPoint.value14 */
    int16_t state;              /* +0x18 */
    uint16_t navFlags;          /* +0x1a */
    int16_t owner;              /* +0x1c */
    int16_t group;              /* +0x1e */
    uint16_t radius;            /* +0x20: in hundreds */
    uint16_t flags;             /* +0x22: the objective flags */
    char name[0x15];            /* +0x24 */
} WcNavp;

/* NAVO: a nav point on an object */
typedef struct WcNavo {
    WcHead head;
    uint16_t at008;
    int16_t key;                /* +0xa */
    int16_t radius;             /* +0xc */
    uint16_t flags;             /* +0xe: the objective flags */
} WcNavo;

/* TSK: a task routine (kind 0..5) every `interval`; the text from +0xe (WC_TEXT), "key;...", names its object */
typedef struct WcTsk {
    WcHead head;
    int16_t kind;               /* +0x8 */
    uint32_t interval;          /* +0xa */
} WcTsk;

/* POS / ROT: an object's position or angles */
typedef struct WcPlace {
    WcHead head;
    int16_t key;                /* +0x8 */
    int32_t x, y, z;            /* +0xa */
} WcPlace;

/* OBJ: an object placed in the world (World_PlaceObject; HGBT / HGXP build one as a 0x80-byte image on the stack) */
typedef struct WcObj {
    WcHead head;
    int16_t key;                /* +0x8 */
    int16_t parent;             /* +0xa: -1 none */
    int16_t kind;               /* +0xc */
    int32_t pos[3];             /* +0xe */
    int32_t angle[3];           /* +0x1a */
    int32_t scale[3];           /* +0x26 */
    uint16_t flags;             /* +0x32 */
    uint32_t colour;            /* +0x34 */
    int16_t count;              /* +0x38 */
    char name[0x46];            /* +0x3a: zero-ended; a file's chunk ends with its name */
} WcObj;

/* tags[66] (World_AddPlanePacket): a path of (size - 0x48) / 0x1c keys, at most 0x40, into g_planeRecords */
typedef struct WcPathKey {
    int32_t pos[3];             /* +0x0 */
    int32_t angle[3];           /* +0xc: pitch, heading, roll */
    uint32_t ticks;             /* +0x18 */
} WcPathKey;
typedef struct WcPath {
    WcHead head;
    char name[0x40];            /* +0x8 */
    WcPathKey keys[1];          /* +0x48: (size - 0x48) / 0x1c of them (WC_PATH_KEY) */
} WcPath;

/* GPS: a gear from its design */
typedef struct WcGps {
    WcHead head;
    uint16_t at008, at00a;      /* +0x8: zeroed with the names when a network game turns a tank into infantry */
    uint8_t group;              /* +0xc: 0..15 */
    uint8_t lead;               /* +0xd: 1 the group's leader */
    uint8_t state;              /* +0xe: 0 the player's own gear */
    uint8_t at00f;
    uint16_t words[8];          /* +0x10: the unit's +0x188 words */
    uint16_t flags;             /* +0x20: the objective flags */
    uint16_t unitFlags;         /* +0x22 */
    char design[9];             /* +0x24: the design file (8 characters) */
    char design2[9];            /* +0x2d: the second name (8 characters) */
    char name[0x16];            /* +0x36: the unit's name */
    char name2[0x16];           /* +0x4c */
} WcGps;
/* the object an HGBT / HGXP chunk places once per key (W15_PoolRecord copies it into a WcObj) */
typedef struct WcPool {
    int16_t kind;
    int32_t pos[3];             /* +0x2 */
    int32_t angle[3];           /* +0xe: 16.16 */
    int32_t scale[3];           /* +0x1a */
    uint16_t flags;             /* +0x26 */
} WcPool;

/* HGBT: objects placed from a pool, one per key, each given a shot slot (W15_Hgbt) */
typedef struct WcHgbt {
    WcHead head;
    uint16_t at008;
    int16_t slot;               /* +0xa: W15_ShotSlot's argument */
    uint16_t at00c;
    uint16_t keys[0x100];       /* +0xe */
    WcPool pool;                /* +0x20e */
    uint8_t at236[4];
    int16_t count;              /* +0x23a: the keys used */
    char name[1];               /* +0x23c: its name, 0-ended */
} WcHgbt;

/* HGXP: as HGBT, one word later, each object given a blast slot (W15_Hgxp) */
typedef struct WcHgxp {
    WcHead head;
    uint16_t at008;
    int16_t blastA;             /* +0xa: W15_BlastSlot's arguments */
    int16_t blastB;             /* +0xc */
    uint16_t at00e;
    uint16_t keys[0x100];       /* +0x10 */
    WcPool pool;                /* +0x210 */
    uint8_t at238[4];
    int16_t count;              /* +0x23c */
    char name[1];               /* +0x23e */
} WcHgxp;

#pragma pack(pop)

/* a VWSP view rect, decoded from its WC_VIEW_RECT_FILE_SIZE file bytes (world_read.c, Wc_ReadViewRect) */
typedef struct WcViewRect {
    int32_t slot;               /* g_viewRects index, 0..8 */
    uint32_t x, y;
    uint32_t width, height;
} WcViewRect;
typedef char WcPool_Size[sizeof(WcPool) == 0x28 ? 1 : -1];
typedef char WcHgbt_count_At[offsetof(WcHgbt, count) == 0x23a ? 1 : -1];
typedef char WcHgxp_count_At[offsetof(WcHgxp, count) == 0x23c ? 1 : -1];

#define WC_AT(type, member, off) typedef char type##_##member##_At[offsetof(type, member) == (off) ? 1 : -1]
WC_AT(WcCounts, bytes, 0x18);
WC_AT(WcPlnt, gravity, 0x8);
WC_AT(WcPlnt, yearDays, 0x10);
WC_AT(WcPlnt, temperature, 0x24);
WC_AT(WcPlnt, slopeLimit, 0x34);
WC_AT(WcPlnt, noHorizon, 0x4c);
WC_AT(WcDays, dayLimit, 0xc);
WC_AT(WcSky, skyPhase, 0x10);
WC_AT(WcSky, dayCount, 0x14);
WC_AT(WcLite, light, 0x10);
WC_AT(WcLite, cameraWord, 0x1c);
WC_AT(WcLite, falloff, 0x20);
WC_AT(WcVwst, rot, 0x14);
WC_AT(WcKey, value2, 0xc);
typedef char WcName_Size[sizeof(WcName) == 0xa ? 1 : -1];
WC_AT(WcInts, v, 0x8);
WC_AT(WcGt, count, 0x18);
WC_AT(WcGt, name, 0x20);
WC_AT(WcGt, label, 0x36);
WC_AT(WcNavp, value, 0x14);
WC_AT(WcNavp, radius, 0x20);
WC_AT(WcNavp, name, 0x24);
WC_AT(WcNavo, flags, 0xe);
WC_AT(WcTsk, interval, 0xa);
typedef char WcTsk_Size[sizeof(WcTsk) == 0xe ? 1 : -1];
WC_AT(WcPlace, x, 0xa);
WC_AT(WcPlace, z, 0x12);
WC_AT(WcObj, pos, 0xe);
WC_AT(WcObj, colour, 0x34);
WC_AT(WcObj, name, 0x3a);
typedef char WcObj_Size[sizeof(WcObj) == 0x80 ? 1 : -1];
WC_AT(WcPath, keys, 0x48);
typedef char WcPathKey_Size[sizeof(WcPathKey) == 0x1c ? 1 : -1];
WC_AT(WcGps, group, 0xc);
WC_AT(WcGps, words, 0x10);
WC_AT(WcGps, flags, 0x20);
WC_AT(WcGps, design, 0x24);
WC_AT(WcGps, design2, 0x2d);
WC_AT(WcGps, name, 0x36);
WC_AT(WcGps, name2, 0x4c);
#undef WC_AT

/* the chunk at c (the loader's byte pointer) as a `type` */
#define WCHUNK(c, type) ((type *)(void *)(c))
/* key j of a PATH chunk (past the one the struct declares) */
#define WC_PATH_KEY(c, j) ((const WcPathKey *)(const void *)((const uint8_t *)(c)->keys + (uint32_t)(j) * sizeof(WcPathKey)))
/* the text that follows a chunk struct (WcName, WcTsk) */
#define WC_TEXT(c) ((char *)((c) + 1))

#endif
