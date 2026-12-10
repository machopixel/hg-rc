/*
 * The shell's 3D library copy (lib3d.h): its records, its data (1.2's globals of the copy, one struct, each member with
 * its 1.2 address) and the functions its files share. Only the lib3d_*.cpp files include this.
 */
#ifndef HG_SHELL_LIB3D_INTERNAL_H
#define HG_SHELL_LIB3D_INTERNAL_H

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "gfx.h"
#include "lib3d.h"

namespace Lib3d {

/* a projected vertex (0x40 bytes, from the top of the polygon arena: Poly_PopBlock) */
struct ProjVertex {
    float cam[3];                   /* +0x00: the camera-space place */
    float local[3];                 /* +0x0c: the scene vertex's own place */
    int32_t screenX, screenY;       /* +0x18: whole pixels */
    uint32_t uv[2];                 /* +0x20 */
    uint8_t clip;                   /* +0x28: 1 left, 2 right, 4 top, 8 bottom */
    uint8_t flags;                  /* +0x29: 1 projected, 2 lit */
    uint8_t at02a;
    uint8_t fog;                    /* +0x2b */
    float height;                   /* +0x2c: the scene vertex's world y */
    float normal[3];                /* +0x30 */
    uint32_t light;                 /* +0x3c: 0..0x1f, red / green / blue in the upper three bytes */
};

/* a renderer vertex (0x24 bytes; the driver's buffer 0x1026df00) */
struct DrawVertex {
    float x, y, z;                  /* +0x00: screen pixels and depth */
    float rhw;                      /* +0x0c: 1 / z */
    uint32_t light;                 /* +0x10 */
    uint8_t colour[4];              /* +0x14: red, green, blue, alpha */
    uint32_t specular;              /* +0x18: the fog in its top byte */
    uint32_t u, v;                  /* +0x1c: float bits */
};

/* a kept polygon (0x10 bytes, then count projected vertices' pointers; Scene_SortAlloc) */
struct DrawRecord {
    int16_t count;                  /* +0x00 */
    uint16_t flags;                 /* +0x02: the colour routine's word */
    ModelPoly *poly;                /* +0x04 */
    uint32_t depth;                 /* +0x08: float bits */
    uint32_t object;                /* +0x0c: the model's +0xb0 (bit 0: the spark ring) */
};
inline ProjVertex **RecordVerts(DrawRecord *rec)
{
    return reinterpret_cast<ProjVertex **>(rec + 1);
}

/* an entry of the sort list (8 bytes) */
struct SortEntry {
    DrawRecord *record;
    float depth;
};

/* the current view's projection (0xc0 bytes at 0x1025d840; Camera_MakeCurrent) */
struct ViewProjection {
    float clipRows[6];              /* +0x00 */
    float clipRow2[3];              /* +0x18 */
    uint32_t unused24[3];
    int32_t clipLeft;               /* +0x30 */
    int32_t centreX;                /* +0x34 */
    int32_t word38;                 /* +0x38 */
    int32_t word3c;                 /* +0x3c */
    int32_t clipBottom;             /* +0x40 */
    float scaleX;                   /* +0x44 */
    float scaleY;                   /* +0x48 */
    int32_t clipRight;              /* +0x4c */
    int32_t clipTop;                /* +0x50 */
    int32_t centreY;                /* +0x54 */
    float farZ;                     /* +0x58 */
    float projRows[6];              /* +0x5c */
    float projRow2[3];              /* +0x74 */
    float matrix[9];                /* +0x80 */
    float pos[3];                   /* +0xa4: camera +0x7c, +0x78, +0x80 */
    float nearZ;                    /* +0xb0 */
    uint32_t unusedB4[3];
};

/* a look node (0x38 bytes): one record of a look list, filed in 27 trees by its name's first letter */
struct LookNode {
    LookNode *lower;                /* +0x00 */
    LookNode *higher;               /* +0x04 */
    LookNode *nameLower;            /* +0x08 */
    LookNode *nameHigher;           /* +0x0c */
    int32_t key;                    /* +0x10: the name's first 4 bytes */
    char name[0x20];                /* +0x14 */
    uint8_t *data;                  /* +0x34: its copy of the list record */
};

/* an .MLT material (0x60 bytes) */
struct MltRecord {
    char name[0x20];                /* +0x00 */
    char texture[0x20];             /* +0x20: the texture group's name */
    int32_t kind;                   /* +0x40: 0..11 */
    uint32_t word44;                /* +0x44 */
    uint32_t word48;                /* +0x48 */
    int32_t firstFrame;             /* +0x4c */
    int32_t lastFrame;              /* +0x50 */
    int32_t period;                 /* +0x54 */
    uint8_t at058[5];
    uint8_t rgb[3];                 /* +0x5d */
};

/* a .TLT texture look (0x48 bytes) */
struct TltRecord {
    char material[0x20];            /* +0x00 */
    char name[0x20];                /* +0x20 */
    uint32_t slot;                  /* +0x40: its texture slot, 0xffffffff not yet set */
    MltRecord *mlt;                 /* +0x44 */
};

/* a texture slot (0xe bytes, 0x102fb700) */
#pragma pack(push, 2)
struct TextureSlot {
    int16_t group;                  /* +0x0 */
    int16_t frame;                  /* +0x2 */
    uint16_t period;                /* +0x4 */
    uint16_t mode;                  /* +0x6 */
    int16_t flags;                  /* +0x8 */
    uint32_t started;               /* +0xa */
};
#pragma pack(pop)

/* a frame of the texture name table (0x1c bytes; 0x20 per group, 0x1027b6c0) */
#pragma pack(push, 1)
struct TexFrame {
    char name[0x12];
    int16_t value;                  /* +0x12 */
    uint32_t kind;                  /* +0x14 */
    uint8_t *image;                 /* +0x18: the loaded .XEL image, null none */
};
#pragma pack(pop)

#define LIB3D_GROUPS 0x200
#define LIB3D_FRAMES 0x20

/* The copy's data (1.2's globals of the library in hgshell.dll, with their starting values from its data section). */
struct Lib3dData {
    Camera mainCamera;              /* 0x10204500 */
    Camera *camera;                 /* 0x102045e0 */
    RenderOptions options;          /* 0x102045e8 */
    int32_t polyLimit;              /* 0x10248940 */
    uint32_t colourWord84;          /* 0x102041c4 */
    uint32_t lightScale;            /* 0x1020438c */
    float viewLight[3];             /* 0x10204390 (x), the view light */
    float fogDensity;               /* 0x10204394 */
    float fogStart;                 /* 0x10204398 */
    float fogFactor;                /* 0x1020439c */
    float fogFloor;
    uint32_t lightsOn;              /* 0x102043a4 */
    uint32_t lightShade;            /* 0x102043a8 */
    uint32_t lightColour[3];        /* 0x102043ac, 0x102043b0, 0x102043b4 */
    uint32_t lightLevel;
    uint8_t *lightList;             /* the point lights (none in the shell) */
    uint32_t lightAlways;
    float lightOrigin[3];
    uint32_t rotVector[3];          /* float bits: [1] x, [2] y, [0] z */
    uint32_t rotNoTranslate;
    uint32_t fogSwitch;             /* 0x10248920 */
    uint32_t w33Voodoo;             /* 0x102488c4 */
    int32_t w33Ambient[3];
    int32_t w33Global[3];
    int32_t w33Light1[3];
    int32_t w33Light2[3];
    float w33Light1Dir[3], w33Light1Cam[3];
    float w33Light2Dir[3], w33Light2Cam[3];
    uint32_t nodeShade;             /* 0x10204a48 */
    uint32_t threeD;                /* 0x102595c8: the 3D-card flag (never set in the shell) */
    uint32_t netActive;             /* 0x102595b0 */
    uint32_t texMode;               /* 0x102595cc / 0x10203e68: the .TEX mode (never set in the shell) */
    uint32_t ownMarkOn;             /* 0x102595e8 */
    uint32_t insetOn;
    uint32_t screenNoiseY;
    uint32_t shadeByLevel;
    int32_t effectMode;
    uint32_t worldGridOn;           /* the world's cells (no world in the shell) */

    /* the polygon buffers and the sort (0x10049b26) */
    uint32_t sortCapacity;          /* 0x10248970 */
    uint32_t sortArenaBytes;        /* 0x10204a44 */
    uint8_t *sortBuffer;            /* 0x10248974 */
    uint8_t *sortBase;              /* 0x10248964 */
    SortEntry *sortListStart;       /* 0x1024895c */
    SortEntry *sortListEnd;         /* 0x10248960 */
    uint8_t *sortNext;              /* 0x1024896c */
    uint8_t *sortTop;               /* 0x10248968 */
    SortEntry *sortEntry;           /* 0x102702e8 */
    uint8_t *sortVertexNext;
    int32_t polyCount;              /* 0x10248938 */
    int32_t polyDrawn;              /* 0x1024893c */
    int32_t sortedSecond;           /* 0x10248930 */
    int32_t sortedCount;            /* 0x1026dee8 */
    uint32_t projOk;                /* 0x1026deec */
    uint32_t objectCount;           /* 0x102702f0 */
    uint32_t objectsDrawn;          /* 0x1026dedc */
    float objectDepth;              /* 0x1026dee0 */
    uint32_t objectDepthMode;
    uint32_t drawObjectWord;
    ProjVertex *projList[0x100];
    int32_t projCount;
    uint32_t projClipOr, projClipAnd;
    uint32_t projRejected, projPolyCount, projVertexTotal, polyPlainEdges, polyDrawnTotal, triangleCount;
    uint32_t vertexProjCount;
    DrawVertex drawVerts[0x100];    /* 0x1026df00 */
    ViewProjection viewProj;        /* 0x1025d840 */
    float viewDepthScale;
    float identityMatrix[12];
    float fovSin[0x320], fovCos[0x320];
    uint32_t sineTable[0x201], atanTable[0x201];
    uint32_t palette[0x100];        /* 0x1025d420 */
    uint8_t screenSizes[0x20];      /* 0x1025c7a0 */
    ShellView screenRect;           /* 0x1025c7c0: the drawing surface and its box (1.2: five dwords) */
    int32_t penX;                   /* 0x102702f4: the line drawer's pen (0x10045d6b) */
    int32_t penY;                   /* 0x102702f8 */

    /* the textures */
    TextureSlot textureSlots[0x200];                            /* 0x102fb700 */
    uint8_t frames[LIB3D_GROUPS * LIB3D_FRAMES * 0x1c];         /* 0x1027b6c0 */
    int32_t textureTableState;      /* 0x10203e60 */
    int32_t debugGroup;             /* 0x10247764 */
    uint32_t debugGroupRestart;     /* 0x10247768 */
    uint32_t groupKnown;            /* 0x1024776c */
    int32_t nameCount;
    int32_t nameLimit;
    uint32_t debugTestTextures;     /* 0x10247770 */
    uint32_t testTextureRock;       /* 0x10203e6c */
    uint32_t testTextureSand;       /* 0x10203e70 */
    uint8_t *testImageAlpha;        /* 0x10247784 */
    uint8_t *testImageBeta;         /* 0x10247788 */
    uint32_t testImageWord;         /* 0x10247780 */

    /* the look lists and the WTB reader */
    LookNode *lookItems[27];        /* 0x10248c40: the materials */
    LookNode *lookList[27];         /* 0x10248cb0: the textures */
    MltRecord *listBlockA;          /* 0x10248c2c: the default material */
    TltRecord *listBlockB;          /* 0x10248c30: the default texture look */
    uint32_t lookListLoaded;        /* 0x10248c34 */
    uint32_t lookListLoadedB;       /* 0x10248c38 */
    float wtbScale[3];              /* 0x102065e0 */
    float wtbOffset[3];             /* 0x10248d34 */
    uint32_t wtbMarkMask;           /* 0x10248d40 */
    uint32_t wtbKey;                /* 0x10248d48 */
    TltRecord *wtbRecent[3];        /* 0x10248d50 */
    TltRecord *wtbDefaultMaterial;  /* 0x10248d5c */
    uint32_t wtbKind1;              /* 0x10248d30 */
    uint32_t wtbKind2;              /* 0x10248d2c */
    uint32_t wtbStatus;             /* 0x10248d28 */
    uint32_t newRecordTag;          /* 0x1024778c */
};

extern Lib3dData g_l3d;

static_assert(sizeof(void *) != 4 || sizeof(HgNode) == 0xa4, "scene node size");
static_assert(sizeof(void *) != 4 || sizeof(ModelObject) == 0xb4, "model object size");
static_assert(sizeof(MeshBlock) == 0x18 || sizeof(void *) != 4, "mesh block size");
static_assert(sizeof(SceneVertex) == 0x58 || sizeof(void *) != 4, "scene vertex size");
static_assert(sizeof(ModelPoly) == 0x28 || sizeof(void *) != 4, "polygon size");
static_assert(sizeof(ProjVertex) == 0x40, "projected vertex size");
static_assert(sizeof(DrawVertex) == 0x24, "renderer vertex size");
static_assert(sizeof(Camera) == 0xe0, "camera size");
static_assert(sizeof(void *) != 4 || sizeof(RenderOptions) == 0x68, "render options size");
static_assert(sizeof(ViewProjection) == 0xc0, "view projection size");
static_assert(sizeof(void *) != 4 || sizeof(LookNode) == 0x38, "look node size");
static_assert(sizeof(MltRecord) == 0x60, "material size");
static_assert(sizeof(void *) != 4 || sizeof(TltRecord) == 0x48, "texture look size");
static_assert(sizeof(TextureSlot) == 0xe, "texture slot size");
static_assert(sizeof(void *) != 4 || sizeof(TexFrame) == 0x1c, "texture frame size");
static_assert(offsetof(Camera, matrix) == 0x54 && offsetof(Camera, lodScale) == 0xb8, "camera layout");
static_assert(offsetof(ViewProjection, pos) == 0xa4, "view projection layout");

/* the frame record of a texture group */
inline TexFrame *Frame(int group, int frame)
{
    return reinterpret_cast<TexFrame *>(g_l3d.frames + (uint32_t)(int32_t)group * 0x380 +
                                        (uint32_t)(int32_t)frame * 0x1c);
}

/* float bits and back */
inline float FloatOf(uint32_t bits)
{
    float f;

    memcpy(&f, &bits, 4);
    return f;
}
inline uint32_t BitsOf(float f)
{
    uint32_t bits;

    memcpy(&bits, &f, 4);
    return bits;
}
/* the C runtime's _ftol: toward zero */
inline int32_t Ftol(double v)
{
    return (int32_t)v;
}

/* 0x10178fee / 0x10178fe9: the shell's error report and the model-freeing hook, both empty in 1.2 */
void Error_10178fee(int code, const char *text);
void Hook_10178fe9(void *object);

/* lib3d_math.cpp */
void Mat3x4_TransformPoint(const float *m, float *x, float *y, float *z);       // 0x1003c8d0
void Mat3x4_Multiply(const float *a, const float *b, float *out);               // 0x1003cd28
void Mat3x4_SetIdentity(float *m);                                              // 0x1003cead
void Mat3_Transpose(const uint32_t *src, uint32_t *dst);                        // 0x1003cd9d
void Mat_FromAngles(float *m, float ax, float ay, float az, uint32_t tx, uint32_t ty, uint32_t tz); // 0x1003d376
void Quat_ToMatrix(const float *q, float *m);                                   // 0x1003d83f
void Quat_FromAxisAngle(float a, float b, float c, float angle, float *out);    // 0x1003dcd4
void Quat_Multiply(const float *a, const float *b, float *out);                 // 0x1003dd37
void Quat_FromAxisAngles(float a, float b, float c, int order, float *out);     // 0x1003de44
void Trig_InitTables();                                                         // 0x1003dfb0
float Math_SinTable(float angle);                                               // 0x1003e036
void Math_BuildFovTables();                                                     // 0x1003e2e7
double Vec_Length(float x, float y, float z);                                   // 0x1003e364

/* lib3d_node.cpp */
void Node_RebuildWorldOnce(HgNode *node);                                       // 0x10049fd5
void Model_TransformBlock(MeshBlock *block, const float *m);                    // 0x100383fa

/* lib3d_model.cpp */
void Texture_ResetAll();                                                        // 0x10036eb7

/* lib3d_render.cpp */
void Light_Transform(const float *matrix);                                      // 0x1003b3ca
void Render_DrawPolygon(ModelPoly *poly, SceneVertex *verts);                   // 0x100481f0
void Model_PickLod(ModelObject *object, float range);                           // 0x10046650

} // namespace Lib3d

#endif
