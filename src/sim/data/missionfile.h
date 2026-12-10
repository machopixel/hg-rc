/* A side's objectives chunk in the mission file (Mission_LoadSide): a 0x26-byte header,
   then (size - 0x26) / 0x97 packed rows, one per objective. Mission_LoadSide turns them into MissionRows. */
#ifndef HG_SIM_DATA_MISSIONFILE_H
#define HG_SIM_DATA_MISSIONFILE_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct MissionFileSide {
    uint32_t tag;               /* +0x0 */
    uint32_t size;              /* +0x4: of the whole chunk */
    uint32_t side;              /* +0x8 */
    uint32_t timeLimit;         /* +0xc */
    uint8_t unused10[2];        /* +0x10 */
    char winSound[11];          /* +0x12 */
    char loseSound[9];          /* +0x1d */
} MissionFileSide;

typedef struct MissionFileRow {
    uint32_t type;              /* +0x0: the first row's must be 0x10 */
    char visible;               /* +0x4: 'V' */
    uint8_t unused05;
    uint8_t needAll;            /* +0x6 */
    uint8_t unused07[3];
    struct {
        char kind;              /* 'C', 'S', 'F', else none */
        uint8_t row;
        uint8_t side;
        uint8_t unused;
    } conditions[8];            /* +0xa */
    uint32_t timeLimit;         /* +0x2a */
    uint8_t category;           /* +0x2e */
    char mandatory;             /* +0x2f: 'M' */
    uint8_t needCount;          /* +0x30 */
    uint8_t orderFlags;         /* +0x31 */
    uint8_t unused32[2];
    char doneSound[11];         /* +0x34 */
    char failSound[20];         /* +0x3f */
    uint16_t targetSide;        /* +0x53 */
    uint16_t targetRow;         /* +0x55 */
    char text[0x40];            /* +0x57 */
} MissionFileRow;
#pragma pack(pop)

typedef char MissionFileSide_Size[sizeof(MissionFileSide) == 0x26 ? 1 : -1];
typedef char MissionFileRow_Size[sizeof(MissionFileRow) == 0x97 ? 1 : -1];
typedef char MissionFileRow_timeLimit_At[offsetof(MissionFileRow, timeLimit) == 0x2a ? 1 : -1];
typedef char MissionFileRow_doneSound_At[offsetof(MissionFileRow, doneSound) == 0x34 ? 1 : -1];
typedef char MissionFileRow_targetSide_At[offsetof(MissionFileRow, targetSide) == 0x53 ? 1 : -1];

/* The objectives file Mission_SaveConfig writes for the shell (0x15014 bytes): the own
   side's times and outcome, then each visible objective. */
typedef struct ObjectiveOut {
    uint32_t done;              /* +0x0: state 5 */
    uint32_t category;          /* +0x4 */
    uint32_t startTime;         /* +0x8 */
    uint32_t endTime;           /* +0xc */
    uint32_t mandatory;         /* +0x10 */
    char text[0x40];            /* +0x14 */
} ObjectiveOut;

typedef struct ObjectivesFile {
    char tag[4];                /* +0x0 */
    uint32_t count;             /* +0x4: entries used */
    uint32_t startTime;         /* +0x8 */
    uint32_t endTime;           /* +0xc */
    uint32_t outcome;           /* +0x10: in a network game, the winning side */
    ObjectiveOut entries[0x400];    /* +0x14 */
} ObjectivesFile;

typedef char ObjectiveOut_Size[sizeof(ObjectiveOut) == 0x54 ? 1 : -1];
typedef char ObjectivesFile_Size[sizeof(ObjectivesFile) == 0x15014 ? 1 : -1];

/* row i, right after the header */
#define MFILE_ROW(chunk, i) (&((const MissionFileRow *)(const void *)((const MissionFileSide *)(const void *)(chunk) + 1))[(i)])

#endif
