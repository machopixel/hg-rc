/* The objectives' sound names and texts, named (were HGSIM.DLL data 0x10149c08..0x10149ca3). */
#ifndef HG_SIM_DATA_OBJTEXT_H
#define HG_SIM_DATA_OBJTEXT_H


/* "AFXHDSAT": the sound of the player marking an area (Objective_TestOwn, Objective_TestRow, Objective_TestArea) (were 0x10149c08,
   0x10149c14, 0x10149c20) */
extern const char g_soundAreaMarked[12];
extern const char g_soundAreaMarkedAll[12];
extern const char g_soundAreaMarkedAny[12];
/* "%s %s": an objective's message, done / failed (Objective_RowSound) (were 0x10149c2c / 0x10149c44) */
extern const char g_formatObjectiveDone[8];
extern const char g_formatObjectiveFailed[8];
/* "avon" / "avos": a sound name containing it gets its mark letter by the player's +0x613 (W9f_MarkName): an
   objective done (0x10149c34 / 0x10149c3c), failed (0x10149c4c / 0x10149c54), the side won (0x10149c5c /
   0x10149c64), lost (0x10149c6c / 0x10149c74) */
extern const char g_markAvonDone[8];
extern const char g_markAvosDone[8];
extern const char g_markAvonFailed[8];
extern const char g_markAvosFailed[8];
extern const char g_markAvonWon[8];
extern const char g_markAvosWon[8];
extern const char g_markAvonLost[8];
extern const char g_markAvosLost[8];
/* "BET68": the name and the sound of the out-of-time message (Objective_SideSound, code 4) (were 0x10149c7c / 0x10149c84) */
extern const char g_nameOutOfTime[8];
extern const char g_soundOutOfTime[8];
/* "MW2M": the tag of the objectives file hgmsn.cfg (Mission_SaveConfig) (was 0x10149c8c) */
extern const char g_tagObjectivesFile[4];
/* "wb" and "hgmsn.cfg": its open mode and name (Mission_SaveConfig) (were 0x10149c94 / 0x10149c98) */
extern const char g_modeObjectivesFile[4];
extern const char g_nameObjectivesFile[12];

#endif
