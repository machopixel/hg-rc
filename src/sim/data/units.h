/* The unit record that g_units[i] points at. Every field below sits at
   the offset the code read it at (checked below) and has the type the code read it with; an offset read with more
   than one type is an HgWord / HgHalf union (util/access.h) whose members are those reads. Fields named atNNN were
   read at that offset but their meaning is not clear yet. The layout is 1.2's: 1.0's dword at +0x18 is gone, so every
   field from 1.0's +0x1c sits 4 bytes earlier; each comment gives
   both offsets, and the atNNN names keep the 1.0 offset they were named by. The record is 0x29c bytes
   (Unit_AllocBlock), the control block of a unit other than the player's follows it. */
#ifndef HG_SIM_DATA_UNITS_H
#define HG_SIM_DATA_UNITS_H

#include <stddef.h>
#include "valuemove.h"
#include <stdint.h>

#include "records9.h"
#include "../util/access.h"

struct ActionItem;
struct ActionSet;
struct OrderTable;

typedef struct HG_MAY_ALIAS Unit {
    HgWord   kind; /* +0x0: the unit kind (1 gear, 4 / 5 / 8 / 9 other kinds; Unit_IsVehicleKind) */
    HgWord   number; /* +0x4: its index in g_units (compared with g_playerSelf) */
    HgWord   group; /* +0x8: the group index (g_groups) */
    HgWord   owner; /* +0xc: the player that drives it (when driver is 3) */
    HgWord   slot; /* +0x10: its slot number (below 8) */
    HgWord   driver; /* +0x14: who drives it (2 the computer, 3 a player) */
    HgWord   flags; /* +0x18 (1.0 +0x1c): flag word (bit 1 respawn, 0x10, 0x16, 0x4800 network bits) */
    HgWord   at020; /* +0x1c (1.0 +0x20) */
    uint32_t at024; /* +0x20 (1.0 +0x24) */
    GearPtr  gearRec; /* +0x24 (1.0 +0x28): its gear block (GearBlock, data/gearblock.h; a pointer) */
    uint32_t at02c; /* +0x28 (1.0 +0x2c) */
    uint32_t at030; /* +0x2c (1.0 +0x30) */
    uint32_t at034; /* +0x30 (1.0 +0x34) */
    uint32_t at038; /* +0x34 (1.0 +0x38) */
    uint32_t at03c; /* +0x38 (1.0 +0x3c) */
    uint32_t at040; /* +0x3c (1.0 +0x40) */
    uint32_t at044; /* +0x40 (1.0 +0x44) */
    NodePtr  node; /* +0x44 (1.0 +0x48): its scene node (SceneNode, data/scenenode.h; a pointer) */
    NodePtr  at04c; /* +0x48 (1.0 +0x4c): its aim node (Weapon_TargetPoint's fallback; World_Read: the barrel or turret node) */
    NodePtr  at050; /* +0x4c (1.0 +0x50): the mount node its shots leave from (GearBlock.mountNodes) */
    CtrlPtr  control; /* +0x50 (1.0 +0x54): its control block (ControlBlock, data/unitparts.h; a pointer) */
    HgWord   posX; /* +0x54 (1.0 +0x58): position x (float, also copied as bits) */
    HgWord   posY; /* +0x58 (1.0 +0x5c): position y */
    HgWord   posZ; /* +0x5c (1.0 +0x60): position z */
    HgWord   at064; /* +0x60 (1.0 +0x64) */
    HgWord   heading; /* +0x64 (1.0 +0x68): heading in degrees */
    HgWord   at06c; /* +0x68 (1.0 +0x6c) */
    HgWord   at070; /* +0x6c (1.0 +0x70) */
    HgWord   at074; /* +0x70 (1.0 +0x74) */
    uint32_t at078; /* +0x74 (1.0 +0x78) */
    HgWord   at07c; /* +0x78 (1.0 +0x7c) */
    uint32_t at080; /* +0x7c (1.0 +0x80) */
    HgWord   at084; /* +0x80 (1.0 +0x84) */
    uint32_t at088; /* +0x84 (1.0 +0x88) */
    uint32_t at08c; /* +0x88 (1.0 +0x8c) */
    HgWord   animFlags; /* +0x8c (1.0 +0x90): kind flags of its animation (Anim_SetKindFlags) */
    HgWord   at094; /* +0x90 (1.0 +0x94) */
    uint8_t  at098; /* +0x94 (1.0 +0x98) */
    uint8_t  pad099[0xf];
    uint32_t at0a8; /* +0xa4 (1.0 +0xa8) */
    ValueMove range; /* +0xa8 (1.0 +0xac): the weapon range, moving to range.target (Weapon_Range reads current) */
    ValueMove rangeNext; /* +0xb8 (1.0 +0xbc): Weapon_Update sets current from the muzzle ray's hit; range.target follows it */
    HgWord   at0cc; /* +0xc8 (1.0 +0xcc) */
    HgWord   at0d0; /* +0xcc (1.0 +0xd0) */
    HgWord   targetRange; /* +0xd0 (1.0 +0xd4): distance to its target */
    HgWord   targetRange2; /* +0xd4 (1.0 +0xd8): second range */
    HgWord   at0dc; /* +0xd8 (1.0 +0xdc) */
    HgWord   at0e0; /* +0xdc (1.0 +0xe0) */
    HgWord   at0e4; /* +0xe0 (1.0 +0xe4) */
    HgWord   at0e8; /* +0xe4 (1.0 +0xe8) */
    float at0ec; /* +0xe8 (1.0 +0xec): an angle (degrees), added to the heading */
    HgWord   selection; /* +0xec (1.0 +0xf0): its selected target key (kind 0x100 nav / 0x200 unit / 0x400 object, low byte the index) */
    uint32_t at0f4; /* +0xf0 (1.0 +0xf4) */
    uint32_t at0f8; /* +0xf4 (1.0 +0xf8) */
    uint32_t at0fc; /* +0xf8 (1.0 +0xfc) */
    uint32_t at100; /* +0xfc (1.0 +0x100) */
    float at104; /* +0x100 (1.0 +0x104): a point's x (Target_Check) */
    float at108; /* +0x104 (1.0 +0x108): y */
    float at10c; /* +0x108 (1.0 +0x10c): z */
    HgWord   at110; /* +0x10c (1.0 +0x110) */
    uint32_t at114; /* +0x110 (1.0 +0x114) */
    HgWord   navSelection; /* +0x114 (1.0 +0x118): its selected nav point key */
    uint32_t at11c; /* +0x118 (1.0 +0x11c) */
    uint32_t at120; /* +0x11c (1.0 +0x120) */
    char name[0x16]; /* +0x120 (1.0 +0x124): its name (Unit_ClearRecord clears these bytes; printed with %s) */
    char name2[0x16]; /* +0x136 (1.0 +0x13a): its second name (the world file's text at +0x4c; Unit_ClearRecord clears these bytes) */
    HgWord   effectNumber; /* +0x14c (1.0 +0x150): effect number used for its explosion effects */
    uint32_t at154; /* +0x150 (1.0 +0x154) */
    uint32_t at158; /* +0x154 (1.0 +0x158) */
    uint32_t at15c; /* +0x158 (1.0 +0x15c) */
    uint32_t at160; /* +0x15c (1.0 +0x160) */
    uint32_t at164; /* +0x160 (1.0 +0x164) */
    uint8_t *at168; /* +0x164 (1.0 +0x168): its side's count, &g_netGame->sideCount[side] (Net_SetSides) */
    uint32_t at16c; /* +0x168 (1.0 +0x16c) */
    struct ActionItem **actions; /* +0x16c (1.0 +0x170): its open actions, a row of g_actionStates (data/unitactions.h) */
    const struct ActionSet *actionSets[3]; /* +0x170 (1.0 +0x174): its three ActionSets, 0 none (Unit_SetActionSet) */
    uint32_t at180[2]; /* +0x17c (1.0 +0x180): (a, b) word pairs, the next at at198 (Unit_Queue / Unit_Pop / Unit_Push) */
    uint8_t  at188; /* +0x184 (1.0 +0x188) */
    uint8_t  pad189[0x1];
    uint16_t at18a; /* +0x186 (1.0 +0x18a) */
    uint16_t at18c; /* +0x188 (1.0 +0x18c) */
    uint16_t at18e; /* +0x18a (1.0 +0x18e) */
    uint8_t  at190; /* +0x18c (1.0 +0x190) */
    uint8_t  pad191[0x1];
    uint8_t  at192; /* +0x18e (1.0 +0x192) */
    uint8_t  pad193[0x1];
    HgHalf   at194; /* +0x190 (1.0 +0x194) */
    uint16_t at196; /* +0x192 (1.0 +0x196) */
    uint16_t at198; /* +0x194 (1.0 +0x198) */
    uint8_t  pad19a[0x2];
    HgWord   lastTick; /* +0x198 (1.0 +0x19c): the tick count of its last AI update (Unit_AiTick: once per tick) */
    HgHalf   at1a0; /* +0x19c (1.0 +0x1a0) */
    uint16_t at1a2; /* +0x19e (1.0 +0x1a2) */
    uint16_t at1a4; /* +0x1a0 (1.0 +0x1a4) */
    HgHalf   orderState; /* +0x1a2 (1.0 +0x1a6): the state of its current order */
    HgHalf   orderKey; /* +0x1a4 (1.0 +0x1a8): the key of its current order */
    HgHalf   partnerKey; /* +0x1a6 (1.0 +0x1aa): the key of its order's partner or target */
    uint16_t at1ac; /* +0x1a8 (1.0 +0x1ac) */
    HgWord   orderFlags; /* +0x1aa (1.0 +0x1ae): flags of its order (bits 0..1 waiting, 0x10) */
    uint32_t at1b2; /* +0x1ae (1.0 +0x1b2) */
    int8_t byte1b6; /* +0x1b2 (1.0 +0x1b6): the wait argument of Rand_Mod */
    int8_t byte1b7; /* +0x1b3 (1.0 +0x1b7): (next byte) */
    uint8_t  at1b8; /* +0x1b4 (1.0 +0x1b8) */
    uint8_t  at1b9; /* +0x1b5 (1.0 +0x1b9) */
    uint32_t at1ba; /* +0x1b6 (1.0 +0x1ba) */
    HgWord   fireTime; /* +0x1ba (1.0 +0x1be): the clock time its next fire decision is due */
    HgWord   at1c2; /* +0x1be (1.0 +0x1c2) */
    float at1c6; /* +0x1c2 (1.0 +0x1c6): an angle added to the aim (Ai_Fire) */
    HgWord   at1ca; /* +0x1c6 (1.0 +0x1ca) */
    HgWord   at1ce; /* +0x1ca (1.0 +0x1ce) */
    HgWord   at1d2; /* +0x1ce (1.0 +0x1d2) */
    HgWord   navMark; /* +0x1d2 (1.0 +0x1d6): the nav point it marked (Nav_Release), 0x1000 when none */
    int16_t  at1da; /* +0x1d6 (1.0 +0x1da) */
    uint32_t at1dc; /* +0x1d8 (1.0 +0x1dc) */
    uint32_t at1e0; /* +0x1dc (1.0 +0x1e0) */
    int32_t  at1e4; /* +0x1e0 (1.0 +0x1e4) */
    HgWord   at1e8; /* +0x1e4 (1.0 +0x1e8) */
    uint32_t at1ec; /* +0x1e8 (1.0 +0x1ec) */
    HgWord   at1f0; /* +0x1ec (1.0 +0x1f0) */
    uint32_t at1f4; /* +0x1f0 (1.0 +0x1f4) */
    HgHalf   aiOrder; /* +0x1f4 (1.0 +0x1f8): its AI order word (0..0x1b) */
    HgHalf   at1fa; /* +0x1f6 (1.0 +0x1fa) */
    HgWord   aiNext; /* +0x1f8 (1.0 +0x1fc): the next AI order code */
    HgWord   orderTime; /* +0x1fc (1.0 +0x200): the clock time of its order's next step */
    HgWord   orderTimer; /* +0x200 (1.0 +0x204): the order's timer */
    HgWord   at208; /* +0x204 (1.0 +0x208): the slot of at20c in use, 0..2 (Unit_NextSlot) */
    uint32_t at20c[3]; /* +0x208 (1.0 +0x20c): three slots, -1 free */
    HgWord   orderStep; /* +0x214 (1.0 +0x218): the step of its current order (state machines) */
    HgWord   orderValue; /* +0x218 (1.0 +0x21c): the value its order step keeps (a time or a distance) */
    uint32_t at220; /* +0x21c (1.0 +0x220) */
    HgWord   at224; /* +0x220 (1.0 +0x224) */
    uint32_t at228; /* +0x224 (1.0 +0x228) */
    HgHalf   at22c; /* +0x228 (1.0 +0x22c) */
    uint32_t at22e; /* +0x22a (1.0 +0x22e) */
    uint8_t  pad232[0x8];
    HgWord   coverEntry; /* +0x236 (1.0 +0x23a): the cover entry it heads for */
    HgWord   at23e; /* +0x23a (1.0 +0x23e) */
    HgWord   at242; /* +0x23e (1.0 +0x242) */
    HgWord   speedScale; /* +0x242 (1.0 +0x246): its kind's speed scale (float) */
    MdlPtr   at24a; /* +0x246 (1.0 +0x24a): the model it last ran into (Unit_ContactTest) */
    HgWord   at24e; /* +0x24a (1.0 +0x24e) */
    HgWord   at252; /* +0x24e (1.0 +0x252) */
    HgWord   at256; /* +0x252 (1.0 +0x256) */
    HgWord   at25a; /* +0x256 (1.0 +0x25a) */
    HgHalf   at25e; /* +0x25a (1.0 +0x25e) */
    HgWord   at260; /* +0x25c (1.0 +0x260) */
    uint32_t at264; /* +0x260 (1.0 +0x264) */
    HgWord   at268; /* +0x264 (1.0 +0x268) */
    uint32_t at26c; /* +0x268 (1.0 +0x26c) */
    uint8_t  at270[0x8]; /* +0x26c (1.0 +0x270): counters by order step / 2 */
    HgWord   at278; /* +0x274 (1.0 +0x278) */
    const struct OrderTable *at27c; /* +0x278 (1.0 +0x27c): its order table (data/aiprofile.h; g_kindPairs[kind], g_objectKindDefault or g_objectKindTarget, or an AiProfile's) */
    HgWord   at280; /* +0x27c (1.0 +0x280) */
    float    box[6]; /* +0x280 (1.0 +0x284): its box, six floats (Obj_Bounds / Unit_BuildBox fill it; Box_NearPoint) */
    uint32_t at29c; /* +0x298 (1.0 +0x29c) */
} Unit;

/* the target words Unit_NearestEnemy and the debug screen save and put back in one piece: targetRange .. at0f8 */
#define UNIT_TARGET_BYTES (offsetof(Unit, at0fc) - offsetof(Unit, targetRange))
typedef char Unit_TargetSpan[UNIT_TARGET_BYTES == 0x28 ? 1 : -1];

/* unit i of g_units (0 when there is none) */
#define UNIT(i) ((Unit *)g_units[(i)])
/* the unit record at the address p (a pointer or the dword the code holds) */
/* the byte address of unit p's member m (p a Unit * or the dword the code holds): for the few reads that use a
   field with another type or size than its own, or pass its address on */
#define UADDR(p, m) ((uint8_t *)&(p)->m)
/* the same address as the dword the code passes around */
#define UADDR32(p, m) ((uint32_t)(uintptr_t)UADDR(p, m))

#endif
