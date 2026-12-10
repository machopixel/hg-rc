#ifndef HG_SIM_SOUND_AUDIO_MISSION_H
#define HG_SIM_SOUND_AUDIO_MISSION_H
#include <stdint.h>
#include "../ai/audio_mission.h"

/* Calls Sim_10039aca(0xb, a) and Sim_1009e1ef(), clears two tables (Sound_ClearNames, Sound_BuildNameTable), sets the dword at 0x109f4228 to the dword at 0x1015dc78 plus 0x389. Returns 1. */
int __cdecl Audio_MissionStart(int a);

/* Sound_TouchStates(), Radio_FreeAll(), Music_PauseCd(). */
void __cdecl Audio_MissionPause(void);

#endif
