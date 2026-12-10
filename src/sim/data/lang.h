/* The language files' names, tags, options and formats, named. */
#ifndef HG_SIM_DATA_LANG_H
#define HG_SIM_DATA_LANG_H


#include <stdint.h>


/* lang.ini's "dll" and "sim file" names, read into these (Lang_ReadIni copies them unbounded; the shipped lang.ini's
   names fit) (was 0x10144260, 0x10144270) */
extern char g_langDllName[16];
extern char g_langSimFile[12];

/* The HUD's 7 damage segments: the part (1-based) and its name's text number (Cockpit_LoadLayout sets 7..13) (was 0x101508a0) */
typedef struct HudSegment {
    uint32_t part;
    uint32_t name;
} HudSegment;
extern HudSegment g_hudSegments[7];

#endif
