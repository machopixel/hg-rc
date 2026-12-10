/* State of the sound code that only src/sim/sound uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. */
#ifndef HG_SIM_DATA_SOUNDSTATE_H
#define HG_SIM_DATA_SOUNDSTATE_H

#include <stdint.h>

/* The CD music (Music_ReadTrack, Music_PauseCd, Music_Resume, Music_StopCd, Music_TickRepeat, Audio_SetOptionLive). */
typedef struct MusicState {
    int32_t cdTrack;            /* the track playing; starts as -1 (1.2 0x10108c18) */
    uint32_t paused;            /* (1.2 0x1012fe50) */
    int32_t pulseTime;          /* frame time added up to 0x16a (1.2 0x1012fe60) */
} MusicState;

/* a loaded radio key and the record after its records (radio_expire.c; 1.2 indexes the pairs by 8) */
typedef struct KeyPair {
    int32_t key;
    uint32_t next;
} KeyPair;

/* The loaded radio keys (Sound_PairLookup, Sound_GetCurrentPair). */
typedef struct SoundPairs {
    int32_t first;              /* (1.2 0x1012d540) */
    uint32_t next;
    int32_t count;              /* the (key, value) pairs in use */
    KeyPair pairs[28];          /* (1.2 0x10833ee0) */
} SoundPairs;

/* Cd_FindDrive's result. */
typedef struct CdDrive {
    uint8_t letter;             /* (1.2 0x1014b5a8) */
    uint32_t count;
} CdDrive;

/* The queue of radio voices being set up (Radio_Queue, Radio_PlaySlot, Radio_ExpireHead, Radio_FreeAll). */
struct RadioRequest;
typedef struct RadioQueue {
    struct RadioRequest *setup; /* the chain of queued messages, the one playing first (1.2 0x101301e0) */
    uint32_t busy;
} RadioQueue;

extern MusicState g_music;
extern SoundPairs g_soundPairs;
extern CdDrive g_cdDrive;
extern RadioQueue g_radioQueue;

#endif
