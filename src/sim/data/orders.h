/* The AI orders' name tables and texts, the manoeuvre picks, named. */
#ifndef HG_SIM_DATA_ORDERS_H
#define HG_SIM_DATA_ORDERS_H

#include "aistate.h"

#include <stdint.h>

/* a name and its code (Pairs_Find looks a code up) */
typedef struct OrderName {
    const char *text;
    int32_t code;
} OrderName;

/* the order state names by state (S16 unit +0x1a6) (was 0x10130458) */
extern const OrderName g_orderStateNames[0x10];
/* the three-letter state codes (-1: "nil") (was 0x101304d8) */
extern const OrderName g_orderStateCodes[0x11];
/* the goal point names (unit +0x1aa) (was 0x10130560) */
extern const OrderName g_orderGoalNames[0x7];
/* the target kinds (n, p, t) (was 0x101305b0) */
extern const OrderName g_orderTargetKinds[0x3];
/* the aim kinds (p, t, r) (was 0x101305c8) */
extern const OrderName g_orderAimKinds[0x3];
/* the unit state codes (block +0x4f0) (was 0x10130638) */
extern const OrderName g_orderUnitStates[0x8];
/* the event codes (was 0x10130678) */
extern const OrderName g_orderEventCodes[0x13];
/* the manoeuvre names (unit +0x1f8; -1: blank) (was 0x10130710) */
extern const OrderName g_orderManeuvers[0x1d];
/* the manoeuvres a unit may pick at random (was 0x10151b88) */
extern const int16_t g_aiManeuverPicks[4];

#endif
