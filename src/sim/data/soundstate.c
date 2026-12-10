/* State of the sound code (soundstate.h): starting values as in 1.2's data; members not named start at zero. */
#include "soundstate.h"

MusicState g_music = {
    .cdTrack = -1,
};
SoundPairs g_soundPairs;
CdDrive g_cdDrive;
RadioQueue g_radioQueue;
