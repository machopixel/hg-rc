/* Game state words: the session name, packet and key slots, the bone keys, the game mode, the saved settings
   record, the sound requests, the screen effects, the player's steering and the mouse (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_STATE9_H
#define HG_SIM_DATA_STATE9_H

#include "radio.h"
#include "targetrecord.h"
#include "renderown.h"
#include "aistate.h"
#include "soundstate.h"
#include "gearstate.h"
#include "viewstate.h"
#include "hudstate.h"
#include "gamewindow.h"
#include "../util/access.h"

#include <stdint.h>

/* a sky phase: Sky_SetPhase hands both to Palette_SetBase (1.2 indexes the pairs by 8) */
typedef struct SkyPhase {
    int32_t start;
    int32_t end;
} SkyPhase;

extern int32_t g_packetSlot;  /* the next of the 64 packet slots of 0x744 bytes (was 0x1015d17c) */
extern uint32_t g_modelsLoaded;  /* counted up per model set up (was 0x1015d18c) */
extern uint32_t g_animBoneKeys[4];  /* the bone ids of g_animBoneIds (was 0x1015d190) */
extern int32_t g_gameMode;  /* the game mode (the texture set and the HUD kind by it) (was 0x1015d1ac) */
extern void * g_settingsRecord;  /* the saved settings record (was 0x1015d1b8) */
extern uint32_t g_cdTrackRead;                  /* the CD title's track number was read (was 0x1015d1c0) */
extern int32_t g_modeRequest;  /* a mode change is asked for (was 0x1015d1cc) */
extern RadioRequest g_soundRequests[8];  /* eight 0x6b-byte sound request slots (was 0x1015d1d0) */
struct ScreenNoise;
extern struct ScreenNoise * g_screenNoiseX;  /* the screen-noise offset (was 0x10179ca0) */
extern struct ScreenNoise * g_screenNoiseY;  /* (was 0x10179ca4) */
extern uint32_t g_matchKills;  /* the kills counted down to the end of the match (was 0x10179cac) */
extern uint32_t g_moveStarted;                  /* set when a unit move starts (was 0x10179cb4) */
extern uint32_t g_key2cPressed;  /* game key 0x2c was pressed (was 0x10179cbc) */
extern uint32_t g_objectFileReload;  /* object.dat is read again when set (was 0x10179cc0) */
extern uint32_t g_alarmOn;  /* (was 0x10179cc4) */
extern uint32_t g_unitRequests;  /* (was 0x10179ccc) */
extern uint32_t g_missionOver;  /* (was 0x10179cd4) */
extern uint32_t g_mechKind;  /* 1 for a kind-3 unit, else -1 (was 0x10179cd8) */
extern uint32_t g_steerOn;  /* (was 0x10179ce0) */
extern uint32_t g_analogSeen;  /* (was 0x10179ce4) */
extern float g_steerOffset;  /* the player's turn offset (was 0x10179cec) */
extern uint32_t g_onceDone;                     /* (was 0x10179d04) */
extern uint32_t g_stateFiveCount;               /* units entering state 5 (was 0x10179d08) */
extern uint32_t g_objectsRestore;  /* the objects get their saved values back (was 0x10179d20) */
extern uint32_t g_cheatUsed;  /* a cheat code was typed (was 0x10179d2c) */
extern uint32_t g_sideTextShown;  /* (was 0x10179d30) */
extern char g_emptyText[4];  /* the empty text (was 0x10179d34) */
extern void * g_mouseAxisTexts[2];  /* g_text.mouseDownUpMovement, g_text.mouseLeftRightMovement (was 0x10179d38) */
extern void * g_mouseButtonTexts[3];  /* left, middle, right (was 0x10179d40) */
extern void * g_mouseAxisShort[2];  /* g_text.downUp2, g_text.leftRight2 (was 0x10179d50) */
extern void * g_mouseButtonShort[3];  /* the buttons' short names (was 0x10179d58) */
extern ProjFileEntry g_projectFiles[200];  /* the project file entries (20 bytes: name, next at +0x10) (was 0x10179d78) */
extern float g_fxScale;  /* the effects' scale over distance (was 0x1015eef4) */
extern uint32_t g_ownMarkOn;  /* the own unit is marked (was 0x1015ef0c) */
extern uint32_t g_regenShown;  /* (was 0x1015ef10) */
extern UnitPtr g_selectedUnit;  /* the record marked ">" in the order list (was 0x1015ef14) */
extern uint32_t g_selectedPlayer;  /* (was 0x1015ef18) */
extern void * g_widgetsLeft;  /* (was 0x1015ef1c) */
extern uint32_t g_forceFeedback;  /* the force-feedback module state (was 0x1015ef3c) */
extern char g_pathBuffer[0x100];  /* the directory and the name (was 0x1015ef50) */
extern SkyPhase g_skyPhases[4];  /* the four sky phases (was 0x1013ab98) */
extern int32_t g_skyPhase;  /* (was 0x1013abb8) */
extern float g_soundPanScale;  /* (was 0x1013abbc) */
extern float g_gravity;  /* (was 0x1013abc0) */
extern float g_massScale;  /* (was 0x1013abc4) */
extern int32_t g_dayLength;  /* 86400 (was 0x1013abc8) */
extern int32_t g_yearDays;  /* 365 (was 0x1013abcc) */
extern int32_t g_temperature;  /* (was 0x1013abd8) */
/* the 254 slots of 0x50 bytes (g_slotTableCount, at most 0xfe) (was 0x109e9ba0). The original also reached it as
   0x109e9bec (record 0's +0x4c with the index scaled on top) */
extern TargetRecord g_slotTable[254];  /* TargetRecord: data/targetrecord.h; 1.2 rows of 0x50 (imul 0x50 at 0x100c5ab4) */

#endif
