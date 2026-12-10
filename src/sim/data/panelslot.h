/* The two on-screen message slots (g_panelSlots, 2 x 0x3c bytes; Hud_ShowMessage fills one, Title_Show draws them,
   Mercs_LoadPanels lays them out). */
#ifndef HG_SIM_DATA_PANELSLOT_H
#define HG_SIM_DATA_PANELSLOT_H

#include <stddef.h>
#include <stdint.h>
#include "../view/screen_types.h"
#include "records9.h"

#define PANEL_SLOTS 2

/* a slot's pane (g_panelRects): a rect, the screen's image first, then a word nothing reads */
typedef struct PanelPane {
    ScreenRect rect;
    uint32_t unused14;      /* +0x14: 0 */
} PanelPane;

typedef struct PanelSlot {
    char *text;             /* +0x0: its text buffer (0x100 bytes) */
    ScreenPoint pos;        /* +0x4: where the text goes in the pane */
    uint32_t inUse;         /* +0xc */
    int32_t priority;       /* +0x10: the message's limit (a lower one is replaced first) */
    char font[0x10];        /* +0x14: the font's name */
    char shape[0x10];       /* +0x24: the background shape's name ([2] is the language letter) */
    int32_t expiry;         /* +0x34: Clock_GameElapsed when it goes */
    ScreenRect *pane;       /* +0x38: the pane it draws in */
} PanelSlot;

#if UINTPTR_MAX == 0xffffffffu   /* the 1.2 block layout */
typedef char PanelPane_Size[sizeof(PanelPane) == 0x18 ? 1 : -1];
typedef char PanelSlot_font_At[offsetof(PanelSlot, font) == 0x14 ? 1 : -1];
typedef char PanelSlot_expiry_At[offsetof(PanelSlot, expiry) == 0x34 ? 1 : -1];
typedef char PanelSlot_Size[sizeof(PanelSlot) == 0x3c ? 1 : -1];
#endif

#define PSLOT(i) (&g_panelSlots[(i)])

extern PanelSlot g_panelSlots[2];  /* the two message slots (data/panelslot.h) (was 0x10149d28) */
extern PanelPane g_panelRects[2];  /* the two slots' panes (data/panelslot.h) (was 0x10149cf8) */
#endif
