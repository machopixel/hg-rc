/* A HUD panel object (0x148 bytes, g_hudPanels; HudObj_Init): its state words, name, pane and layout, and the
   routine numbers of its methods (+0x104..+0x144, called by name through the HudObj_Method* dispatchers). The code
   holds one as a HudPtr (util/access.h) and reads it only through
   p->field. Every field sits at the offset the code read it at (checked below) with the type it was read with; an
   offset read two ways is an HgWord / HgHalf union (util/access.h). Layout unchanged. */
#ifndef HG_SIM_DATA_HUDOBJECT_H
#define HG_SIM_DATA_HUDOBJECT_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"
#include "../view/screen_types.h"

typedef struct HG_MAY_ALIAS HudObject {
    struct HudObject *self; /* +0x0: points to itself (HudObj_Init) */
    HgHalf   shown; /* +0x4: shown when not 0 */
    HgHalf   word6; /* +0x6: a second state word (alternates with the replay) */
    HgWord   at008; /* +0x8: HudObj_SetWord8 */
    HgWord   view; /* +0xc: its view rect (g_viewRects index; HudObj_SetWordC), -1 none */
    char     name[0x20]; /* +0x10: its name (HudObj_SetName; its last byte, +0x2f, always 0) */
    HgWord   mode; /* +0x30: its mode / counter (HudObj_NextMode wraps it at 0xe) */
    HgWord   at034; /* +0x34 */
    HgWord   at038; /* +0x38 */
    HgWord   at03c; /* +0x3c */
    HgWord   at040; /* +0x40 */
    HgWord   at044; /* +0x44 */
    HgWord   at048; /* +0x48 */
    HgWord   at04c; /* +0x4c */
    HgWord   at050; /* +0x50 */
    HgWord   at054; /* +0x54 */
    HgWord   at058; /* +0x58 */
    HgWord   at05c; /* +0x5c */
    HgWord   at060; /* +0x60 */
    HgWord   at064; /* +0x64 */
    HgWord   at068; /* +0x68 */
    HgWord   at06c; /* +0x6c */
    HgWord   at070; /* +0x70 */
    HgWord   at074; /* +0x74 */
    HgWord   at078; /* +0x78 */
    HgWord   at07c; /* +0x7c */
    HgWord   at080; /* +0x80 */
    HgWord   at084; /* +0x84 */
    HgWord   at088; /* +0x88 */
    HgWord   at08c; /* +0x8c */
    HgWord   at090; /* +0x90 */
    HgWord   at094; /* +0x94 */
    HgWord   at098; /* +0x98 */
    HgWord   at09c; /* +0x9c */
    HgWord   at0a0; /* +0xa0 */
    HgWord   at0a4; /* +0xa4 */
    HgWord   at0a8; /* +0xa8 */
    HgWord   at0ac; /* +0xac */
    HgWord   at0b0; /* +0xb0 */
    HgWord   at0b4; /* +0xb4 */
    HgWord   at0b8; /* +0xb8 */
    HgWord   at0bc; /* +0xbc */
    HgWord   at0c0; /* +0xc0 */
    HgWord   at0c4; /* +0xc4 */
    HgWord   at0c8; /* +0xc8 */
    HgWord   at0cc; /* +0xcc */
    HgWord   at0d0; /* +0xd0 */
    HgWord   at0d4; /* +0xd4 */
    HgWord   at0d8; /* +0xd8 */
    HgWord   at0dc; /* +0xdc */
    HgWord   at0e0; /* +0xe0 */
    HgWord   at0e4; /* +0xe4 */
    HgWord   at0e8; /* +0xe8 */
    ScreenRect *pane; /* +0xec: its pane (a rect record, view.h) */
    ScreenPoint *anchor; /* +0xf0: its anchor pair */
    struct AnimPair *pair; /* +0xf4: its pane pair, 0 none */
    uint32_t viewMode; /* +0xf8: the view mode it last drew with */
    HgHalf   left; /* +0xfc: pane left (HudObj_SetRect / HudObj_SetBounds) */
    HgHalf   top; /* +0xfe: pane top */
    HgHalf   width; /* +0x100: pane width */
    HgHalf   height; /* +0x102: pane height */
    uint32_t method104; /* +0x104: routine number of a method */
    uint32_t method108; /* +0x108: routine number of a method (HudObj_Method108) */
    uint32_t method10c; /* +0x10c: routine number of a method */
    uint32_t method110; /* +0x110: routine number of a method */
    uint32_t method114; /* +0x114: routine number of a method (HudObj_Method114) */
    uint32_t method118; /* +0x118: routine number of a method */
    uint32_t method11c; /* +0x11c: routine number of a method */
    uint32_t method120; /* +0x120: routine number of a method */
    uint32_t method124; /* +0x124: routine number of a method */
    uint32_t method128; /* +0x128: routine number of a method */
    uint32_t method12c; /* +0x12c: routine number of a method */
    uint32_t method130; /* +0x130: routine number of a method */
    uint32_t method134; /* +0x134: routine number of a method */
    uint32_t method138; /* +0x138: the panel's own routine (+0x138..+0x144) */
    uint32_t method13c; /* +0x13c: the panel's draw routine */
    uint32_t method140; /* +0x140: the panel's own routine */
    uint32_t method144; /* +0x144: the panel's own routine */
} HudObject;

/* the view of a panel held as a HudPtr */
/* the one conversion of a dword (a g_hudPanels entry, a routine's self argument) to a panel */
#define HUDPTR(x) ((HudPtr)(uintptr_t)(x))
/* panel i of g_hudPanels (data/hud9.h) */
#define HUD_PANEL(i) (g_hudPanels[i])
/* its pane (data: a dword) as the rect it points to */
#define HUD_PANE(p) ((p)->pane)
#define HUDADDR(p, m) ((uint8_t *)&(p)->m)
#define HUDADDR32(p, m) ((uint32_t)(uintptr_t)HUDADDR(p, m))

#endif
