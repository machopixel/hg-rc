/* Typed access at a byte offset, for the structures of the original DLL whose layout is only known as offsets. */
#ifndef HG_SIM_UTIL_ACCESS_H
#define HG_SIM_UTIL_ACCESS_H

#include <stdint.h>
#ifdef __GNUC__
#define HG_MAY_ALIAS __attribute__((may_alias))
#else
#define HG_MAY_ALIAS
#endif

#include "../data/records9.h"

/* The original never reorders its accesses, so these types may alias anything. */
typedef uint32_t HG_MAY_ALIAS u32a;
typedef int32_t HG_MAY_ALIAS s32a;
typedef uint16_t HG_MAY_ALIAS u16a;
typedef int16_t HG_MAY_ALIAS s16a;

/* A field read with more than one type: each member is the read the code made before. */
typedef union HG_MAY_ALIAS HgWord {
    uint32_t u32;
    int32_t s32;
    float f32;
    uint16_t u16;
    int16_t s16;
    uint8_t u8;
    int8_t s8;
} HgWord;
typedef union HG_MAY_ALIAS HgHalf {
    uint16_t u16;
    int16_t s16;
    uint8_t u8;
    int8_t s8;
} HgHalf;

/* A unit record (struct Unit) is reached only through its fields (data/units.h):
   the code holds a unit as a UnitPtr, a pointer to a type that is never defined, so the compiler refuses arithmetic
   on it (unit + 0x28), indexing it and reading through it, and the byte-offset macros below refuse it (and a
   struct Unit *) at compile time; only p->field reaches the record. */
struct Unit;
typedef struct Unit *UnitPtr;
/* The gear block (data/gearblock.h) the same way: held as a GearPtr, read
   only through p->field. */
struct GearBlock;
typedef struct GearBlock *GearPtr;
/* And the 0x128-byte weapon slot (data/unitparts.h): a WSlotPtr, read only
   through p->field. */
struct WeaponSlot;
typedef struct WeaponSlot *WSlotPtr;
/* And the control block (data/unitparts.h): a CtrlPtr, read only through
   p->field. */
struct ControlBlock;
typedef struct ControlBlock *CtrlPtr;
/* And a gear block's part records (0x3c bytes) and link records (0x24 bytes) (data/gearparts.h): a PartPtr / LinkPtr,
   read only through p->field / p->field. */
struct GearPart;
typedef struct GearPart *PartPtr;
struct GearLink;
typedef struct GearLink *LinkPtr;
/* And the 0xa4-byte scene node (data/scenenode.h): a NodePtr, read only
   through p->field. */
struct SceneNode;
typedef struct SceneNode *NodePtr;
/* And the 0x88-byte scene object entry of g_treeRecords (data/sceneobject.h): a SObjPtr, read only through p->field;
   entry i is SOBJ_AT(i). */
struct SceneObject;
typedef struct SceneObject *SObjPtr;
/* And a shot (ShotRecord, data/shots.h): already a full struct read by field;
   the guard refuses it to the byte-offset macros too. */
struct ShotRecord;
/* And the debris records and effect slots (data/debris.h, data/effects.h): full structs too. */
struct DebrisRecord;
struct EffectSlot;
/* And an effect record of the effect pool (data/fxrecord.h): a FxPtr,
   read through FXH(p) (the header both layouts share), FX10(p) (1.0's 0x57e-byte layout, fx10=true) or FX12(p) (1.2's
   0x406-byte layout), and the FX_* accessors for the tail fields whose offset depends on the layout. */
struct FxRecord;
typedef struct FxRecord *FxPtr;
/* And the 0xb4-byte model object a scene node carries (data/modelobject.h): a MdlPtr, read only through p->field. */
struct ModelObject;
typedef struct ModelObject *MdlPtr;
/* And the 0x148-byte HUD panel object of g_hudPanels (data/hudobject.h): a
   HudPtr, read only through p->field. */
struct HudObject;
typedef struct HudObject *HudPtr;
/* And the 0x7e-byte model entry of g_entryBlock.table (data/modelentry.h): a full
   struct, refused to the byte-offset macros. */
struct ModelEntry;
/* And the renderer's vertex records (data/vertex.h): full structs. */
struct SceneVertex;
struct ProjVertex;
struct DrawVertex;
/* And the mesh block header and its polygons (data/mesh.h). */
struct MeshBlock;
struct ModelPoly;
#define HG_NOT_UNIT(p) \
    ((void)sizeof(char[1 - 2 * _Generic((p), struct Unit *: 1, const struct Unit *: 1, \
                                            struct GearBlock *: 1, \
                                          const struct GearBlock *: 1, \
                                            struct WeaponSlot *: 1, \
                                          const struct WeaponSlot *: 1, \
                                            struct ControlBlock *: 1, \
                                          const struct ControlBlock *: 1, \
                                            struct GearPart *: 1, \
                                          const struct GearPart *: 1, \
                                            struct GearLink *: 1, \
                                          const struct GearLink *: 1, \
                                            struct SceneNode *: 1, \
                                          const struct SceneNode *: 1, struct SceneObject *: 1, \
                                          const struct SceneObject *: 1, \
                                            struct ShotRecord *: 1, \
                                          const struct ShotRecord *: 1, struct DebrisRecord *: 1, \
                                          const struct DebrisRecord *: 1, struct EffectSlot *: 1, \
                                          const struct EffectSlot *: 1, struct FxRecord *: 1, \
                                          const struct FxRecord *: 1, struct ModelObject *: 1, \
                                          const struct ModelObject *: 1, struct HudObject *: 1, \
                                          const struct HudObject *: 1, \
                                            struct ModelEntry *: 1, \
                                          const struct ModelEntry *: 1, \
                                          struct SceneVertex *: 1, const struct SceneVertex *: 1, \
                                          struct ProjVertex *: 1, const struct ProjVertex *: 1, \
                                          struct DrawVertex *: 1, const struct DrawVertex *: 1, \
                                          struct MeshBlock *: 1, const struct MeshBlock *: 1, \
                                          struct ModelPoly *: 1, const struct ModelPoly *: 1, default: 0)]), (p))
#define BYTES(p) ((uint8_t *)(uintptr_t)HG_NOT_UNIT(p))
#define U32(p, off) (*(u32a *)(BYTES(p) + (off)))
#define S32(p, off) (*(s32a *)(BYTES(p) + (off)))
#define U16(p, off) (*(u16a *)(BYTES(p) + (off)))
#define S16(p, off) (*(s16a *)(BYTES(p) + (off)))
#define U8(p, off) (*(BYTES(p) + (off)))

/* The pointer table at 0x109e8b40. */
/* a unit held as a dword (a record field, a dispatcher argument): the one place it becomes a UnitPtr */
#define UPTR(x) ((UnitPtr)(uintptr_t)(x))
#define PTRTAB(i) (g_units[(i)])
/* the slot of the table itself, for the two places that store into it (Unit_AllocBlock, Target_Update) */
#define PTRTAB_SLOT(i) (g_units[(i)])

#endif
