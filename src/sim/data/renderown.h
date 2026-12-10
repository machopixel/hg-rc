/* State of the render code that only src/sim/render uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. The fields the renderer shares with other parts
   are still in renderstate.h. */
#ifndef HG_SIM_DATA_RENDEROWN_H
#define HG_SIM_DATA_RENDEROWN_H

#include <stdint.h>

/* The light the polygons are shaded with (the Light_ functions, Render_PlaceLight). */
struct PointLight;
typedef struct Lighting {
    uint32_t scale;             /* starts as 0x80 (1.2 0x10118178) */
    float viewX;                /* the light's direction in view space; x starts as 1.0 (1.2 0x1011817c) */
    float viewY;                /* (1.2 0x10138cfc) */
    float viewZ;
    float originX;              /* (1.2 0x10138d04) */
    float originY;
    float originZ;
    uint32_t shade;             /* starts as 1 (1.2 0x10118194) */
    uint32_t colourR;           /* start as 0xff (1.2 0x10118198) */
    uint32_t colourG;
    uint32_t colourB;
    uint32_t level;             /* (1.2 0x10138cf8) */
    struct PointLight *list;    /* the lights (1.2 0x10138d14) */
    struct PointLight *listLast;
    uint32_t rotNoTranslate;    /* (1.2 0x107c276c) */
    float rotVector[3];         /* (1.2 0x107c2f80) */
} Lighting;

/* The pool of light slots (Light_Take, Light_Give, Light_ResetAll, Light_TickTimers). */
typedef struct LightPool {
    uint32_t count;             /* (1.2 0x107c2770) */
    uint32_t top;
    uint32_t owners[0x100];
    int32_t stack[0x100];
} LightPool;

/* The sky dome and the horizon (Sky_Load, Render_DrawSky, Render_PreloadFileTextures). The two texture
   pointers g_skyTexHandle / g_horizonTexHandle are in renderstate.h (the renderer reads one pointer through each). */
typedef struct SkyDome {
    float scale;                /* starts as 128.0 (1.2 0x1011f8c8) */
    float radius;               /* 40000.0 */
    float cell;                 /* 625.0 */
    float horizonTile;          /* 1.0 */
    float drift;                /* 128.0 */
    float speed;                /* 8.0 */
    float scroll;               /* (1.2 0x1014b9ac) */
    uint8_t *image;             /* (1.2 0x1014b9a8) */
    uint8_t *horizonImage;
    int32_t colourA;            /* (1.2 0x1018e548) */
    float fogStart;             /* starts as 1.0 (1.2 0x10118184) */
} SkyDome;

/* The time of day (Sky_SetupDay, Sky_Tick, Sky_SetPhase, Sky_SetNight). */
typedef struct DayCycle {
    int32_t time;               /* start as 43200, noon (1.2 0x1010b098) */
    int32_t timeStart;
    int32_t phaseQuick;         /* (1.2 0x10131400) */
    int32_t multiples[4];
    uint32_t flag;
} DayCycle;

/* The palette in use and its fade (Palette_SetBase, Palette_Fade, Palette_FadeStep, Palette_RestorePending). */
typedef struct PaletteUse {
    uint32_t active;            /* start as 0x10 (1.2 0x10124500) */
    uint32_t wanted;
    uint32_t index;             /* start as 0xffffffff */
    uint32_t previous;
    uint32_t base;              /* Palette_SetBase / Palette_SetOffset (1.2 0x1014d44c) */
    uint32_t hold;
    int32_t busy;
    uint32_t loaded;
} PaletteUse;

/* The polygon drawing's counters and sort position for the frame (Frame_Render, Render_DrawPolygon, the Scene_
   defer functions). */
struct ProjVertex;
struct SortEntry;
typedef struct PolyFrame {
    uint32_t count;             /* (1.2 0x1014b9c8) */
    uint32_t drawn;
    uint32_t drawnTotal;        /* (1.2 0x10189124) */
    uint32_t projCount;         /* (1.2 0x10188d18) */
    uint32_t projRejected;
    uint32_t projVertexTotal;
    uint32_t objectsDrawn;
    uint32_t objectCount;
    uint32_t sortedFirst;       /* (1.2 0x1014b9c4) */
    uint32_t sortedSecond;
    uint32_t sortedCount;
    struct ProjVertex **sortVertexNext;    /* (1.2 0x10188d14) */
    struct SortEntry *sortEntry;
    uint8_t projClipOr;         /* the clip flags of the polygon's vertices, or-ed and and-ed */
    uint8_t projClipAnd;
} PolyFrame;

/* Texture_Register's groups. */
typedef struct TextureGroups {
    uint32_t group;             /* (1.2 0x1012d3e0) */
    uint32_t groupRestart;
    uint32_t known;
} TextureGroups;

/* The two test images Render_GetTextureImage loads once. */
typedef struct TestImages {
    uint32_t word;              /* (1.2 0x1012d3fc) */
    void *alpha;
    void *beta;
} TestImages;

/* Slot16_ResetAll's sixteen slots. */
typedef struct PickSlots {
    uint32_t picked;            /* start as 0xffffffff (1.2 0x1011eea0) */
    uint32_t pickedValue;
    uint32_t index[16];         /* (1.2 0x1018eea0) */
    int32_t id[16];
} PickSlots;

extern Lighting g_lighting;
extern LightPool g_lightPool;
extern SkyDome g_sky;
extern DayCycle g_day;
extern PaletteUse g_paletteUse;
extern PolyFrame g_polyDraw;
extern TextureGroups g_texGroups;
extern TestImages g_testImages;
extern PickSlots g_pickSlots;

#endif
