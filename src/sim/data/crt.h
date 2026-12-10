/* The C runtime's globals, named. */
#ifndef HG_SIM_DATA_CRT_H
#define HG_SIM_DATA_CRT_H

#include <stdint.h>

extern char * g_crtTokenNext;  /* (was 0x1017e884) */
extern uint32_t g_crtErrno;  /* (was 0x1017e888) */
extern uint32_t g_crtDosErrno;  /* (was 0x1017e88c) */
extern uint32_t g_crtUmask;  /* (was 0x1017e890) */
extern uint32_t g_crtArgc;  /* (was 0x1017e8a4) */
extern char ** g_crtArgv;  /* (was 0x1017e8a8) */
extern char ** g_crtEnviron;  /* (was 0x1017e8b0) */
extern char * g_crtProgramName;  /* (was 0x1017e8c0) */
extern uint8_t g_crtExitReturn;  /* (was 0x1017e8c8) */
extern uint32_t g_crtExiting;  /* (was 0x1017e8cc) */
extern uint32_t g_crtExitDone;  /* (was 0x1017e8d0) */

/* The locale, multibyte, small-block heap, stdio, float-out, time-zone and error-message data. */

/* the run-time error box title: "Microsoft Visual C++ Runtime Library" (was 0x1012be9c) */
extern const char g_crtTextLibrary[40];

/* the program name when GetModuleFileName fails: "<program name unknown>" (was 0x1012bee4) */
extern const char g_crtTextNoProgram[24];

/* the run-time error box text start: "Runtime Error!\n\nProgram: " (was 0x1012c420) */
extern const char g_crtTextRuntimeError[32];

/* the run-time error messages (the banner writer and the error box look a code up here) (was 0x1015bf58..0x1015bfe7) */
typedef struct CrtErrorMessage {
    uint32_t code;
    const char *text;
} CrtErrorMessage;
#define CRT_ERROR_MESSAGES 18
extern const CrtErrorMessage g_crtErrorMessages[CRT_ERROR_MESSAGES];

/* A small-block heap region header: 1024 page entries of two dwords and a closing one; the regions
   the heap adds are allocated, the first one is static. */
typedef struct CrtSbhPage {
    uint32_t value;
    uint32_t free;
} CrtSbhPage;
typedef struct CrtSbhRegion {
    struct CrtSbhRegion *next;
    struct CrtSbhRegion *prev;
    CrtSbhPage *rover;          /* the page entry the next search starts at */
    CrtSbhPage *firstFree;      /* the lowest entry decommitted */
    uint32_t start;             /* the region's address range (-1 = unused) */
    uint32_t end;
    CrtSbhPage pages[1025];
} CrtSbhRegion;

/* The multibyte code pages the C runtime knows (_setmbcp): the code page, its case ranges as three dwords and four
   lists of byte ranges (first, last pairs, 0-ended), one per flag of g_crtCtypeFlags. */
typedef struct CrtCodePage {
    uint32_t codePage;
    uint32_t caseInfo[3];
    uint8_t ranges[4][8];
} CrtCodePage;
#define CRT_CODE_PAGES 5
extern const CrtCodePage g_crtCodePages[CRT_CODE_PAGES];  /* (was 0x1015be68..0x1015bf57) */
extern const uint8_t g_crtCtypeFlags[4];  /* the lead-byte flags of the four lists (was 0x1015be60) */

/* the multibyte character types (_mbctype: [0] for EOF, then one per byte; 0x101 used) (was 0x1017eac0) */
extern uint8_t g_crtMbType[0x104];

/* the multibyte code page (0 = single byte) (was 0x1017ebc4) */
extern uint32_t g_crtMbCodePage;

/* its locale id (was 0x1017ebc8) */
extern uint32_t g_crtMbLocale;

/* its case ranges (from g_crtCodePages) (was 0x1017ebd0) */
extern uint32_t g_crtMbCaseInfo[3];

/* set when the code page came from the system (OEM / ANSI / locale) (was 0x1017ebdc) */
extern uint32_t g_crtCodePageFromSystem;

/* the LC_CTYPE locale handle (0 = the C locale: ASCII only) (was 0x1017e950) */
extern uint32_t g_crtLocaleCtype;

/* the locale's ANSI code page (was 0x1017e960) */
extern uint32_t g_crtCodePage;

/* stdout's and stderr's 0x1000-byte buffers (allocated on first use) (was 0x1017e930) */
extern uint8_t * g_crtStdBuffers[2];

/* the count of streams given a temporary buffer (_cflush) (was 0x1017e964) */
extern uint32_t g_crtFlushCount;

/* the routine called between the error banner's two lines (0 = none) (was 0x1017ebe8) */
extern void * g_crtBannerHook;

/* the streams' default commit flag (_commode) (was 0x1017ec20) */
extern uint32_t g_crtCommitMode;

/* the default file mode (0x8000 binary, else text) (_fmode) (was 0x1017ed18) */
extern uint32_t g_crtFileMode;

/* asctime's result (Www Mmm dd hh:mm:ss yyyy and a new line) (was 0x1017e978) */
extern char g_crtTimeText[26];

/* _fltout's result (Crt_FltOut returns it) (was 0x1017ec10) */
typedef struct CrtStrFlt {
    int32_t sign;
    int32_t decpt;
    int32_t flag;
    char *mantissa;
} CrtStrFlt;

/* the time zone as GetTimeZoneInformation gives it (TIME_ZONE_INFORMATION) (was 0x1017ec30..0x1017ecdb) */
typedef struct CrtSystemTime {
    uint16_t year, month, weekday, day, hour, minute, second, ms;
} CrtSystemTime;
typedef struct CrtTimeZone {
    int32_t bias;
    uint16_t standardName[32];
    CrtSystemTime standardDate;
    int32_t standardBias;
    uint16_t daylightName[32];
    CrtSystemTime daylightDate;
    int32_t daylightBias;
} CrtTimeZone;
typedef char CrtTimeZoneSize[sizeof(CrtTimeZone) == 172 ? 1 : -1];   /* Plat_TimeZone fills 172 bytes */

/* the C runtime's exit routine (_aexit_rtn: the quick exit, Proc_ExitQuick, which does not return), by its routine
   number (src/sim/routines.h; Crt_AMsgExit calls it by name) (was 0x101596fc) */
extern uint32_t g_crtExitRoutine;
/* the routine Menu_SetRecordRoutine stores in a menu option list: its text routine, by number (RT_Menu_UnitStateText) (was
   0x10149a90) */
extern uint32_t g_recordFieldRoutine;

#endif
