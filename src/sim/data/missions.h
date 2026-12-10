/* The mission objectives table, named (was HGSIM.DLL data 0x104727a0..0x1096fb9f). Filled from the mission file's
   objective blocks (Mission_LoadSide), evaluated each frame (Objective_EvaluateAll). */
#ifndef HG_SIM_DATA_MISSIONS_H
#define HG_SIM_DATA_MISSIONS_H


#include <stdint.h>

#define MISSION_SIDES 16
#define MISSION_ROWS 1024
#define MISSION_CONDITIONS 8
#define MISSION_IDS 40

#pragma pack(push, 1)

/* A condition of an objective on another objective's state. */
typedef struct MissionCondition {
    uint32_t kind;              /* 1 ('C') that one done or failed, 2 ('S') done, 3 ('F') failed, 0 the end of the list */
    uint32_t row;               /* that objective's row */
    uint32_t side;              /* its side (the low 4 bits are used) */
} MissionCondition;

/* One objective of a side (0x13f bytes). */
typedef struct MissionRow {
    uint8_t state;              /* +0x00: 0 new, 3 pending, 5 done, 6 failed, 7 picked by name (Objective_MarkAll),
                                   8 failed (another side's) */
    uint8_t category;           /* +0x01: the panel's class (1, 2, 4, 8) */
    uint32_t type;              /* +0x02: the objective's type (1, 2, 4, 8, 0x10, 0x20, 0x100 .. 0x400000) */
    uint8_t needAll;            /* +0x06: every condition needed (else any one) */
    MissionCondition conditions[MISSION_CONDITIONS];    /* +0x07 */
    int32_t startTime;          /* +0x67: g_objectiveTime of its first evaluation, -1 before */
    int32_t endTime;            /* +0x6b: g_objectiveTime of its outcome, -1 before */
    int32_t timeLimit;          /* +0x6f: in g_objectiveTime units, below 0 none */
    uint8_t active;             /* +0x73: evaluated this frame */
    uint8_t visible;            /* +0x74: shown on the panel ('V') */
    uint32_t mandatory;         /* +0x75: needed for the side's win ('M') */
    uint32_t needCount;         /* +0x79: the members it needs, 0 all */
    uint32_t orderFlags;        /* +0x7d: given to Side_Other for the members' orders */
    uint8_t unused81[8];        /* +0x81 */
    char doneSound[16];         /* +0x89: the sound / message name when done */
    char failSound[16];         /* +0x99: when failed */
    int16_t targetSide;         /* +0xa9: the side the side / row commands (0x10000 ..) act on */
    int16_t targetRow;          /* +0xab: the row they act on */
    char text[65];              /* +0xad: the objective's text */
    uint8_t idCount;            /* +0xee: the ids in use */
    uint16_t ids[MISSION_IDS];  /* +0xef: the objective's targets (index in the low byte, kind 0x200 / 0x400 .. in the
                                   high byte) */
} MissionRow;

/* One side's objectives (0x4fc3a bytes). */
typedef struct MissionSide {
    int32_t rowCount;           /* +0x00 */
    int32_t startTime;          /* +0x04: g_objectiveTime of the start */
    int32_t endTime;            /* +0x08: g_objectiveTime of the outcome, -1 before */
    int32_t timeLimit;          /* +0x0c: below 1 none */
    uint8_t unused10[8];        /* +0x10 */
    char winSound[16];          /* +0x18: the sound / message name of a win */
    char loseSound[16];         /* +0x28: of a loss */
    uint8_t outcome;            /* +0x38: 0 playing, 2 won, 3 lost, 4 out of time */
    uint8_t force;              /* +0x39: the low byte of the side's group record dword +0xc (0x109b7d4c) */
    MissionRow rows[MISSION_ROWS];  /* +0x3a */
} MissionSide;

/* The whole table, in the original's order: the original reads row -1 of a side (the bytes before it) when a
   side has no current row, here the same bytes. */
typedef struct MissionTable {
    int32_t currentRow[MISSION_SIDES];  /* the side's first open objective, -1 none (was 0x104727a0) */
    uint32_t announced[MISSION_ROWS];   /* the row's message was given (Objective_RowSound) (was 0x104727e0) */
    int32_t sideCount;                  /* the sides loaded (was 0x104737e0) */
    uint8_t unused[0x1c];
    MissionSide sides[MISSION_SIDES];   /* (was 0x10473800) */
} MissionTable;

#pragma pack(pop)

extern MissionTable g_missions;

/* The side record a target side of -1 stands for (an objective of mission M06 names side -1): as the original, the
   bytes before side 0 (the data in front of the table, in 1.2's layout). */
#define g_missionSideNone (*(MissionSide *)((uint8_t *)&g_missions.sides[0] - sizeof(MissionSide)))

/* The row a side's current row of -1 stands for (zero), read only. */
extern const MissionRow g_missionRowNone;

/* Row `row` of side `side`, or g_missionRowNone for -1 (a side with no current row). */
static inline const MissionRow *Mission_Row(int32_t side, int32_t row)
{
    return row == -1 ? &g_missionRowNone : &g_missions.sides[side].rows[row];
}

/* The side record of a target side (an objective's targetSide): g_missionSideNone for -1. */
static inline MissionSide *Mission_SideRecord(int32_t side)
{
    return side == -1 ? &g_missionSideNone : &g_missions.sides[side];
}

#endif
