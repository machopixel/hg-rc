/* The WTB reader's tag prefixes, log modes and messages, named. */
#ifndef HG_SIM_DATA_WTB_H
#define HG_SIM_DATA_WTB_H

#include <stdint.h>

/* A float the code also stores as bits. */
typedef union WtbWord {
    float f;
    uint32_t u;
} WtbWord;

#include "looknode.h"

/* The WTB object reader's state (Wtb_Read, Wtb_ReadObject, Wtb_SetScale, Wtb_SetOffset, Wtb_SetMarkMask;
   were single globals of 1.2's data, 1.2 0x10124700.. and 0x1014d5e0..). */
typedef struct WtbReader {
    uint32_t firstLog;          /* 1 until the first log is written */
    WtbWord scale[3];           /* applied to every vertex, then the offset; start as 1.0 */
    uint32_t status;
    uint32_t kind2;
    uint32_t kind1;
    float offsetX;
    float offsetY;
    float offsetZ;
    uint32_t markMask;
    TltRecord *recent[3];       /* the three looks used last, newest first */
    TltRecord *defaultMaterial; /* the default look (only written) */
} WtbReader;
extern WtbReader g_wtb;

/* Wtb_ReadObject's log: 1 until the first log is written (then a+), the open log file (was 0x10152648, 0x1017ed8c) */
extern void * g_wtbLog;
/* the world file's layer map, 0..7 to 0..7 (W15_Camo; was 0x10152658), and the models' layer 4 (was 0x1015267c) */
extern uint32_t g_layerMap[8];
extern uint32_t g_modelLayer;
/* the model being set up and its owner: set, kind 0x100 (a unit) or 0x200 (a world thing), key (was 0x1017ed80..88) */
typedef struct ModelOwner {
    uint32_t set;
    uint32_t kind;
    uint32_t key;
} ModelOwner;
extern ModelOwner g_modelOwner;
/* the texture look-up table: 27 bucket heads by the name's first letter (A..Z, then the rest), which W8z_LoadList fills
   and Look_Find searches (was 0x1017e740..0x1017e7ab) */
#define LOOK_BUCKETS 27
struct LookNode;
extern struct LookNode * g_lookList[LOOK_BUCKETS];

/* Wtb_ReadObject's three most recent materials, most recent first, and the default material it starts from
   (was 0x1017e860..68, 0x1017e86c) */

/* the WTB log's file name: the mission name and its extension (SimMain, with the log flag set) (was 0x1017ed20) */
extern char g_wtbLogPath[64];

#endif
