/*
 * 1.2's particle effects. Every function here is a 1.2
 * function with no 1.0 counterpart, named Sim12_<its 1.2 address>; every 1.2 global it adds lives here as g_w32_<its
 * 1.2 address> with 1.2's layout.
 *
 * Particles exist only in 1.2's 3D configuration, the only one here (as the .TEX textures); hgrc.cfg "fx10=true"
 * selects 1.0's effects instead (g_w32Fx10).
 */
#ifndef HG_SIM_FX_W32_H
#define HG_SIM_FX_W32_H
#include "../data/shots.h"
#include "../libm/hg_math.h"
#include "../world/cache_dump.h"
#include "../render/plugin.h"
#include "../routines.h"
#include "../data/fxrecord.h"
#include "../data/records10.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl
#endif

#include "../render/render_defs.h"
#include "../render/render_modes.h"

/*
 * The effect pool (1.0 0x10217c20, 1000 records): 1.2 keeps it but holds particle systems in it, records of 0x406
 * bytes (1.0: 0x57e) with the engine node / update / draw / argument dwords at +0x332 / +0x336 / +0x33a / +0x366
 * (1.0: +0x552 / +0x556 / +0x55a / +0x57a). 1.2's records fit in 1.0's area, so the pool keeps its addresses; the
 * layout follows the effect switch: 1.2's, or 1.0's with fx10.
 */
#define W32_PARTICLES() (!g_w32Fx10)
/* the particles an effect of the running set has (1.2's: 16, 1.0's: 32) */
#define W32_REC_NPT (W32_PARTICLES() ? 0x10 : 0x20)
/* record i of the pool, and particle i of an effect */
#define FX_AT(i) (&g_fxRecords[(i)])
#define FX_PART(p, i) (&(p)->points[(i)])
/* 1.2 0x1014b58c: set by the draw dispatcher, (Camera_Mode() == 1) */
extern int32_t g_w32_1014b58c;

/*
 * 1.0 0x10090d15 / 1.2 0x10079cec: the effects switch: -1 returns it ([0x1014b9b8]); 0 with effects in the pool
 * first takes every active record out (bit 0 of +0x10 cleared, its engine node released with Node_UnlinkTree, the
 * record freed with Fx_Free) and clears the active count; then stores value in [0x1014b9b8] and prints it
 * into 0x10217b40 with the format at 0x1014b9bc. Returns value.
 */
int32_t __cdecl Fx_Switch(int32_t value);

/*
 * A particle type (1.2 0x1011e700, 22 of 0x1e bytes): +0 the 14-byte texture record it animates (-1 none),
 * +4 its number of textures, +8 red, +9 green, +0xa blue (PartSpec.ini, 0..255), +0xb unused, +0xc intensity,
 * +0xd size, +0xe its PartSpec.ini section name, +0x12 lock, +0x16 order, +0x1a loop.
 */
#define W32_TYPES 0x16
#define W32_TYPE_SIZE 0x1e
#pragma pack(push, 1)
typedef struct W32Type {
    int32_t group;
    uint32_t count;
    uint8_t red, green, blue, unused, intensity, size;
    const char *section;
    int32_t lock, order;
    uint32_t loop;
} W32Type;
#pragma pack(pop)
extern W32Type g_w32_1011e700[W32_TYPES];
#define W32_TYPE(i) ((uint8_t *)&g_w32_1011e700[i])

/* 1.2 0x1014b5a0: an empty text (the settings reader's default). */
extern char g_w32_1014b5a0[4];

/*
 * 1.2 0x10078e34: the settings of particle type `type` from <current folder>\PartSpec.ini: Red, Green, Blue,
 * Intensity, Size (bytes), Lock, Order, Loop (dwords), each with its current value as default, then the names
 * Texture00.. (max at most 0x20; each its first 8 characters into names + 9 * i). Returns the number of names
 * before the first empty one.
 */
int32_t __cdecl FxType_TextureNames(uint8_t *type, char *names, int32_t max);
/*
 * 1.2 0x100790be: the particle types' textures. Without the 3D mode every type is reset (group -1, no textures,
 * colour / intensity 0xf, size 1). Otherwise each type without a texture record gets the next free one of
 * 0x100..0x1ff (word +8 = -2), its PartSpec.ini textures registered (Texture_Register, current group) and the record
 * bound to the group (Texture_SetGroup); a type with none is reset.
 */
void __cdecl FxType_RegisterTextures(void);

#ifdef __GNUC__
typedef float __attribute__((may_alias)) w32fa;
#else
typedef float w32fa;
#endif
#define W32_F(p, off) (*(w32fa *)(BYTES(p) + (off)))

/*
 * 1.2's particle squares carry no depth (their corners keep z 1 and 1/z 1 from the template); 1.2's renderer had no
 * depth buffer and drew in the game's order. Around each square the sim sets this state of our own (renderer
 * SetState, slot 0x109e3d40) so the Vulkan renderer draws it the same way: no depth test or write.
 */
#define W32_STATE_PAINTER RENDER_STATE_PAINTER
#define W32_PAINTER(on) SetState(W32_STATE_PAINTER, (on))

/* ---- what the families share (fx/fx_family.c) ---- */
/* 1.2 0x1011e9d0: 24 size factors (float bits) picked at random per particle. */
extern const uint32_t g_w32_1011e9d0[24];
/*
 * A new particle system (1.2's spawn prologue): none when the active count + 1 reaches the created count; else the
 * pool record (Fx_New(update, draw, arg, force)) with +0x10 = 1, the type at +0x402, every particle's frame
 * +0x30 = -1, +0x3fe = 0 and the start frame +0x3fa by the type's Order (1: 0, 2: random, else -1; -1 for a type
 * without textures).
 */
FxPtr W32_NewSystem(FxUpdateRt update, FxDrawRt draw, void *arg, int force, int32_t type);
/*
 * The polygon flags for particle i (1.2's draw callbacks): `plain` for a type without a texture record; else its
 * group | 0x7000 after advancing the frame (Lock keeps the particle's own frame; else the system's +0x3fa steps
 * and at the end wraps (Loop 1), stays (Loop 2) or stops the system (bit 1 of +0x10, returns 0)); a frame still
 * -1 is random; it is stored in the particle's +0x30.
 */
uint32_t W32_ParticleFlags(FxPtr rec, int32_t i, uint32_t plain);
/*
 * A particle's size on screen (1.2's draw callbacks): size * the type's Size * a random factor (at least
 * 1), times the system's scale +0x3fe when 1.2's flag g_w32_1014b58c is set and the scale is not 0, else times the
 * camera's +0x18, truncated; below 1 it is half the type's Size.
 */
int32_t W32_ParticleSize(FxPtr rec, int32_t size);
/* The scaling part of W32_ParticleSize alone. */
int32_t W32_ParticleScale(FxPtr rec, int32_t size);
/* The four corners' template at +0x36a (1.2's spawns): the type's colour and intensity, fog byte 0xff, texture
   coordinates (0,1) (1,1) (1,0) (0,0), z and 1/z 1. */
void W32_SetTemplate(FxPtr rec);

/* 1.2 0x1011e998: the corners' texture coordinates (8 pairs u, v as float bits). */
extern const uint32_t g_w32_1011e998[16];
/*
 * 1.2 0x10078be0: qsort comparison of two screen points (16 bytes: x, y, depth, visible): 0 when either is not
 * visible, else 1 when b's depth is greater than a's, -1 otherwise (unordered included).
 */
int __cdecl Fx_ComparePointDepth(const void *a, const void *b);
/*
 * 1.2 0x10078c29: draws a particle system's `count` particles as squares. points: count screen points (16 bytes:
 * x, y, depth, visible dword), sorted far to near first (the C library qsort, Fx_ComparePointDepth) when flags has a
 * texture record (flags & 0x1ff). For each visible one: the four corners at rec + 0x36a (0x24 bytes each) at x -+
 * half and y +- half, half = the particle's size (rec + i * 0x32 + 0x38, int) / 2, their texture coordinates from
 * g_w32_1011e998 starting at a random corner (Rand_Mod(4)); with flags > 0x1ff the record's frame set to the
 * particle's (+0x30 word, Texture_SetFrame); then the polygon routine [0x1014cb4c](4, corners, flags).
 */
void __cdecl Fx_DrawParticleSquare(FxPtr rec, uint8_t *points, uint32_t flags, int32_t count);

/* ---- E: the tracer explosion (type 12) ---- */
/* 1.2 0x10083dde (the system's update): for 22 frames (and until stopped) moves the node by the velocity +0x34e,
   colour +0x346 = 0x1f, returns 1; then releases the node, clears bits 0..2 of +0x10, returns 0. */
int __cdecl Tracer_Update(FxPtr rec);
/* 1.2 0x10083e8a (its draw): the 8 particles at the node + their offsets, projected; the visible ones drawn as
   squares (Fx_DrawParticleSquare). Returns 0 when the frames ran out, else 1. */
int __cdecl Tracer_Draw(FxPtr rec);
/* 1.2 0x10084362: a tracer explosion at (x, y, z) moving by (dx, dy, dz) / 8 per frame, if it is within the
   camera's reach (+0x40), on screen and in line of sight; its scale is [0x1015eef4] / distance / 4. */
void __cdecl Tracer_Start(float x, float y, float z, float dx, float dy, float dz);

/*
 * What 1.2's explosion spawns share (fx/fx_explode.c): nothing beyond the camera's reach (+0x40), off screen or out of
 * line of sight; else a system of `type` (W32_NewSystem(update, draw, 0, 0, type)) with scale [0x1015eef4] /
 * distance / 4, the corner template, the node at (x, y, z) with speed |d * 100| (speed100) or |d|, velocity d / vdiv
 * (+0x34e), the particles' step d / sdiv in step[3]; the active count raised, the start frame +0x33e noted. Returns
 * the record or 0.
 */
/* The distance of (x, y, z) from the camera when it is within reach, on screen and in line of sight, else 0. */
float W32_InSight(float x, float y, float z);
FxPtr W32_Explosion(float x, float y, float z, float dx, float dy, float dz, int32_t type, FxUpdateRt update,
                       FxDrawRt draw, int speed100, double vdiv, double sdiv, float *step);
/* ---- E: the missile explosion (type 10; replaces 1.0's Fx_NewDustFast) ---- */
/* 1.2 0x10081afb (update): for 110 frames moves the node by the velocity, y plus a random 0..9, colour from the fade
   table 0x101d09c0 by age; then releases the node, returns 0. */
int __cdecl MissileBlast_Update(FxPtr rec);
/* 1.2 0x10081bdc (draw): as the tracer's; a node nearer than projected depth 20000 also
   projects each particle one tenth of the velocity on (the result is not used). */
int __cdecl MissileBlast_Draw(FxPtr rec);
/* 1.2 0x10082556: the missile explosion, its 8 particles along the velocity with random offsets (x, z -5..4, y
   -25..24). */
void __cdecl MissileBlast_Start(float x, float y, float z, float dx, float dy, float dz);

/* ---- E: the grenade explosion (type 8; replaces 1.0's Fx_NewTrailScatter) ---- */
/* 1.2 0x1007ffb3 (update): for 362 frames as the missile's (fade table 0x10215af0) and every particle jittered by
   -30..29 on each axis. */
int __cdecl GrenadeBlast_Update(FxPtr rec);
/* 1.2 0x1008011d (draw): the missile's far way. */
int __cdecl GrenadeBlast_Draw(FxPtr rec);
/* 1.2 0x100805dc: the grenade explosion, its 8 particles along the velocity with offsets -25..24. */
void __cdecl GrenadeBlast_Start(float x, float y, float z, float dx, float dy, float dz);

/* ---- E: the grenade's bounce dust (types 17..20 by the ground kind; new in 1.2, from its grenade shot) ---- */
/* 1.2 0x10084a87 (update): for 90 frames moves the node (y plus a random 0..9), colour and size from the tables
   0x10215bc0 / 0x10215bb0 by age. */
int __cdecl BounceDust_Update(FxPtr rec);
/* 1.2 0x10084b83 (draw): every particle moved by its own velocity (+0x1e), drawn with size +0x34a * 2000 / depth (scaled;
   below 1 half the type's Size); none below size 1. */
int __cdecl BounceDust_Draw(FxPtr rec);
/* 1.2 0x1008514d: dust at (x, y, z) when in sight: type by the ground kind (0xf..0x1b: 20, 0x25 / 0x2d:
   19, 0x21..0x23 / 0x28: 18, else 17), drifting back (-d / 5, y -10), 8 particles near the centre with random
   velocities around it. */
void __cdecl BounceDust_Start(float x, float y, float z, float dx, float dy, float dz, uint32_t unused, int32_t kind);

/* ---- the smoke (type 7; replaces 1.0's Fx_NewTrail) and gun (type 6) families, one update and draw ---- */
/* 1.2 0x1007e99d (update): for 543 frames moves the node (y plus 0..9), colour / size from 0x10215bd0 /
   0x10217b20 by age, every particle jittered by -10..9 on each axis. */
int __cdecl Smoke_Update(FxPtr rec);
/* 1.2 0x1007eb46 (draw): size +0x34a * 2000 / depth (below 1 half the type's Size); the first corner coloured from the colour table by the flags (past its 256 entries 1.2 reads its scene-object table;
   the same bytes are read from ours). */
int __cdecl Smoke_Draw(FxPtr rec);
/* 1.2 0x1007f8a9 (smoke) / 0x1007f19f (gun): the system along the velocity (node d / 256, particles d / 8). */
void __cdecl Smoke_Start(float x, float y, float z, float dx, float dy, float dz);
void __cdecl GunSmoke_Start(float x, float y, float z, float dx, float dy, float dz);

/* ---- the skate dust (type 5; replaces 1.0's Fx_NewTrailA) ---- */
/* 1.2 0x1007dbe7 (update): for 181 frames moves the node (y plus 0..9), size from 0x10217b20 by age, each
   particle's frame from its row (unless the system is locked) and jittered (x, z -50..49, y -10..9). */
int __cdecl SkateDust_Update(FxPtr rec);
/* 1.2 0x1007dd89 (draw): as the dust's, without moving the particles; a type without textures draws with the
   particle's frame as its flags. */
int __cdecl SkateDust_Draw(FxPtr rec);
/* 1.2 0x1007e25c: the skate dust along the velocity (node d / 256, particles d / 8), each particle on one of the two
   frame rows at 0x10215b20. */
void __cdecl SkateDust_Start(float x, float y, float z, float dx, float dy, float dz);

/* ---- the footstep dust (type 0x15, new in 1.2) ---- */
/* 1.2 0x10085992 / 0x10085b34 (update / draw): byte for byte the skate dust's (SkateDust_Update / SkateDust_Draw). */
int __cdecl FootDust_Update(FxPtr rec);
int __cdecl FootDust_Draw(FxPtr rec);
/* 1.2 0x10086007: the skate dust's spawn with type 0x15 (called from the unit animation, 1.0 Anim_PickForUnit). */
void __cdecl FootDust_Start(float x, float y, float z, float dx, float dy, float dz);

/* ---- the shockwave (type 4; replaces 1.0's Fx_NewDebris) ---- */
/* 1.2 0x1007bb48 (update): until the end frame +0x342 moves the node (y plus 0..9), size from 0x10215bb0 by age,
   colour 0xfe, every particle by its own velocity. */
int __cdecl Shockwave_Update(FxPtr rec);
/* 1.2 0x1007bca5 (draw): as the skate's, with the system's colour as the flags of a type without textures. */
int __cdecl Shockwave_Draw(FxPtr rec);
/* 1.2 0x1007c1a1: for strength k > 0, a ring at (x, y, z) when in sight: lasts k * 181 frames, 8 particles near the
   centre flying out horizontally at a random angle with speed k * 80 + 0..k * 80 - 1. */
void __cdecl Shockwave_Start(float x, float y, float z, float dx, float dy, float dz, int32_t strength);

/* ---- the sparks / puffs (types 13..16; replace 1.0's Fx_NewBurst, with the shot's ground kind) ---- */
/* 1.2 0x1007cc7c (the update with the renderer) is the dust's update, 0x1007cd78 its draw (byte for byte the same
   code in 1.2). 1.2's software-mode updates 0x1007c996 / 0x1007ca8b / 0x1007cb80 are not part of the port. */
int __cdecl Sparks_Update(FxPtr rec);
int __cdecl Sparks_Draw(FxPtr rec);
/* 1.2 0x1007d342: sparks at (x, y, z) when in sight (`kind` only chose the software mode's update): the type by
   the ground kind (0xf..0x1b: 14, 0x25 / 0x2d: 16, 0x21..0x23 / 0x28: 15, else 13); then as the dust. */
void __cdecl Sparks_Start(float x, float y, float z, float dx, float dy, float dz, int32_t kind, int32_t ground);

/* ---- F: the railgun (type 0), accelerator (2) and laser (3) beams (fx/fx_beam.c) ---- */
/* 1.2 0x10086750: the four corners' texture coordinates from a random start (as the particle draw's). */
void __cdecl Beam_RandomTexCoords(DrawVertex v[4]);
/* 1.2 0x10086810: a quad: the texture coordinates, the corners (x0, y0) .. (x3, y3), the frame (flags > 0x1ff), the
   polygon routine. */
void __cdecl Beam_DrawQuad(DrawVertex v[4], float x3, float y3, float x2, float y2, float x1, float y1, float x0, float y0,
                            uint32_t unused, uint32_t frame, uint32_t flags);
/* 1.2 0x10079f7d / 0x1007a092: the railgun's update (follows the shot record +0x366 for +0x342 frames, then the
   impact 0x100246b3) and draw (nothing). */
int __cdecl Railgun_Update(FxPtr rec);
int __cdecl Railgun_Draw(FxPtr rec);
/* 1.2 0x1007a26c / 0x1007aec2: the accelerator's and laser's updates (copy the shot record's two ends, the node at
   the first / second; the laser stops its sound at the end). */
int __cdecl Accelerator_Update(FxPtr rec);
int __cdecl Laser_Update(FxPtr rec);
/* 1.2 0x1007a379 (= 0x1007afdc): the beam between the two ends, projected: two quads (5 wide, then 2..3), across
   or up and down by the larger extent. */
int __cdecl Beam_Draw(FxPtr rec);
int __cdecl Beam_DrawB(FxPtr rec);
/* 1.2 0x1007a0a6 / 0x1007acf3 / 0x1007b956: the railgun, accelerator and laser systems (the laser also starts its
   sound "AFXWLLLC"). */
void __cdecl Railgun_Start(void *arg, const void *unused, uint32_t param);
void __cdecl Accelerator_Start(void *arg, const void *unused, uint32_t param, uint32_t param2);
void __cdecl Laser_Start(void *arg, const ShotRecord *shot, uint32_t param);


/* Steps the 0x80 debris pieces (Debris_Step) and retires the ones whose time ran out. */
void __cdecl Debris_TickAll(void);

/* Moves debris piece `index` (0x30-byte entries at g_debris) one frame: gravity, ground bounce, position. */
void __cdecl Debris_Step(int index);
#endif
