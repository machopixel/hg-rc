#include "objective_evaluate.h"
#include "../data/missionfile.h"
#include "../data/missions.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../world/keyboard_flush.h"
#include "../data/groups.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"

// FUNCTION: HGSIM 0x10078f60
void __cdecl Mission_LoadSide(const uint8_t *p)
{
    const MissionFileSide *chunk = (const MissionFileSide *)(const void *)p;
    uint32_t count = (chunk->size - 0x26u) / 0x97u;
    uint32_t side = chunk->side;
    MissionSide *block = &g_missions.sides[side];
    int32_t i, c;

    if (MFILE_ROW(chunk, 0)->type != 0x10)
        Error_System(0x4a, (const char *)(0));
    block->force = (uint8_t)g_groups[side].force;
    block->timeLimit = (int32_t)chunk->timeLimit;
    block->startTime = -1;
    block->endTime = -1;
    Str_Copy(block->winSound, chunk->winSound);
    Str_Copy(block->loseSound, chunk->loseSound);
    for (i = 0; i < (int32_t)count; i++) {
        const MissionFileRow *m = MFILE_ROW(chunk, i);
        MissionRow *row = &block->rows[i];

        row->category = m->category;
        row->type = m->type;
        row->timeLimit = (int32_t)m->timeLimit;
        row->startTime = -1;
        row->endTime = -1;
        row->targetSide = (int16_t)m->targetSide;
        row->targetRow = (int16_t)m->targetRow;
        row->visible = m->visible == 'V';
        row->mandatory = m->mandatory == 'M';
        row->needCount = m->needCount;
        row->orderFlags = m->orderFlags;
        Str_Copy(row->doneSound, m->doneSound);
        Str_Copy(row->failSound, m->failSound);
        Str_Copy(row->text, m->text);
        row->needAll = m->needAll;
        for (c = 0; c < 8; c++) {
            uint32_t kind;

            switch (m->conditions[c].kind) {
            case 'C':
                kind = 1;
                break;
            case 'S':
                kind = 2;
                break;
            case 'F':
                kind = 3;
                break;
            default:
                kind = 0;
                break;
            }
            row->conditions[c].kind = kind;
            row->conditions[c].row = m->conditions[c].row;
            row->conditions[c].side = m->conditions[c].side;
        }
        row->state = 0;
        row->idCount = 0;
        row->ids[0] = 0x800;
    }
    g_missions.currentRow[side] = 0;
    block->rowCount = (int32_t)count;
    if (g_missions.sideCount < (int32_t)(side + 1u))
        g_missions.sideCount = (int32_t)(side + 1u);
}

// FUNCTION: HGSIM 0x1007cbcb
uint32_t __cdecl Mission_SideWord(int side)
{
    MissionSide *block = &g_missions.sides[side];
    int32_t i;

    for (i = 0; i < block->rowCount; i++) {
        uint32_t off = (uint32_t)i * (uint32_t)sizeof(MissionRow);  /* (the original's eax: the high half of the result) */

        if (block->rows[i].type == 0x20)
            return (off & 0xffff0000u) | block->rows[i].ids[0];
    }
    return ((uint32_t)i & 0xffff0000u) | block->rows[0].ids[0];
}
