/* Two records reached from a unit: the control block at the unit's +0x54 and a weapon slot (0x128 bytes, the gear
   block's slots + i * 0x128). Every field sits at the offset the code read it at (checked below) with the type it
   was read with; an offset read with more than one type is an HgWord union (util/access.h). atNNN: read there,
   meaning not clear yet. Layouts unchanged. */
#ifndef HG_SIM_DATA_UNITPARTS_H
#define HG_SIM_DATA_UNITPARTS_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

#pragma pack(push, 1)
/* A unit's control block (Unit.control): the 0x5c bytes Unit_AllocBlock adds after the record of a unit other than
   the player's (1.0 and 1.2 both add 0x5c). The player's Unit.control points to g_playerControls instead
   (PlayerControls, data/input.h, 0xb0 bytes), whose first 0x5c bytes are these. */
typedef struct HG_MAY_ALIAS ControlBlock {
    HgWord   at000; /* +0x0 */
    HgWord   at004; /* +0x4 */
    HgWord   at008; /* +0x8 */
    HgWord   at00c; /* +0xc */
    HgWord   at010; /* +0x10 */
    uint16_t at014; /* +0x14 */
    uint8_t  at016; /* +0x16 */
    uint8_t  at017; /* +0x17 */
    uint8_t  at018; /* +0x18 */
    uint8_t  at019; /* +0x19 */
    uint8_t  at01a; /* +0x1a */
    uint8_t  at01b; /* +0x1b */
    uint8_t  at01c; /* +0x1c */
    uint8_t  at01d; /* +0x1d */
    uint8_t  jumpjetEnabled; /* +0x1e: binding jumpjet_enabled (set by Unit_SetJumpjetEnabled) */
    uint8_t  at01f; /* +0x1f */
    uint8_t  at020; /* +0x20 */
    uint8_t  jumpjetFireForward; /* +0x21: binding jumpjet_fire_forward (Unit_SetJumpjetForward) */
    uint8_t  jumpjetFireBackward; /* +0x22: binding jumpjet_fire_backward, the opposite of +0x21 (Unit_SetJumpjetForward) */
    uint8_t  at023; /* +0x23 */
    uint8_t  at024; /* +0x24 */
    uint8_t  at025; /* +0x25 */
    uint8_t  at026; /* +0x26 */
    uint8_t  at027; /* +0x27 */
    uint8_t  at028; /* +0x28 */
    uint8_t  at029; /* +0x29 */
    uint8_t  at02a; /* +0x2a */
    uint8_t  at02b; /* +0x2b */
    uint8_t  at02c; /* +0x2c */
    uint8_t  at02d; /* +0x2d */
    uint8_t  at02e; /* +0x2e */
    uint8_t  at02f; /* +0x2f */
    uint8_t  at030; /* +0x30 */
    uint8_t  at031; /* +0x31 */
    uint8_t  at032; /* +0x32 */
    uint8_t  at033; /* +0x33 */
    uint8_t  at034; /* +0x34 */
    uint8_t  at035; /* +0x35 */
    uint8_t  at036; /* +0x36 */
    uint8_t  at037; /* +0x37 */
    uint8_t  at038; /* +0x38 */
    uint8_t  at039; /* +0x39 */
    uint8_t  at03a; /* +0x3a */
    uint8_t  at03b; /* +0x3b */
    uint8_t  at03c; /* +0x3c */
    uint8_t  at03d; /* +0x3d */
    uint8_t  at03e; /* +0x3e */
    uint8_t  at03f; /* +0x3f */
    uint8_t  at040; /* +0x40 */
    uint8_t  at041; /* +0x41 */
    uint8_t  at042; /* +0x42 */
    uint8_t  at043; /* +0x43 */
    uint8_t  at044; /* +0x44 */
    uint8_t  at045; /* +0x45 */
    uint8_t  at046; /* +0x46 */
    uint8_t  at047; /* +0x47 */
    uint8_t  at048; /* +0x48 */
    uint8_t  at049; /* +0x49 */
    uint8_t  at04a; /* +0x4a */
    uint8_t  at04b; /* +0x4b */
    uint8_t  at04c; /* +0x4c */
    uint8_t  at04d; /* +0x4d */
    uint8_t  at04e; /* +0x4e */
    uint8_t  at04f; /* +0x4f */
    uint8_t  at050; /* +0x50 */
    uint8_t  at051; /* +0x51 */
    uint8_t  at052; /* +0x52 */
    uint8_t  at053; /* +0x53 */
    uint8_t  crouch; /* +0x54: binding crouch, set / cleared with a zero throttle by Unit_StopAndCrouch / Unit_StopAndStand */
    uint8_t  at055; /* +0x55 */
    uint8_t  at056; /* +0x56 */
    uint8_t  straffeLeft; /* +0x57: binding straffe_left (Unit_SetStraffe) */
    uint8_t  straffeRight; /* +0x58: binding straffe_right (Unit_SetStraffe) */
    uint8_t  at059; /* +0x59 */
    uint8_t  at05a; /* +0x5a */
    uint8_t  at05b; /* +0x5b */
} ControlBlock;

#pragma pack(pop)   /* WeaponSlot is not packed */
typedef struct HG_MAY_ALIAS WeaponSlot {
    HgWord   inUse; /* +0x0: non-zero when the slot holds a weapon */
    HgWord   weaponKind; /* +0x4: its weapon definition index (g_weaponDefs), -1 for none */
    HgWord   state; /* +0x8: 1 ready, 2 / 3 firing, -1 closed */
    HgWord   group; /* +0xc: its fire group (0..2; Weapon_SetGroup) */
    HgWord   at010; /* +0x10 */
    uint32_t at014; /* +0x14 */
    uint32_t at018; /* +0x18 */
    uint32_t at01c; /* +0x1c */
    HgWord   at020; /* +0x20 */
    uint32_t at024; /* +0x24 */
    uint32_t at028; /* +0x28 */
    HgWord   at02c; /* +0x2c */
    HgWord   at030; /* +0x30 */
    uint32_t at034; /* +0x34 */
    HgWord   at038; /* +0x38: how many entries of at03c are used (Gear_Build) */
    HgWord   at03c[0x32]; /* +0x3c: link record indices (Gear_Build); the length is the gap up to +0x104, not a known count */
    uint32_t at104; /* +0x104 */
    uint32_t at108; /* +0x108 */
    uint8_t  pad10c[0x4];
    LinkPtr  at110; /* +0x110: the link record in use (GearLink, data/gearparts.h) */
    uint32_t at114; /* +0x114 */
    HgWord   at118; /* +0x118 */
    uint32_t at11c; /* +0x11c */
    uint8_t  pad120[0x8];
} WeaponSlot;

typedef char ControlBlock_at00c_At[offsetof(ControlBlock, at00c) == 0xc ? 1 : -1];
typedef char ControlBlock_jumpjetEnabled_At[offsetof(ControlBlock, jumpjetEnabled) == 0x1e ? 1 : -1];
typedef char ControlBlock_at01f_At[offsetof(ControlBlock, at01f) == 0x1f ? 1 : -1];
typedef char ControlBlock_at020_At[offsetof(ControlBlock, at020) == 0x20 ? 1 : -1];
typedef char ControlBlock_jumpjetFireForward_At[offsetof(ControlBlock, jumpjetFireForward) == 0x21 ? 1 : -1];
typedef char ControlBlock_jumpjetFireBackward_At[offsetof(ControlBlock, jumpjetFireBackward) == 0x22 ? 1 : -1];
typedef char ControlBlock_at025_At[offsetof(ControlBlock, at025) == 0x25 ? 1 : -1];
typedef char ControlBlock_at026_At[offsetof(ControlBlock, at026) == 0x26 ? 1 : -1];
typedef char ControlBlock_at027_At[offsetof(ControlBlock, at027) == 0x27 ? 1 : -1];
typedef char ControlBlock_at028_At[offsetof(ControlBlock, at028) == 0x28 ? 1 : -1];
typedef char ControlBlock_at02c_At[offsetof(ControlBlock, at02c) == 0x2c ? 1 : -1];
typedef char ControlBlock_at031_At[offsetof(ControlBlock, at031) == 0x31 ? 1 : -1];
typedef char ControlBlock_at034_At[offsetof(ControlBlock, at034) == 0x34 ? 1 : -1];
typedef char ControlBlock_at035_At[offsetof(ControlBlock, at035) == 0x35 ? 1 : -1];
typedef char ControlBlock_at036_At[offsetof(ControlBlock, at036) == 0x36 ? 1 : -1];
typedef char ControlBlock_at03c_At[offsetof(ControlBlock, at03c) == 0x3c ? 1 : -1];
typedef char ControlBlock_at03f_At[offsetof(ControlBlock, at03f) == 0x3f ? 1 : -1];
typedef char ControlBlock_at046_At[offsetof(ControlBlock, at046) == 0x46 ? 1 : -1];
typedef char ControlBlock_at04c_At[offsetof(ControlBlock, at04c) == 0x4c ? 1 : -1];
typedef char ControlBlock_crouch_At[offsetof(ControlBlock, crouch) == 0x54 ? 1 : -1];
typedef char ControlBlock_at055_At[offsetof(ControlBlock, at055) == 0x55 ? 1 : -1];
typedef char ControlBlock_at056_At[offsetof(ControlBlock, at056) == 0x56 ? 1 : -1];
typedef char ControlBlock_straffeLeft_At[offsetof(ControlBlock, straffeLeft) == 0x57 ? 1 : -1];
typedef char ControlBlock_straffeRight_At[offsetof(ControlBlock, straffeRight) == 0x58 ? 1 : -1];
typedef char ControlBlock_at059_At[offsetof(ControlBlock, at059) == 0x59 ? 1 : -1];

/* the control block / weapon slot at the address p (a pointer or the dword the code holds) */
/* the one conversion of a dword (or the player's PlayerControls) to a control block */
#define CPTR(x) ((CtrlPtr)(uintptr_t)(x))
#define CADDR(p, m) ((uint8_t *)&(p)->m)
#define CADDR32(p, m) ((uint32_t)(uintptr_t)CADDR(p, m))
/* the byte view, for the tables of control byte offsets (Gear_Frame / Gear_Respawn's cleared bytes, W10_4Ready) */
#define CBYTES(p) ((uint8_t *)(p))
/* a weapon slot held as a dword (a record field, an argument): the one place it becomes a WSlotPtr */
#define WPTR(x) ((WSlotPtr)(uintptr_t)(x))
/* the i-th slot of the eight that follow first (0x128 bytes apart) */
#define WSLOT_AT(first, i) ((WSlotPtr)((first) + (i)))
/* the byte address of slot p's member m, for reads with another type or size than the member's own */
#define WADDR(p, m) ((uint8_t *)&(p)->m)
#define WADDR32(p, m) ((uint32_t)(uintptr_t)WADDR(p, m))
typedef char ControlBlock_Size[sizeof(ControlBlock) == 0x5c ? 1 : -1];

#endif
