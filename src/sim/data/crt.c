/* The C runtime's globals. */
#include "crt.h"
#include "../routines.h"


uint32_t g_crtMbLocale;

uint32_t g_crtMbCaseInfo[3];

typedef char CrtTimeZoneSize[sizeof(CrtTimeZone) == 0xac ? 1 : -1];
uint32_t g_recordFieldRoutine = RT_Menu_UnitStateText;
uint32_t g_crtExitRoutine = RT_Proc_ExitQuick;
const uint8_t g_crtCtypeFlags[4] = { 1, 2, 4, 8 };
const CrtCodePage g_crtCodePages[CRT_CODE_PAGES] = {
    { 932, { 0x82798260, 0x21, 0x0 }, { { 0xa6, 0xdf, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0xa1, 0xa5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x81, 0x9f, 0xe0, 0xfc, 0x00, 0x00, 0x00, 0x00 }, { 0x40, 0x7e, 0x80, 0xfc, 0x00, 0x00, 0x00, 0x00 } } },
    { 936, { 0xa3daa3c1, 0x20, 0x0 }, { { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x40, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } } },
    { 949, { 0xa3daa3c1, 0x20, 0x0 }, { { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x41, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } } },
    { 950, { 0xa2e4a2cf, 0xa2e5001a, 0x5ba2e8 }, { { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x40, 0x7e, 0xa1, 0xfe, 0x00, 0x00, 0x00, 0x00 } } },
    { 1361, { 0xda5eda51, 0xda5f0020, 0x32da6a }, { { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9, 0x00, 0x00 }, { 0x31, 0x7e, 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00 } } }
};
const CrtErrorMessage g_crtErrorMessages[CRT_ERROR_MESSAGES] = {
    { 2, "R6002\r\n- floating point not loaded\r\n" },
    { 8, "R6008\r\n- not enough space for arguments\r\n" },
    { 9, "R6009\r\n- not enough space for environment\r\n" },
    { 10, "\r\nabnormal program termination\r\n" },
    { 16, "R6016\r\n- not enough space for thread data\r\n" },
    { 17, "R6017\r\n- unexpected multithread lock error\r\n" },
    { 18, "R6018\r\n- unexpected heap error\r\n" },
    { 19, "R6019\r\n- unable to open console device\r\n" },
    { 24, "R6024\r\n- not enough space for _onexit/atexit table\r\n" },
    { 25, "R6025\r\n- pure virtual function call\r\n" },
    { 26, "R6026\r\n- not enough space for stdio initialization\r\n" },
    { 27, "R6027\r\n- not enough space for lowio initialization\r\n" },
    { 28, "R6028\r\n- unable to initialize heap\r\n" },
    { 120, "DOMAIN error\r\n" },
    { 121, "SING error\r\n" },
    { 122, "TLOSS error\r\n" },
    { 252, "\r\n" },
    { 255, "runtime error " }
};
char * g_crtTokenNext = {0};
uint32_t g_crtErrno = 0;
uint32_t g_crtDosErrno = 0;
uint32_t g_crtUmask = 0;
uint32_t g_crtArgc = 0;
char ** g_crtArgv = {0};
char ** g_crtEnviron = {0};
char * g_crtProgramName = {0};
uint8_t g_crtExitReturn = 0;
uint32_t g_crtExiting = 0;
uint32_t g_crtExitDone = 0;
uint32_t g_crtFlushCount = 0;
uint8_t * g_crtStdBuffers[2] = {0};
uint32_t g_crtLocaleCtype = 0;
uint32_t g_crtCodePage = 0;
char g_crtTimeText[26] = {0};
uint8_t g_crtMbType[0x104] = {0};
uint32_t g_crtMbCodePage = 0;
uint32_t g_crtCodePageFromSystem = 0;
void * g_crtBannerHook = {0};
uint32_t g_crtCommitMode = 0;
uint32_t g_crtFileMode = 0;
const char g_crtTextLibrary[40] = "Microsoft Visual C++ Runtime Library";
const char g_crtTextNoProgram[24] = "<program name unknown>";
const char g_crtTextRuntimeError[32] = "Runtime Error!\n\nProgram: ";
