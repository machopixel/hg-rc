/* the target readout, the range warning, the panel slide, the timers, named. */
#ifndef HG_SIM_DATA_READOUT_H
#define HG_SIM_DATA_READOUT_H

#include "hudstate.h"

#include <stdint.h>
#include "../util/access.h"

/* a navigation point of the mission (0x54 bytes; the world loader's NAVP / NAVO chunks fill them) */
typedef struct NavPoint {
    int32_t state;              /* 0x00 0: none */
    NodePtr node;               /* 0x04 the object node it follows (NAVO) */
    uint32_t owner;             /* 0x08 the unit that took it, | 0x200 */
    int32_t group;              /* 0x0c */
    float radius;               /* 0x10 */
    uint32_t value14;           /* 0x14 NAVP: a float (/ 65536) as bits; NAVO: the node's second coordinate */
    uint32_t pos[3];            /* 0x18 x, y, z: float bits */
    uint16_t flags;             /* 0x24 1 taken, 0x20 reached, 0x40 */
    uint16_t sides;             /* 0x26 1 << side, per side that reached it */
    char name[0x16];            /* 0x28 */
    char label[0x16];           /* 0x3e */
} NavPoint;

#if UINTPTR_MAX == 0xffffffffu
typedef char NavPointSize[sizeof(NavPoint) == 0x54 ? 1 : -1];
#endif
#define NAV_POINTS 0x80     /* the loader stops at 0x80; the users index by a byte (0..0xff) */
/* a nav point held as a dword */

extern uint32_t g_targetsLocked;  /* (was 0x1017e5b0) */
struct TimerNode;
extern struct TimerNode * g_timerCurrent;  /* (was 0x1017e5b8) */

/* empty texts the readout shows, and the two formatting buffers */
extern char g_textVersion[0x10];  /* Time_FormatFrames: major.minor.fraction (was 0x1017e5c0) */
extern char g_textClock[0x10];  /* Time_FormatHms: hours, minutes, seconds (was 0x1017e5d0) */



/* The mission's navigation points and how many the world loader filled (were globals of 1.2's data). */
typedef struct NavPoints {
    uint32_t count;             /* the points in use (1.2 0x1017e5a8) */
    NavPoint points[NAV_POINTS];    /* (1.2 0x109a8640) */
} NavPoints;

/* The target readout of the HUD: where it shows, until when, for which target, and its empty texts (were globals
   of 1.2's data, 1.2 0x1017e570..0x1017e5ac). */
typedef struct TargetReadout {
    uint32_t flag;
    uint32_t x;
    uint32_t y;
    uint32_t until;
    uint32_t target;
    uint32_t mode;
    char emptyA[4];             /* empty texts the readout shows */
    char emptyB[4];
    char emptyC[4];
} TargetReadout;

/* The sliding HUD panel: its state, offset, speed and order (were globals of 1.2's data, 1.2
   0x1017e5e0..0x1017e5ec). */
typedef struct PanelSlide {
    uint32_t state;
    uint32_t offset;
    uint32_t speed;
    uint32_t order;
} PanelSlide;

extern NavPoints g_nav;
extern TargetReadout g_readout;
extern PanelSlide g_panelSlide;

#endif
