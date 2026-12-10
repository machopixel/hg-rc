/* A unit's actions. Each unit has three action sets (Unit.actionSets, Unit_SetActionSet
   picks them from g_tableValues) and a list of the actions open now (Unit.actions: its 0x18-byte row of
   g_actionStates, item pointers ended by 0; Unit_RebuildActions fills it). A set holds, per order state, how many
   items follow, and the items. The 12 sets and their rows are g_actionSets / g_actionSetStates / g_actionSetItems
   (unitactions.c); the original keeps them as byte-packed records with words at odd places. atNNN: not clear yet. */
#ifndef HG_SIM_DATA_UNITACTIONS_H
#define HG_SIM_DATA_UNITACTIONS_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

typedef struct ActionState {
    int16_t state;          /* the unit's orderState it applies to */
    int16_t count;          /* the items for it (they follow the earlier states' items) */
} ActionState;

typedef struct ActionSet {
    uint16_t count;         /* +0x0: its ActionStates */
    const ActionState *states; /* +0x2: the ActionStates */
    struct ActionItem *items;  /* +0x6: the ActionItems */
} ActionSet;

typedef struct ActionItem {
    int16_t kind;           /* +0x0: 0 ends a state's items; below 8 an Action_Kind routine */
    uint16_t key1;          /* +0x2: keys for Action_ResolveKey */
    uint16_t key2;          /* +0x4 */
    uint8_t routine;        /* +0x6: its Action_Entry routine */
    int16_t action;         /* +0x7: Unit_StartAction's action */
    uint16_t key3;          /* +0x9 */
    uint8_t at00b;
} ActionItem;

extern ActionState g_actionSetStates[31];
extern ActionItem g_actionSetItems[44];
extern ActionSet g_actionSets[12];      /* Table_ResetSets hands them out through g_tableDefaults */

#define ASET(p) ((const ActionSet *)(p))
#define ASET_STATE(p, i) (&((const ActionState *)ASET(p)->states)[(i)])
#define AITEM(p) ((const ActionItem *)(p))
/* the unit's open action list (item pointers, 0 at the end) */
#define ACTION_LIST(u) ((ActionItem **)(u)->actions)

#endif
