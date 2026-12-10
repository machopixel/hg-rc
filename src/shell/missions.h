/*
 * The story missions (HGSHELL 1.2's table at 0x101ace60, a copy at 0x101c6800: 39 records of 0x7f bytes, mission
 * number = index) and the reading of a mission's briefing (.BRF) into the application's briefing record.
 */
#ifndef HG_SHELL_MISSIONS_H
#define HG_SHELL_MISSIONS_H

#include <cstdint>

struct ShellMission {
    char scene[9];      /* +0x00: the mission's scene (application string 2) */
    char briefing[9];   /* +0x09: its briefing, a .BRF resource */
    char movie[9];      /* +0x12: the movie shown before it */
    char title[100];    /* +0x1b: its name in the mission list (through the text table) */
};

enum { SHELL_MISSION_COUNT = 39, SHELL_BRIEFING_SIZE = 0x23f0 };

extern const ShellMission g_shellMissions[SHELL_MISSION_COUNT];

/* 0x10110010: the briefing `name` (its extension, if any, cut; upper-cased) read from the resource name.BRF into
 * out (SHELL_BRIEFING_SIZE bytes, 0x101100b6); 1 when it was found, else 0 (out untouched) */
int Briefing_Read(const char *name, uint8_t *out);
/* 0x101100b6: a briefing resource's data into the record out (SHELL_BRIEFING_SIZE bytes); also the tour's random
 * mission generator's reading (rmg.cpp) */
void Briefing_Parse(const uint8_t *in, uint8_t *out);
/* 0x101103d5: the briefing record written to the file `name` (".BRF" added without an extension) as the reader
 * reads it; 1 when the file was written */
int Briefing_Write(const char *name, const uint8_t *briefing);

#endif
