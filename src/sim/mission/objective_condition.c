#include "objective_condition.h"
#include "../util/access.h"
#include "../data/objectives.h"
#include "../data/missions.h"
#include "../data/readout.h"
#include "../data/sim9.h"

// FUNCTION: HGSIM 0x1007b42c
int __cdecl Objective_Condition(int a, int b, int i)
{
    const MissionCondition *cond = &g_missions.sides[a].rows[b].conditions[i];
    uint32_t kind = cond->kind;
    uint32_t cellRow = cond->row;
    uint32_t cellMap = cond->side & 0xf;
    uint32_t value = g_missions.sides[cellMap].rows[cellRow].state;

    if ((kind == 1 && (value == 5 || value == 6)) || (kind == 2 && value == 5) || (kind == 3 && value == 6))
        return 1;
    return 0;
}

// FUNCTION: HGSIM 0x1007b4d6
int __cdecl Objective_RowPasses(int a, int b)
{
    const MissionRow *row = &g_missions.sides[a].rows[b];
    uint32_t all = row->needAll;
    uint32_t result = 1;
    int i;

    if (row->state == 5 || row->state == 6)
        return 0;
    if (row->type == 0x10 || row->type == 0x8000 || row->type == 0x8001 || row->type == 0x8002)
        return 1;
    for (i = 0; i < 8; i++) {
        int hit;

        if (row->conditions[i].kind == 0)
            break;
        hit = Objective_Condition(a, b, i);
        if (all != 0) {
            result &= (uint32_t)hit;
            if (result == 0)
                return 0;
        } else if (hit != 0) {
            return 1;
        }
    }
    return all != 0 ? 1 : 0;
}
