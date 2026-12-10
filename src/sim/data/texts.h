/* The game's texts, named. */
#ifndef HG_SIM_DATA_TEXTS_H
#define HG_SIM_DATA_TEXTS_H

#include "filestate.h"
#include "gearstate.h"
#include "translated.h"

/* The texts in the player's language, one per key (Text_InitStrings; was 0x101c4554..0x101c528f) */
extern const char *g_txtRespawnTitle;                 /* (was 0x101c4554) */

/* the three message lines of the menu (the key "NO MESSAGE", copied in) */
extern char g_txtMessageLine3[256];  /* (was 0x101c4860) */
extern char g_txtMessageLine1[256];  /* (was 0x101c4a40) */
extern char g_txtMessageLine2[256];  /* (was 0x101c5180) */

#include <stdint.h>
#include "../view/screen_types.h"

/* the language's text table (Lang_ReadFile loads it; Lang_Find looks a key up in it) (was 0x1017d594) */
struct LangTable;
extern struct LangTable * g_langTextTable;  /* memory only: Lang_ReadFile's table */
/* the loading animation: its draw record (the screen image +0x18, its address at +0; the box), the
   frame position, the timer, the background and frame pictures, their names (the command line's -a / -b) and the
   frame (was 0x1017d598..0x1017d5e7) */
typedef struct AnimDrawRecord {
    ScreenRect pane;            /* its pane: &image, then the box */
    uint32_t word14;
    GfxImage image;             /* +0x18: g_screen.rect, copied */
    uint32_t imageTail[2];      /* +0x24: g_screen.rectHeader / rectWord */
} AnimDrawRecord;
#if UINTPTR_MAX == 0xffffffffu
typedef char AnimDrawRecordSize[sizeof(AnimDrawRecord) == 0x2c ? 1 : -1];
#endif
extern AnimDrawRecord g_animDraw;
extern void * g_animBackground;
extern void * g_animFrames;
extern uint32_t g_animFrameCount;
extern const char * g_animNameBackground;
extern const char * g_animNameFrames;
/* the cache: its file letter, the pack, the record and type tables, the Intel CPU flag and the time
   routine that stamps its entries, by number (src/sim/routines.h; Cache_TimeStamp) (was 0x1017d5f8..0x1017d60f) */
struct PtrArray;
extern struct PtrArray * g_cacheTypes;
uint64_t Cache_TimeStamp(void);
/* the error message text (was 0x1017d618) */
extern char g_errorText[0x800];

#endif
