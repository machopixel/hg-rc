/* The gear block a unit's +0x28 points at. Every field below sits at the offset the code read it at (checked
   below) and has the type the code read it with; an offset read with more than one type is an HgWord union
   (util/access.h) whose members are those reads. Fields named atNNN were read at that offset but their meaning is
   not clear yet. The block's layout is unchanged (allocated by Gear_AllocControl, Gear_ControlSize bytes; the
   weapon slots, parts and further tables follow it from +0xc51). */
#ifndef HG_SIM_DATA_GEARBLOCK_H
#define HG_SIM_DATA_GEARBLOCK_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

/* A ramp inside the gear block (the layout of data/camera.h's Ramp: start time, target, value, duration), with
   HgWord members: the code reads its target and value both as floats and as words. */
typedef struct HG_MAY_ALIAS GearRamp {
    HgWord start;
    HgWord target;
    HgWord value;
    HgWord duration;
} GearRamp;

typedef struct HG_MAY_ALIAS GearBlock {
    UnitPtr unit; /* +0x0: the unit record it belongs to (a pointer) */
    GearRamp ramp04; /* +0x4 */
    GearRamp ramp14; /* +0x14: a timed value (Ramp_Start / Value_MoveTimed) */
    GearRamp posX; /* +0x24: the unit's x, moved over time (Gear_TickTimers) */
    GearRamp posZ; /* +0x34: its z */
    GearRamp ramp44; /* +0x44 */
    GearRamp ramp54; /* +0x54 */
    GearRamp ramp64; /* +0x64 */
    GearRamp posY; /* +0x74: its y */
    WSlotPtr slots; /* +0x84: the first of its eight 0x128-byte weapon slots (a pointer) */
    PartPtr  parts; /* +0x88: its 17 part records (GearPart, data/gearparts.h; a pointer) */
    LinkPtr  links; /* +0x8c: its 36 link records (GearLink, data/gearparts.h; a pointer) */
    uint8_t  pad090[0x3fc];
    NodePtr  at48c; /* +0x48c: a node of its model (Control_Reset turns it with the unit's angles) */
    NodePtr  at490; /* +0x490: a node of its model (turned by the pitch, W16Move) */
    NodePtr  aimNode; /* +0x494: the node its aim point is taken from (Weapon_TargetPoint) */
    NodePtr  mountNodes[10]; /* +0x498: its weapon mounts' model nodes (Gear_BuildFromDesign; aimed at by slot +0x11c) */
    NodePtr  at4c0; /* +0x4c0: its gun node (World_Read's W15_Gun; both gun slots) */
    NodePtr  at4c4; /* +0x4c4: its second gun node */
    uint8_t  pad4c8[0x8];
    HgWord   at4d0; /* +0x4d0 */
    HgWord   at4d4; /* +0x4d4 */
    HgWord   at4d8; /* +0x4d8 */
    HgWord   at4dc; /* +0x4dc */
    HgWord   heat; /* +0x4e0: its heat (float; HUD heat gauge) */
    uint8_t  pad4e4[0x4];
    HgWord   throttle; /* +0x4e8: its throttle (float; HUD throttle gauge) */
    float    at4ec; /* +0x4ec */
    HgWord   mode; /* +0x4f0: 2 running; 4 / 5 destroyed or ejected */
    uint32_t at4f4; /* +0x4f4 */
    HgWord   slotCount; /* +0x4f8: weapon slots in use */
    HgWord   selectedSlot; /* +0x4fc: the selected weapon slot, -1 for none */
    HgWord   at500; /* +0x500 */
    uint32_t at504; /* +0x504 */
    uint32_t at508; /* +0x508 */
    HgWord   turretMode; /* +0x50c: 1 when the turret aim is not updated (Unit_SetTurretAim) */
    HgWord   at510; /* +0x510 */
    HgWord   at514; /* +0x514 */
    uint32_t at518; /* +0x518 */
    uint8_t  pad51c[0x4];
    HgWord   speedLimit; /* +0x520: its speed limit (float; Unit_LimitSpeed) */
    float    at524[4]; /* +0x524: four floats a GT resource fills (Resource_LoadFloats) */
    HgWord   at534; /* +0x534 */
    uint32_t at538; /* +0x538 */
    HgWord   radius; /* +0x53c: its radius (float) */
    HgWord   at540; /* +0x540 */
    uint32_t at544; /* +0x544 */
    HgWord   at548; /* +0x548 */
    HgWord   at54c; /* +0x54c */
    HgWord   at550; /* +0x550 */
    float    at554[3]; /* +0x554: a position (three floats) */
    uint16_t stateFlags; /* +0x560: 0x80 aiming, 0x200 no update, 0x4000 linked fire */
    uint16_t flags; /* +0x562: bit 0, 8, 0x1000 and the 0x60e group read by the AI and the HUD */
    HgWord   at564; /* +0x564 */
    HgWord   at568[8]; /* +0x568: cleared by Gear_Reset; [2] a random float (Damage_Part) */
    HgWord   savedSpeed; /* +0x588: the speed restored by Unit_RestoreSpeed */
    uint32_t speedMode; /* +0x58c: 1 a set speed, 2 the saved speed restored */
    uint32_t at590; /* +0x590: cleared by Gear_Reset */
    uint8_t  at594; /* +0x594 */
    uint8_t  pad595[0x36];
    uint32_t at5cb[6]; /* +0x5cb */
    int32_t  at5e3; /* +0x5e3 */
    uint32_t at5e7[4]; /* +0x5e7 */
    uint8_t  pad5f7[0x4];
    HgWord   at5fb; /* +0x5fb */
    uint32_t animKind; /* +0x5ff: the animation kind copied to the unit's +0x90 */
    uint8_t  pad603[0x4];
    uint32_t at607; /* +0x607 */
    HgWord   at60b; /* +0x60b */
    HgWord   at60f; /* +0x60f */
    HgWord   cockpitLayout; /* +0x613: the cockpit layout preset (Cockpit_LoadLayout) */
    uint32_t at617[17][20]; /* +0x617: 17 rows of 20 dwords read by part and index (W10_6CELL, damage_part.c) */
    int32_t  atb67[17]; /* +0xb67: a count per row of at617 */
    uint32_t atbab; /* +0xbab */
    uint32_t atbaf; /* +0xbaf */
    uint32_t atbb3; /* +0xbb3 */
    uint32_t atbb7[5]; /* +0xbb7 */
    uint32_t atbcb; /* +0xbcb */
    uint32_t atbcf; /* +0xbcf */
    uint32_t atbd3; /* +0xbd3 */
    HgWord   atbd7; /* +0xbd7 */
    HgWord   atbdb; /* +0xbdb */
    HgWord   atbdf; /* +0xbdf */
    HgWord   atbe3; /* +0xbe3 */
    uint32_t atbe7; /* +0xbe7 */
    char     designName[0xa]; /* +0xbeb: its design's name (World_ReadFile; Gear_Respawn loads it) */
    uint32_t atbf5[8]; /* +0xbf5: eight dwords read by index (net_send_2.c, gear_reset_2.c, weapon_handle.c) */
    HgWord   atc15; /* +0xc15 */
    HgWord   atc19; /* +0xc19 */
    uint32_t atc1d; /* +0xc1d */
    uint32_t atc21; /* +0xc21 */
    uint32_t atc25; /* +0xc25 */
    uint32_t atc29; /* +0xc29 */
    uint32_t atc2d; /* +0xc2d */
    uint32_t atc31; /* +0xc31 */
    uint32_t atc35; /* +0xc35 */
    HgWord   atc39; /* +0xc39 */
    uint32_t noShotCount; /* +0xc3d: set: its shots are not counted (Weapon_FireShot) */
    NodePtr  atc41; /* +0xc41: a node of its model (W16Move: the move's node or a random child) */
    uint32_t atc45; /* +0xc45 */
    HgWord   atc49; /* +0xc49 */
    uint32_t damageFlash; /* +0xc4d: the HUD damage flicker level (Hud_DamageFlicker) */
} GearBlock;

typedef char GearRamp_Size[sizeof(GearRamp) == 0x10 ? 1 : -1];

/* the gear block at the address p (a GearPtr, or the dword the code holds) */
/* a gear block held as a dword (a record field, a dispatcher argument): the one place it becomes a GearPtr */
#define GPTR(x) ((GearPtr)(uintptr_t)(x))
/* the byte address of gear block p's member m, for reads with another type or size than the member's own */
#define GADDR(p, m) ((uint8_t *)&(p)->m)
#define GADDR32(p, m) ((uint32_t)(uintptr_t)GADDR(p, m))
/* the address just past the block (+0xc51): the weapon slots, parts and further tables of the same allocation */
/* the block as bytes, only for the code that walks it with tables of offsets (Gear_Reset's lists of fields to clear) */
#define GBYTES(p) ((uint8_t *)(p))
#define GTAIL(p) ((uint8_t *)((p) + 1))

#endif
