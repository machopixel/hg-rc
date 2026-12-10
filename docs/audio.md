# Sound

All sound goes through one small interface, `src/platform/audio.h`, with one backend on SDL3
(`src/platform/audio_sdl3.c`). The sim's sound effects, the menus' sounds, the music and the movies' sound are all
voices of that one mixer. 1.2 used DirectSound for the effects and the menus, and the game's own code is kept: each
DirectSound call was replaced by the matching `audio.h` call.

## The interface (`audio.h`)

- `Audio_Open` starts the output device and the mixer; `Audio_Close` stops them. `Audio_IsOpen` tells whether
  sound is available.
- A voice (`Audio_VoiceCreate`) is a whole clip held in memory: 1 or 2 channels, 8 or 16 bits. It is played once
  or looped (`Audio_VoicePlay`), stopped keeping its position (`Audio_VoiceStop`), and has a volume, a left/right
  balance and a playback rate.
- A stream voice (`Audio_StreamCreate`) has no clip: a callback gives the 16-bit samples block by block
  (`AUDIO_STREAM_FRAMES` frames at most). The music and the movies use it.
- Volume and pan are in DirectSound's units, hundredths of a decibel, because the game computes them in those
  units: volume -10000 (silent) to 0, pan -10000 (left) to 10000. A value outside the range is refused with
  `AUDIO_ERR_INVALIDPARAM` and the voice keeps its old value, as DirectSound did.
- `Audio_VoiceGetStatus`, `Audio_VoiceLock` and `Audio_VoiceUnlock` have the meaning of DirectSound's `GetStatus`,
  `Lock` and `Unlock`, so the game code calls them one for one.

## The mixer (`audio_sdl3.c`)

One SDL3 output stream, 48 kHz stereo float, on the default playback device. SDL3 asks for data through a callback
on its audio thread; every playing voice is resampled (linear) and added in, in blocks of 512 frames. At most 64
voices exist at a time. A mutex guards the voice list, since the game thread changes voices while the audio thread
mixes. The gain of a voice follows DirectSound's curves: the volume in decibels, and the pan lowering the far
channel only.

## The sim's sound effects (`src/sim/sound`)

- `Sound_Init` (`sound_init.c`) allocates the sound state with at most 11 voice slots and opens the device through
  `SndSdl_1003a0e4`, which calls `Audio_Open`. When SDL3 audio cannot start, `Sound_Init` returns an error, which is the
  original's "no DirectSound" path. `Sound_Shutdown` closes the music, then the device.
- `sdl_sound.c` holds the ten functions that called DirectSound in the original, named `SndSdl_<address>`. A
  comment at each replaced call says what it was.
- Every sound effect is a whole clip, 8-bit mono 22050 Hz, copied into a voice (`Audio_VoiceLock`, copy,
  `Audio_VoiceUnlock`).
- The game frees a slot when its voice has stopped playing (`Audio_VoiceGetStatus`). Pause and resume are stop and
  play again.
- Volume and pan are computed by the game from the distance and the direction of the source; the distance volume
  is clamped to +-7500 (`sound_pan.c`).
- 3D sound is off. 1.2 used a DirectSound 3D listener only when `HGSND.CFG` asked for it; the 3D flag
  (`g_soundState->sound3d`) is always 0 here and the 3D option is ignored.
- For the replay test the voices' "still playing" answers are recorded and played back (`Replay_Value` with the
  tag `'V'`).

## The music (`src/platform/music.c`)

The CD tracks are played from Ogg Vorbis files in the game folder: CD track N is `MUSIC\TrackNN.ogg` (two digits,
`MUSIC\Track02.ogg`), for tracks 1 to 40. No CD is used. One track plays at a time, decoded block by block by
stb_vorbis (`third_party/stb`) into a stream voice. Without open sound every call does nothing.

The game side is 1.2's music code: `Music_ReadTrack` starts the current track
(`g_music.cdTrack`), `Music_PauseCd`, `Music_Resume`
and `Music_StopCd` (`sound/music_resume.c`) pause, resume and stop it, and `Music_TickRepeat` (`sound/music_tick.c`)
starts the track again when it has ended. `Music_SetVolume` takes the game's music volume, 0 to 0xffff, as 1.2's
stream volume: linear in decibels from -33.33 dB to 0 dB.

## The menus (`src/shell`)

The shell opens the same device (`Audio_Open` in `display.cpp`) and plays its sounds as voices: a one-shot voice
for menu sounds and a looping voice at volume -1500. Every clip is 8-bit mono 22050 Hz, as in 1.2.

## The movies (`src/platform/movie_av1.c`)

The movies are WebM files with Opus sound. The sound packets are decoded by libopus into a ring buffer that the
mixer empties through a stream voice, and the movie's clock runs from that sound. A movie has sound only when the
device is already open.

## Log lines (`debug.log`, with `HG_DEBUG=4`)

- `Audio: SDL3 output open (48000 Hz stereo float, driver ...)`
- `Audio: closed (voices created N, plays N, blocks mixed N, peak voices N)`
- `Audio: cannot open the output device: ...`
- `Music: last track with a file MUSIC\TrackNN.ogg: N`
- `Music: playing MUSIC\TrackNN.ogg (... Hz, N channels)`
- `Music: cannot decode ...`
