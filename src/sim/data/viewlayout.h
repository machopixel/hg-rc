/* The view layouts (viewlayout.c): the three game-mode views and what they point at, as one typed object. Layout as the
   original's data
   0x1014c070..0x1014c4c8; every size and field offset is checked below. Fields the code reads are named; the rest
   keep their place under a neutral name. */
#ifndef HG_SIM_DATA_VIEWLAYOUT_H
#define HG_SIM_DATA_VIEWLAYOUT_H

#include <stddef.h>
#include <stdint.h>

#include "../view/screen_types.h"
#include "animpair.h"

/* a pane: its rectangle (16.16 fractions of the screen until fitted, then pixels) and one spare word */
typedef struct ViewPane {
    ScreenRect rect;
    uint32_t spare;
} ViewPane;

/* one view of a game mode (0x90 bytes; it follows its pane) */
typedef struct ViewLayout {
    ViewPane *pane;            /* +0x00: the pane it draws in (the one just before it) */
    ScreenRect *savedPane;     /* +0x04: where its pane's rectangle is kept while a pane pair moves it (Hud_ColourBlock) */
    uint32_t valueCount;       /* +0x08 */
    const char *names[2];      /* +0x0c: two more names (the third view's; 0 in the others) */
    AnimPair *pair;            /* +0x14: the pane pair of one of the panels (View_BlinkTick: 0 = none) */
    int32_t zoom;              /* +0x18: the range in use (halved / doubled within min..max) */
    int32_t word1c;            /* +0x1c */
    int32_t zoomDefault;       /* +0x20 */
    int32_t zoomMin;           /* +0x24 */
    int32_t zoomMax;           /* +0x28 */
    uint32_t zoomRatioBits;    /* +0x2c: a float, zoomDefault / zoom (View_LayoutAll) */
    const char *name;          /* +0x30 */
    /* +0x34: the readout; View_SetReadoutTexts sets it: the X / R / bearing labels and their value buffers, the M and km
       labels ([6] stays -1.0f) */
    void *readout[9];
    ScreenPoint points[3];     /* +0x58: scaled to the pane at the mode set-up (View_LayoutMode) */
    const char **labels;       /* +0x70: the label names, 0 at the end (Hud_DrawNavLabel) */
    uint32_t *settings;        /* +0x74: the settings (its +0x30 goes to View_End) */
    int32_t *list;             /* +0x78: its [2] is the target (-1: none) */
    uint32_t routines[4];      /* +0x7c..+0x88: routine numbers (viewcalls.h) */
    uint32_t word8c;           /* +0x8c */
} ViewLayout;

/* a panel: two rectangles and a small node (an id and five references: its two rectangles, two buffers, itself) */
typedef struct ViewPanel {
    ScreenRect a;
    uint32_t aSpare;
    ScreenRect b;
    uint32_t bSpare;
    AnimPairSetup setup;       /* the move between a and b: its length and the rectangle it writes */
    AnimPair pair;             /* its state and &setup */
} ViewPanel;

/* the whole block */
typedef struct ViewBlock {
    const char *labels[3][22];     /* +0x000: three label lists */
    uint32_t settings[14];         /* +0x108 */
    int32_t lists[3][6];           /* +0x140 */
    ViewPanel panels[3];           /* +0x188 */
    struct {
        ViewPane pane;
        ViewLayout view;
    } slots[3];                    /* +0x260: modes 1, 2, 4 */
} ViewBlock;

extern char g_viewLabelNames[64][12];  /* (was g_strHRHFRGPT, 0x1014c4e0) */
/* what the three panels' pairs write (the moving rectangle) and keep (two states: the first two panels share one),
   and where each view keeps its pane meanwhile (were byte blocks g_objectBlock1TargetTarget, g_objectBlock2Target and
   the ends of g_objectBlockC / g_objectBlockA) */
extern ScreenRect g_viewPanelOut[3];
extern AnimPairState g_viewPanelState[2];
extern ScreenRect g_viewSavedPane[3];
extern ViewBlock g_viewBlock;  /* (was 0x1014c070: g_objectBlock1Target / 1 / 2 / 3) */
extern ViewLayout * g_viewModeLayouts[6];  /* per game mode (w6f_modes also reads entry 4 on its own) (was 0x1014c4c8) */

#endif
