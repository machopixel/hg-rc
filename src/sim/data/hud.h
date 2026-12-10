/* The HUD's gauge smoothers and the own side, named (was HGSIM.DLL data 0x1013baf8..0x1013bb37 and 0x1013bb40). */
#ifndef HG_SIM_DATA_HUD_H
#define HG_SIM_DATA_HUD_H

#include "hudstate.h"

#include <stdint.h>

/* A value that moves toward its target by 1/2^shift of the gap each step (Value_SmoothStep). */
typedef struct Smoother {
    int32_t value;
    int32_t target;
    int16_t shift;
    int16_t unused0a;
    uint32_t unused0c;
} Smoother;

/* the HUD gauges' smoothers: [0] shared by two gauges, [1] unused by the C, [2] and [3] one gauge each
   (was 0x1013baf8, 0x1013bb08, 0x1013bb18, 0x1013bb28) */
/* the own side (the mission table's side of the player), -1 none (was 0x1013bb40) */
extern uint32_t g_ownSide;

/* The HUD's flicker after damage (Hud_DamageFlicker arms it, Hud_GlitchTick runs it): the chance in percent, how many
   slots it arms, and the 10 label slots (was 0x10165be0..0x10165cd7) */
typedef struct HudGlitchSlot {
    uint32_t timer;             /* +0x00: ticks left */
    uint32_t phase;             /* +0x04: 0..2, the label shown */
    uint32_t unused08[2];
    uint32_t active;            /* +0x10 */
    uint32_t pending;           /* +0x14: armed, to start */
} HudGlitchSlot;
typedef struct HudGlitch {
    uint32_t chance;
    uint32_t count;
    HudGlitchSlot slots[10];
} HudGlitch;
extern HudGlitch g_hudGlitch;
/* the 16-bit colour of each palette index (Palette_Load0 fills it from the palette; SimMain's frame line is index
   0xf0) (was 0x101659e0..0x10165bdf) */
extern uint16_t g_hudColours[0x100];
/* the 17 HUD palettes (Hud_SavePalette fills them) (was 0x10176960..0x10178b5f) */
extern uint16_t g_hudPalettes[17][0x100];
/* two points in 16.16 of a gauge's rectangle, scaled into it in place (Hud_ScaleAnchors) (were 0x10144ec8, 0x10144ed0) */
/* the flicker slots' labels: the slot's label and the first of its three flicker labels (was 0x10144ed8) */
extern const uint32_t g_hudGlitchPairs[10][2];
/* the flashing text line (FlashText_Start starts it) (were 0x101658c0..0x101659df, 0x10176958) */
extern uint32_t g_tallyTime;
extern uint32_t g_tallyTick;
extern uint32_t g_tallyStep;
extern uint32_t g_tallyBlinks;
extern uint32_t g_tallyWhich;
extern uint32_t g_tallyShown;
extern char g_tallyText[0x108];
extern char g_tallyNone[4];
/* the pitch ladder's slide, the arrows' gaps, the palette mode, the alternative labels, the target marks, the marker
   counter (were 0x1017691c..0x10176954) */
extern uint32_t g_hudPaletteOn;
extern uint32_t g_hudAltLabels;
/* where a shot of the own side was last seen (Shot_StepProjectile sets it, Hud_DrawTargetMark draws it) (was 0x10176938), and the
   pointer the shot code writes it through (was 0x1017694c) */
extern HudShotMark * g_hudShotMarkAt;

#endif
