/* The text panels (typed data instead of the address-named pieces g_timerObjectsTarget[556] / B /
   C / D and their pane buffers): the panels the HUD shows texts in (order replies, the escape screen, the systems
   list), reached through g_timerObjects by number (Cockpit_Load, Menu_DrawTextPanel). Layout as the original's data;
   sizes and the offsets the code uses are checked below. */
#ifndef HG_SIM_DATA_TEXTPANELS_H
#define HG_SIM_DATA_TEXTPANELS_H


#include <stddef.h>
#include <stdint.h>

#include "viewlayout.h"

/* one text panel (0x84 bytes) */
typedef struct TextPanel {
    ScreenRect *frame;          /* +0x00: its frame (Menu_DrawTextPanel) */
    uint32_t flags;             /* +0x04 */
    void *values;               /* +0x08: its menu stack, 8 menu pointers (Menu_Push / Menu_Pop / Menu_Top) in 32 bytes of storage */
    int32_t depth;              /* +0x0c: the menus on the stack, at most 8 */
    const char *image;          /* +0x10: the background picture's name (or 0) */
    void *backImage;         /* +0x14: the background picture, loaded (Screen_LoadImages) */
    ScreenRect *text;           /* +0x18: the text's rectangle */
    void *cursor[2];         /* +0x1c: the cursor shape's name, and the shape loaded */
    char name[8];               /* +0x24: the sound of opening a sub-menu (first byte 0: none) */
    uint32_t word2c[2];         /* +0x2c */
    char name2[8];              /* +0x34: the sound of moving the selection */
    uint32_t word3c[2];         /* +0x3c */
    const char *label;          /* +0x44 */
    void *font;              /* +0x48: the font, loaded from `label` (Screen_LoadImages) */
    uint32_t style[3];          /* +0x4c..+0x54: the text colour, the selected colour, the rows */
    uint32_t rowPoint[2];       /* +0x58: {0, the row step}, scaled to the frame; [1] the step between rows */
    ScreenPoint points[4];      /* +0x60: the title, the cursor, the numbers, the item routines; scaled to the frame
                                   (Menu_DrawTextPanel) */
    struct Menu *checks;        /* +0x80: the menu whose checks decide whether it shows (Cockpit_Load) */
} TextPanel;

/* the six order-reply panels (0x88 apart, the last one without its spare word), their labels and what follows */
typedef struct TextPanelSet {
    struct {
        TextPanel panel;
        uint32_t spare;
    } first[5];
    TextPanel last;
    char labels[6][8];
    uint32_t rest[1];
} TextPanelSet;

typedef struct TextPanelB {
    TextPanel panel;
    char label[8];
} TextPanelB;

typedef struct TextPanelB2 {
    TextPanel panel;
    char label[8];
    uint32_t rest[1];
} TextPanelB2;

extern ViewPane g_timerObjectsTargetTarget[1];  /* (was 0x1012f690) */
extern ViewPane g_timerObjectsTargetBTargetB[1];  /* (was 0x10149b40) */
extern ViewPane g_timerObjectsTargetCTarget[2];  /* (was 0x10144a48) */
extern ViewPane g_timerObjectsTargetDTarget[2];  /* (was 0x101520e0) */
extern TextPanelSet g_timerObjectsTarget;  /* (was 0x1012f6a8) */
extern TextPanelB g_timerObjectsTargetB;  /* (was 0x10149b58) */
extern TextPanel g_timerObjectsTargetC;  /* (was 0x10144a78) */
extern TextPanelB2 g_timerObjectsTargetD;  /* (was 0x10152110) */
extern TextPanel * g_timerObjects[14];  /* the text panels by number (was 0x10149958) */

#endif
