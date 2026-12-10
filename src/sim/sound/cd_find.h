#ifndef HG_SIM_SOUND_CD_FIND_H
#define HG_SIM_SOUND_CD_FIND_H
#include <stdint.h>
#include "../world/keyboard_flush.h"

/*
 * The CD drive search (deliberate change): the original returns the cached letter [g_cdDrive.letter] when set;
 * otherwise it lists the drives (GetLogicalDriveStringsA), but its CD-ROM test and its search for the movie file do
 * nothing (wrong import slots: FindClose on a path), so with any drive at all it sets the drive count
 * [g_cdDrive.count] to 1 and returns 1 (its 0x69-byte list is never freed). Windows always has a drive, so that is
 * its answer; here the same answer without asking the OS: [g_cdDrive.count] = 1, result 1.
 */
uint32_t __cdecl Cd_FindDrive(void);

#endif
