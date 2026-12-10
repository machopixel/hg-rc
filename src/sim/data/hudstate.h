/* The HUD's own state: the fields that only HUD code uses, grouped by the functions that use them together. They
   were single globals of 1.2's data; their 1.2 addresses are in the comments. Every structure is put back
   to its starting value by Data_ResetAll. */
#ifndef HG_SIM_DATA_HUDSTATE_H
#define HG_SIM_DATA_HUDSTATE_H

#include <stdint.h>
#include "../view/screen_types.h"

/* The box that closes in on a new radar target (Hud_RadarBox; Hud_DrawBrackets draws it). */
typedef struct RadarBox {
    uint32_t x;                 /* centre (1.2 0x10118e18) */
    uint32_t y;
    int32_t halfW;              /* half sizes: start at half the screen height, shrink every frame */
    int32_t halfH;
    float scale;                /* shrink per millisecond (Hud_ScaleAnchors sets it) */
    uint32_t colour;            /* 0xc / 0x14 / 4 by target kind (1.2 0x10118e34) */
    uint32_t on;                /* starts as 0xffffffff */
    uint32_t id;                /* the target the box is for */
    int32_t delay;              /* (1.2 0x10118e74) */
} RadarBox;

/* The 30 cockpit panels: where each one goes per layout set (two sets per language), the points scaled to the
   screen, the two call words of each panel, and which panels are shown (Cockpit_LoadLayout, Cockpit_Setup,
   Cockpit_ScaleRects, Cockpit_DrawAll). */
typedef struct CockpitPanels {
    ScreenRect layouts[4][30];  /* per set: the 30 panel rectangles (1.2 0x1010b800) */
    ScreenPoint points[4][30];  /* per set: 30 (x, y) points (1.2 0x1010c160) */
    ScreenPoint scaled[30];     /* the points of the set in use, scaled (1.2 0x107f1d60) */
    struct AnimPair *call124[30]; /* the panels' pane pairs (their 0x124 call words; 1.2 0x1010e398) */
    uint32_t call10c[30];       /* the panels' 0x10c call words (1.2 0x1010e410) */
    uint32_t shown[30];         /* the panels shown (1.2 0x107f2320) */
    uint32_t setupRect[4];      /* (1.2 0x101190e8) */
    int32_t slideLimit[2];      /* the side panel's slide limit per layout (1.2 0x10123db0) */
} CockpitPanels;

/* Blink phases and counters of single HUD drawings: each is advanced by the one function that draws the thing. */
typedef struct HudBlink {
    uint32_t viewPane;          /* Hud_DrawViewPane's flicker (1.2 0x10148e58) */
    uint32_t rangeWarnFrame;    /* Hud_DrawWeaponGauge: 0..2 (1.2 0x1014caa4) */
    uint32_t chevronSecond;     /* Hud_DrawRateArrows: 0 / 1 (1.2 0x1014caa8) */
    uint32_t aimHold;           /* Hud_DrawTargetView (1.2 0x1014cac0) */
    uint32_t markerCounter;     /* Hud_DrawMarkers, Hud_DrawNavLabelText (1.2 0x10148de4) */
} HudBlink;

/* What the cockpit shows this frame (Cockpit_Update). */
typedef struct HudView {
    uint32_t mode;              /* the view mode: the unit's +0x4f0 (1.2 0x107f2398) */
    float heading;              /* the object heading, 0..360 (1.2 0x107f2298) */
    float unitHeading;          /* the unit heading, 0..360 (1.2 0x107f229c) */
    uint32_t miscFlag;          /* read by Cockpit_Update; nothing in the port writes it (1.2 0x1014d410) */
    uint32_t replayOn;          /* read by Hud_DrawViewPane; nothing in the port writes it (1.2 0x1078d040) */
} HudView;

/* where a shot of the own side was last seen (Shot_StepProjectile sets it through g_hudShotMarkAt, Hud_DrawTargetMark
   draws it) */
typedef struct HudShotMark {
    uint32_t active;
    float x, y, z;
    uint32_t owner;
} HudShotMark;

/* The marks on the HUD map. */
typedef struct HudMarks {
    HudShotMark shot;           /* (1.2 0x10148dc8) */
    uint32_t targetMarks;       /* read by Hud_DrawMap; nothing in the port writes it (1.2 0x10148de0) */
} HudMarks;

/* The work memory of the rotated radar picture (Cockpit_Setup allocates it, Hud_BuildRadarImage draws with it). */
typedef struct RadarImage {
    void *block;                /* 0xfe01 bytes from the heap (1.2 0x107c2200) */
    uint32_t size;              /* 0x51f, then scaled to the screen (1.2 0x107c2420) */
    uint8_t ladderShape[0x1000c];   /* (1.2 0x10138da0) */
} RadarImage;

/* the side panel's quad: its four corners (Hud_LayoutGauges and Hud_DrawSidePanel set them) */
typedef struct PanelCorner {
    int32_t x;
    int32_t y;
    uint32_t word08, word0c, word10, word14;
} PanelCorner;

/* Where the gauges go. */
typedef struct HudLayout {
    int32_t radarPoint[2];      /* 16.16 points of a gauge's rectangle, scaled into it in place by Hud_ScaleAnchors */
    int32_t ladderPoint[2];     /* (1.2 0x10118db8, 0x10118dc0) */
    int32_t textLineLimit[2];   /* the mission list's line length per layout (1.2 0x10123db8) */
    PanelCorner quad[4];        /* (1.2 0x10123dc0) */
    uint8_t ramp[256];          /* Hud_LayoutGauges' brightness ramp (1.2 0x10162fa0) */
    void *widgetsRight;         /* Cockpit_Setup: the right widget list (1.2 0x10131708) */
} HudLayout;

extern RadarBox g_radarBox;
extern CockpitPanels g_cockpit;
extern HudBlink g_hudBlink;
extern HudView g_hudView;
extern HudMarks g_hudMarks;
extern RadarImage g_radarImage;
extern HudLayout g_hudLayout;

#endif
