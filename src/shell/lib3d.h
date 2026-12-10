/*
 * The shell's own copy of the 3D library (1.2 hgshell.dll 0x10035bc3 .. 0x1005c500: the sim's 3D library, statically
 * linked into the shell). The shell does not call src/sim's
 * converted library: these are the functions the shell's 3D views reach (start-up model loading, screen 5, the gear
 * editor 7 and its popups, the briefing figures, the gear files), ported from HGSHELL with their 1.2 addresses, with
 * the shell's own data (lib3d_internal.h, Lib3dData), the shell's resource cache for the .XEL textures (1.2's luma
 * table, FOG.TBL, removed), malloc / free as 1.2's copy had, and the shell's empty error routines (0x10178fee, 0x10178fe9).
 *
 * Where 1.2's copy drew with its software polygon fillers (the RASTER driver: 0x1004b974 .. 0x10055b40), the polygons
 * go to the Vulkan renderer (through the shell's own front end, shell_render.h) instead; see lib3d_render.cpp. The engine (engine.h) sets the library up
 * and puts the renderer's polygons into the menu picture.
 *
 * Types: the library's records with their 1.2 layouts (32-bit pointers; layouts checked in lib3d_internal.h). The
 * scene node is the shell's HgNode (its other code holds them by that name).
 */
#ifndef HG_SHELL_LIB3D_H
#define HG_SHELL_LIB3D_H

#include <cstdint>

namespace Lib3d {
struct ModelObject;
struct MeshBlock;
struct ProjVertex;
struct DrawVertex;
}

/* a scene node (0xa4 bytes; 0x10049ca0): the tree of parent / first child / next sibling, the local 3x4 matrix and
   quaternion, the world matrix and quaternion, the model object it carries, its name and flags */
struct HgNode {
    HgNode *parent;                 /* +0x00 */
    HgNode *firstChild;             /* +0x04 */
    HgNode *next;                   /* +0x08: the next sibling */
    float local[12];                /* +0x0c: the local 3x4 matrix; local[9..11] the local position */
    float localQuat[4];             /* +0x3c */
    float world[12];                /* +0x4c: the world 3x4 matrix; world[9..11] the world position */
    float worldQuat[4];             /* +0x7c */
    Lib3d::ModelObject *object;     /* +0x8c: the model object it carries, null for none */
    uint32_t name;                  /* +0x90: never set in the shell */
    uint32_t flags;                 /* +0x94: 1 world matrix to rebuild, 4 from the heap, 0x4000 local matrix made,
                                       0x8000 world matrix made */
    uint32_t shade;                 /* +0x98: [0x10204a48] at its making */
    uint32_t at09c;                 /* +0x9c */
    uint32_t at0a0;                 /* +0xa0 */
};

namespace Lib3d {

/* a model's mesh block (0x18-byte header; Model_NewBlock): the scene vertices right after it, the polygons at +polys,
   each polygon's corner bytes after them; a model chains its blocks by LOD range */
struct MeshBlock {
    float range;                    /* +0x00: the LOD range */
    int16_t vertexCount;            /* +0x04 */
    int16_t polyCount;              /* +0x06 */
    uint32_t polys;                 /* +0x08: the polygons' offset from the block */
    MeshBlock *next;                /* +0x0c: the next block, by range */
    uint32_t stamp;                 /* +0x10: the model's transform stamp its world places were made with */
    uint16_t word14;                /* +0x14 */
    uint16_t at016;
};

/* a scene vertex of a mesh block (0x58 bytes) */
struct SceneVertex {
    float local[3];                 /* +0x00: the model's own place */
    float world[3];                 /* +0x0c: the world place (Model_TransformBlock) */
    uint32_t uv[2];                 /* +0x18: the texture coordinates (float bits) */
    float cam[3];                   /* +0x20: the camera-space place, once per frame */
    struct ProjVertex *proj;        /* +0x2c: its projected vertex this frame, null none */
    uint8_t clip;                   /* +0x30: 1 nearer than the near plane, 2 beyond the far plane, 4 transformed */
    uint8_t at031[3];
    float colour[3];                /* +0x34: a kind-4 material's colour / 255 */
    float normal[3];                /* +0x40 */
    uint8_t at04c[0xc];
};

/* a polygon of a mesh block (0x28 bytes) */
struct ModelPoly {
    uint16_t kind;                  /* +0x00: the type in the top four bits, the colour / texture below */
    uint16_t count;                 /* +0x02: corners */
    uint32_t corners;               /* +0x04: the corner bytes' offset from the polygon */
    uint32_t flags;                 /* +0x08: bit 0 the first triangle texture table */
    float normal[3];                /* +0x0c */
    float worldNormal[3];           /* +0x18 */
    ModelObject *owner;             /* +0x24 */
};

/* a model object (0xb4 bytes; Model_NewBlockRecord) */
struct ModelObject {
    uint16_t flags;                 /* +0x00: the record tag | 0x8000; 0x1000 hidden; 0x10f the depth mode */
    uint16_t flags2;                /* +0x02 */
    ModelObject *cellPrev;          /* +0x04: the cells' lists (a list record's +8 is its first) */
    ModelObject *cellNext;          /* +0x08 */
    ModelObject *chainPrev;         /* +0x0c */
    ModelObject *chainNext;         /* +0x10 */
    ModelObject *listNext;          /* +0x14 */
    ModelObject *listPrev;          /* +0x18 */
    ModelObject *list2Prev;         /* +0x1c */
    ModelObject *list2Next;         /* +0x20: a list record's +0x20 is its first object (Scene_DeferList) */
    uint16_t level;                 /* +0x24 */
    uint16_t key;                   /* +0x26 */
    HgNode *owner;                  /* +0x28: the scene node that carries it */
    MeshBlock *firstBlock;          /* +0x2c */
    MeshBlock *block;               /* +0x30: the block in use */
    uint32_t at034;                 /* +0x34: 4 */
    float centre0[3];               /* +0x38: the bounds' centre in the model's own frame */
    float centre[3];                /* +0x44: the same in the world */
    float radius;                   /* +0x50 */
    float at054[3];                 /* +0x54 */
    float at060[3];                 /* +0x60 */
    uint32_t at06c;                 /* +0x6c */
    float at070[3];                 /* +0x70 */
    float at07c[3];                 /* +0x7c */
    uint32_t at088;                 /* +0x88 */
    uint32_t at08c;                 /* +0x8c */
    uint32_t at090;                 /* +0x90 */
    uint32_t at094;                 /* +0x94 */
    uint32_t box;                   /* +0x98 */
    uint32_t stamp;                 /* +0x9c: its transform stamp */
    char name[0x10];                /* +0xa0: the WTB object's name */
    uint32_t at0b0;                 /* +0xb0 */
};

/* a camera record (0xe0 bytes; the main one [0x102045e0] = 0x10204500) */
struct Camera {
    float x, y, z;                  /* +0x00 */
    float rot[3];                   /* +0x0c: heading, pitch, roll (degrees) */
    float fov;                      /* +0x18 */
    float light[3];                 /* +0x1c: the light's direction */
    uint16_t lightOn;               /* +0x28 */
    int16_t ambient;                /* +0x2a: the light level */
    int32_t clipLeft;               /* +0x2c: the clip rectangle, pixels */
    int32_t clipRight;              /* +0x30 */
    int32_t clipTop;                /* +0x34 */
    int32_t clipBottom;             /* +0x38 */
    float nearRange;                /* +0x3c */
    float farPlane;                 /* +0x40 */
    float aspect;                   /* +0x44 */
    uint32_t word48[3];             /* +0x48 */
    float matrix[9];                /* +0x54: the view rotation */
    uint32_t viewPos[3];            /* +0x78: the view position (float bits) */
    int32_t halfW, halfH;           /* +0x84 */
    int32_t centreX, centreY;       /* +0x8c */
    float projScaleX;               /* +0x94 */
    float projScaleY;               /* +0x98 */
    uint32_t word9c[3];             /* +0x9c */
    float sideX, sideY;             /* +0xa8 */
    float fovY;                     /* +0xb0 */
    uint32_t wordb4;                /* +0xb4 */
    float lodScale;                 /* +0xb8 */
    uint8_t rest[0x24];             /* +0xbc */
};

struct DrawVertex;

/* the render options (0x68 bytes at 0x102045e8), with the five routines the engine installs */
struct RenderOptions {
    uint32_t word00;                /* +0x00 */
    uint32_t hazeOn;                /* +0x04 */
    uint32_t word08;                /* +0x08 */
    uint32_t submitOn;              /* +0x0c: [0x102045f4] textured polygons drawn */
    uint32_t flags;                 /* +0x10 */
    uint32_t linesDrawn;            /* +0x14: [0x102045fc] two-corner polygons drawn as lines */
    uint32_t pointsDrawn;           /* +0x18: [0x10204600] one-corner polygons drawn as points */
    uint32_t skyOn;                 /* +0x1c */
    uint32_t groundOn;              /* +0x20 */
    uint32_t horizonBand;           /* +0x24 */
    uint32_t skyColour;             /* +0x28 */
    uint32_t groundColour;          /* +0x2c */
    uint32_t skyClear;              /* +0x30 */
    uint32_t drawMode;              /* +0x34: [0x1020461c] 0 polygons, 4 / 2 lines (the picked part) */
    uint32_t viewMode;              /* +0x38 */
    uint32_t effectsHold;           /* +0x3c */
    uint32_t palettePick;           /* +0x40 */
    uint32_t lightFalloff;          /* +0x44 */
    uint32_t word48;                /* +0x48 */
    uint32_t forceSubmit;           /* +0x4c: [0x10204634] */
    uint32_t lightLevel;            /* +0x50: [0x10204638] */
    void (*frameDriver)(void);                                  /* +0x54: [0x1020463c] */
    int (*objectFilter)(ModelObject *object);                   /* +0x58: [0x10204640] */
    void *(*vertexProject)(struct ProjVertex *vertex);          /* +0x5c: [0x10204644] */
    uint32_t (*polyEmit)(ModelPoly *poly, SceneVertex *verts, uint32_t kind, uint32_t depth); /* +0x60 */
    void (*polyDriver)(int32_t count, DrawVertex *verts, uint32_t flags);                    /* +0x64: [0x1020464c] */
};

/* the copy's data as at a load of hgshell.dll (the engine's start, 0x10178e55) and the engine's words */
void ResetData();
void SetPolyLimit(int32_t limit);           /* [0x10248940] */
void SetColourWord(uint32_t value);         /* [0x102041c4] */

/* the engine's records (1.2's globals, handed to the 3D views) */
Camera *MainCamera();               /* 0x10204500 */
Camera *CurrentCamera();            /* [0x102045e0] */
RenderOptions *Options();           /* 0x102045e8 */
void *ScreenSizes();                /* 0x1025c7a0: the screen's sizes the views record */
void *ScreenRect();                 /* 0x1025c7c0: the drawing surface record (image, left, top, right, bottom) */
uint32_t *Palette();                /* 0x1025d420: the 256 colours (0x00rrggbb) colour indices are drawn with */

/* the routines the engine installs in the render options (0x10178e55) */
int Camera_SphereVisible(ModelObject *object);                                          // 0x10056c47
void *Render_ProjectVertex(ProjVertex *vertex);                                         // 0x10047ee4
uint32_t Obj_ViewColour(ModelPoly *poly, SceneVertex *verts, uint32_t colour, uint32_t depth); // 0x10039900
void Render_DriverPolygon(int32_t count, DrawVertex *verts, uint32_t flags);            // 0x10042310

/* the polygon buffers */
void Poly_AllocBuffers(int arenaKiB, int sortEntries);     // 0x10049b26
void Poly_FreeBuffers();                                   // 0x10049b00

/* scene nodes */
HgNode *Node_New(HgNode *parent, uint32_t flags);          // 0x10049ca0
void Node_SetObject(HgNode *node, ModelObject *object);    // 0x10049f79
void Node_GetPosition(HgNode *node, uint32_t *x, uint32_t *y, uint32_t *z);     // 0x1004a129
void Node_SetLocalPosition(HgNode *node, uint32_t x, uint32_t y, uint32_t z);   // 0x1004a175
void Node_SetRotation(HgNode *node, uint32_t a, uint32_t b, uint32_t c, uint32_t order);   // 0x1004a508
void Node_Rotate(HgNode *node, uint32_t a, uint32_t b, uint32_t c, uint32_t order);        // 0x1004a555
void Node_TransformMesh(ModelObject *object);              // 0x1004a735
void Node_Update(HgNode *node);                            // 0x1004abc7
void Node_DetachTree(HgNode *node, void (*callback)(ModelObject *object));   // 0x1004af49

/* models */
void Model_SetOwner(ModelObject *object, HgNode *owner);   // 0x1003824d
void Obj_FreeBlocks(ModelObject *object);                  // 0x10037ec3
void Wtb_SetScale(float x, float y, float z);              // 0x10058d56
ModelObject *Wtb_LoadModel(void *data, uint32_t *size);    // 0x1005a068

/* the look lists (materials .MLT, textures .TLT) through the shell's resource cache */
int Look_LoadMlt(const char *name);                        // 0x1005856a
int Look_LoadTlt(const char *name);                        // 0x10058755

/* the camera and drawing */
void Camera_Viewport(void *camera);                        // 0x10056736
void Camera_BuildMatrix(void *camera);                     // 0x1005698e
void Camera_MakeCurrent(void *camera);                     // 0x100563c0
int View_TransformPoint(float *x, float *y, float *z);     // 0x10056a99
void Scene_DeferList(ModelObject *list);                   // 0x10046f62
void Scene_DeferTreeAt(HgNode *node);                      // 0x10047189

/* a mesh block's vertices, polygons and a polygon's corner bytes */
inline SceneVertex *MeshVerts(MeshBlock *block)
{
    return reinterpret_cast<SceneVertex *>(block + 1);
}
inline ModelPoly *MeshPolys(MeshBlock *block)
{
    return reinterpret_cast<ModelPoly *>(reinterpret_cast<uint8_t *>(block) + block->polys);
}
inline uint8_t *PolyCorners(ModelPoly *poly)
{
    return reinterpret_cast<uint8_t *>(poly) + poly->corners;
}

} // namespace Lib3d

#endif
