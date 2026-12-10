/* The main camera record, the camera pointer, the render options and the sky file's name, named. */
#ifndef HG_SIM_DATA_RENDERSTATE_H
#define HG_SIM_DATA_RENDERSTATE_H

#include "renderown.h"
#include "viewstate.h"
#include "hudstate.h"

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

/* a camera record (0xe0 bytes; the main one below, the view presets' and the inset views' elsewhere). Camera_Viewport
   fills the viewport fields from the clip rectangle, the field
   of view and the aspect; Camera_MakeCurrent copies them into g_viewProj. Fields read both as words and as numbers
   are HgWords. */
typedef struct Camera {
    float x, y, z;              /* 0x00: the world loader's VWST position */
    float rot[3];               /* 0x0c: heading, pitch, roll (degrees) */
    HgWord fov;                 /* 0x18: the field of view (VWST's fourth word / 65536; 0.5..16) */
    float light[3];             /* 0x1c: the LITE direction */
    uint16_t lightOn;           /* 0x28 */
    uint16_t ambient;           /* 0x2a: the light level (Light_SetLevelValue) */
    HgWord clipLeft;            /* 0x2c: the clip rectangle, pixels */
    HgWord clipRight;           /* 0x30 */
    HgWord clipTop;             /* 0x34 */
    HgWord clipBottom;          /* 0x38 */
    HgWord nearRange;           /* 0x3c: the near plane */
    HgWord farPlane;            /* 0x40 */
    HgWord aspect;              /* 0x44 */
    uint32_t word48[3];
    uint32_t matrix[9];         /* 0x54: the view rotation (g_viewProj.matrix) */
    uint32_t viewPos[3];        /* 0x78: the view position (g_viewProj.pos[1], [0], [2]) */
    HgWord halfW, halfH;        /* 0x84: half the clip rectangle's size */
    HgWord centreX, centreY;    /* 0x8c: its centre */
    HgWord projScaleX;          /* 0x94: g_viewProj.scaleX (half width * fov) */
    HgWord projScaleY;          /* 0x98: g_viewProj.scaleY (times the aspect) */
    uint32_t word9c[3];
    float sideX, sideY;         /* 0xa8: the side planes' divisors (Camera_SphereVisible) */
    float fovY;                 /* 0xb0: the vertical field of view */
    uint32_t wordb4;
    float lodScale;             /* 0xb8: scales a model's LOD ranges (Model_PickLod) */
    uint8_t rest[0x24];         /* 0xbc */
} Camera;
typedef char CameraSize[sizeof(Camera) == 0xe0 ? 1 : -1];
typedef char Camera_fov_At[offsetof(Camera, fov) == 0x18 ? 1 : -1];
typedef char Camera_clipLeft_At[offsetof(Camera, clipLeft) == 0x2c ? 1 : -1];
typedef char Camera_matrix_At[offsetof(Camera, matrix) == 0x54 ? 1 : -1];
typedef char Camera_halfW_At[offsetof(Camera, halfW) == 0x84 ? 1 : -1];
typedef char Camera_projScaleX_At[offsetof(Camera, projScaleX) == 0x94 ? 1 : -1];
typedef char Camera_sideX_At[offsetof(Camera, sideX) == 0xa8 ? 1 : -1];
typedef char Camera_lodScale_At[offsetof(Camera, lodScale) == 0xb8 ? 1 : -1];
extern Camera g_mainCamera;  /* (was 0x1014ca00) */
extern Camera * g_camera;  /* the current camera; the main one at the start (was 0x1014cae0) */

/* the render options: 0x68 bytes the inset views and the map save and restore as one block (was 0x1014cae8) */
typedef struct RenderOptions {
    uint32_t word00;          /* +0x00 (was 0x1014cae8) */
    uint32_t hazeOn;          /* +0x04 (was 0x1014caec) */
    uint32_t word08;          /* +0x08 (was 0x1014caf0) */
    uint32_t submitOn;        /* +0x0c (was 0x1014caf4) */
    uint32_t flags;           /* +0x10 (was 0x1014caf8) */
    uint32_t linesDrawn;      /* +0x14 (was 0x1014cafc) */
    uint32_t pointsDrawn;     /* +0x18 (was 0x1014cb00) */
    uint32_t skyOn;           /* +0x1c (was 0x1014cb04) */
    uint32_t groundOn;        /* +0x20 (was 0x1014cb08) */
    uint32_t horizonBand;     /* +0x24 (was 0x1014cb0c) */
    uint32_t skyColour;       /* +0x28 (was 0x1014cb10) */
    uint32_t groundColour;    /* +0x2c (was 0x1014cb14) */
    uint32_t skyClear;        /* +0x30 (was 0x1014cb18) */
    uint32_t drawMode;        /* +0x34 (was 0x1014cb1c) */
    uint32_t viewMode;        /* +0x38 (was 0x1014cb20) */
    uint32_t effectsHold;     /* +0x3c (was 0x1014cb24) */
    uint32_t palettePick;     /* +0x40 (was 0x1014cb28) */
    uint32_t lightFalloff;    /* +0x44 (was 0x1014cb2c) */
    uint32_t word48;          /* +0x48 (was 0x1014cb30) */
    uint32_t forceSubmit;     /* +0x4c (was 0x1014cb34) */
    uint32_t lightLevel;      /* +0x50 (was 0x1014cb38) */
    uint32_t frameDriver;     /* +0x54 FRAME_DRIVER_* (render/routes.h) (was 0x1014cb3c) */
    uint32_t objectFilter;    /* +0x58 OBJECT_FILTER_* (was 0x1014cb40) */
    uint32_t vertexProject;   /* +0x5c VERTEX_PROJECT_* (was 0x1014cb44) */
    uint32_t polyEmit;        /* +0x60 POLY_EMIT_* (was 0x1014cb48) */
    uint32_t polyDriver;      /* +0x64 POLY_DRIVER_* (was 0x1014cb4c) */
} RenderOptions;
typedef char RenderOptionsSize[sizeof(RenderOptions) == 0x68 ? 1 : -1];
extern RenderOptions g_renderOptions;

extern uint32_t g_viewPointX;  /* (was 0x1014cb50) */
extern char g_skyFileMode[4];           /* "r" (was 0x1014cb54) */
extern char g_skyFileName[12];          /* "skygnd.par" (was 0x1014cb58) */

/* the current view's projection: Camera_MakeCurrent fills it from a camera record (was 0x10185ba0..0x10185c5f) */
typedef struct ViewProjection {
    float clipRows[6];          /* 0x00 the scales times the first two matrix rows */
    float clipRow2[3];          /* 0x18 the third row */
    uint32_t unused24[3];
    uint32_t clipLeft;          /* 0x30 camera +0x2c */
    uint32_t centreX;           /* 0x34 camera +0x8c */
    uint32_t word38;            /* 0x38 camera +0x88 */
    uint32_t word3c;            /* 0x3c camera +0x84 */
    uint32_t clipBottom;        /* 0x40 camera +0x38 */
    float scaleX;               /* 0x44 camera +0x94 */
    float scaleY;               /* 0x48 camera +0x98 */
    uint32_t clipRight;         /* 0x4c camera +0x30 */
    uint32_t clipTop;           /* 0x50 camera +0x34 */
    uint32_t centreY;           /* 0x54 camera +0x90 */
    float farZ;                 /* 0x58 camera +0x40 */
    float projRows[6];          /* 0x5c the same products */
    float projRow2[3];          /* 0x74 */
    float matrix[9];            /* 0x80 camera +0x54..0x74 */
    float pos[3];               /* 0xa4 camera +0x7c, +0x78, +0x80 */
    float nearZ;                /* 0xb0 camera +0x3c */
    uint32_t unusedB4[3];
} ViewProjection;
typedef char ViewProjectionSize[sizeof(ViewProjection) == 0xc0 ? 1 : -1];
extern ViewProjection g_viewProj;
extern float g_viewDepthScale;  /* (far - near) / 2 (was 0x10185b60) */

/* the lighting and fog words */
extern uint32_t g_lightsOn;  /* (was 0x10143fd4) */

/* the fog's floats and the view light's x */
extern float g_fogDensity;  /* (was 0x10143fc4) */
extern float g_fogFactor;  /* (was 0x10143fcc) */

/* the renderer's record: the screen size; 1.2 also keeps the plugin's id and entry points here, unused in the port
   (was 0x109e3d14..0x109e3d83) */
typedef struct RenderDriver {
    uint32_t width;               /* +0x00 */
    uint32_t height;              /* +0x04 */
    uint32_t word08;              /* +0x08 */
    uint32_t new0c[2];            /* +0x0c: 1.2's two added words */
    uint32_t unused14;            /* +0x14: 1.2's plugin id; unused since the renderer choosing went */
    uint32_t word18;              /* +0x18: 1.2's SetLumaTable entry (luma table removed: not fetched) */
    uint32_t unused1c[4];         /* +0x1c: 1.2's entry words FirstDevice, LastDevice, Render, RenderRefresh; unused (as +0x14) */
    uint32_t word24;              /* +0x2c */
    uint32_t unused30[11];        /* +0x30: 1.2's entry words GetSocketCaps, SetState, SetTexturePalette, LockDisplay,
                                     UnlockDisplay, RefreshDisplay, PreloadTexture, RenderNoClip, RestoreDevice,
                                     LostDeviceDisplay, UpdateTexture; unused (as +0x14) */
    uint32_t word6c;                /* +0x74 */
} RenderDriver;
typedef char RenderDriverSize[sizeof(RenderDriver) == 0x60 ? 1 : -1];
extern RenderDriver g_renderDriver;
/* the plugin's entry names */

/* the polygon pipeline: the projected vertices of the polygon at hand (Camera_Viewport adds, at most 0xff), the vertex
   pool the 2D draws fill, the clip codes or-ed and and-ed over the vertices (were 0x101c76a0, 0x101c9ec0, 0x101c7680,
   0x101cc2a0) */
extern struct ProjVertex * g_projList[0xff];
struct DrawVertex;
extern struct DrawVertex g_vertexPool[0xff];
/* the handles the renderer was given for the sky's and the horizon's texture (were 0x101cfcb8, 0x101cfc90) */
struct W31Texture;      /* render/w31_texture.h */
extern struct W31Texture *g_skyTexHandle;
extern struct W31Texture *g_horizonTexHandle;

/* the polygon pipeline's counters */
extern uint32_t g_triangleCount;  /* (was 0x101c672c) */
extern uint32_t g_vertexProjCount;  /* (was 0x101c673c) */
extern uint32_t g_projOk;  /* (was 0x101c9ea4) */
extern uint32_t g_projCount;  /* (was 0x101c9ea8) */
extern uint32_t g_objectDepthMode;  /* (was 0x101cc2b0) */
extern uint32_t g_penX;  /* (was 0x101cc2bc) */
extern uint32_t g_penY;  /* (was 0x101ccc6c) */

/* the depth of the object at hand */
extern float g_objectDepth;  /* (was 0x101c7aa0) */

/* the texture slots: per texture number (0x100 and up the world's materials) its name group and the animation
   (was 0x10ac1b00, 0xe bytes each) */
#pragma pack(push, 2)
typedef struct TextureSlot {
    int16_t group;              /* 0x0 the name group (W31_NAME), -1 none */
    int16_t frame;              /* 0x2 the frame shown */
    uint16_t period;            /* 0x4 the frame time of the animation */
    uint16_t mode;              /* 0x6 0 off, 1 looping, 2 once */
    int16_t flags;              /* 0x8 -2 free; bit 0 set when the group is loaded */
    uint32_t started;           /* 0xa the time the animation started (0 restarts it) */
} TextureSlot;
#pragma pack(pop)
typedef char TextureSlotSize[sizeof(TextureSlot) == 0xe ? 1 : -1];
#define TEXTURE_SLOTS 0x200
extern TextureSlot g_textureSlots[TEXTURE_SLOTS];
/* the 8-bit palette as 32-bit colours (Sim_100b6a0e loads it, the renderer gets it) (was 0x10185760) */
extern uint32_t g_palette[0x100];
/* the 8-bit set's colours as 16-bit pixels for the 2D draws (was 0x10156dcc) */
extern uint16_t g_colourTable16[0x100];
/* the identity rotation and a zero offset, for an object with no node (was 0x1014ccf0) */
extern const float g_identityMatrix[12];
/* the side panel's slide limit and the text line limit per screen size [0x101c64f0] (were 0x10151d58, 0x10151d60) */

/* the texture table's state (-2 before the first reset), the rock and sand test textures (0x1ff until found); the backdrop, sky, ground and horizon colours; the polygon edge flag; the glyph lead table, code length and text colour */
extern uint32_t g_textureTableState;  /* (was 0x1012da30) */
extern uint32_t g_testTextureRock;  /* (was 0x1012da38) */
extern uint32_t g_testTextureSand;  /* (was 0x1012da3c) */
extern uint32_t g_backdropColour;  /* (was 0x10138c70) */
extern uint32_t g_skyColour;  /* (was 0x10138c74) */
extern uint32_t g_groundColour;  /* (was 0x10138c78) */
extern uint32_t g_horizonColour;  /* (was 0x10138c7c) */
extern uint32_t g_colourWord84;  /* (was 0x10138c84) */
extern uint32_t g_polyPlainEdges;  /* (was 0x1014ce70) */
extern const uint8_t * g_glyphLeadTable;  /* (was 0x10157590) */
extern uint32_t g_glyphCodeLength;  /* (was 0x10157594) */
extern uint8_t g_textColour;  /* (was 0x10157598) */

/* the screen texts: the version and clock formats, the mission end lines, the rating lines, the chat lines, the widest line */
extern char g_textTestAlpha[12];  /* "TALPHA00" (was 0x1012dbdc) */
extern char g_textTestBeta[12];  /* "TBETA000" (was 0x1012dbe8) */

#endif
