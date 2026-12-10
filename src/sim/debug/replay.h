#ifndef HG_SIM_DEBUG_REPLAY_H
#define HG_SIM_DEBUG_REPLAY_H
#include <stdint.h>

#include "../../platform/input.h"

/*
 * The replay test: records what reaches the simulation from outside during one run (the
 * clock steps of each frame, key events, mouse reads, the modifier-key and key-character lookups, the sound voices'
 * "still playing" answers) and feeds it back on a later run, and writes a per-frame digest of the game state by
 * field name. Turned on by hgrc.cfg / hgrc_extra.cfg words:
 *   record=<file>   write a recording of this run
 *   replay=<file>   run from a recording instead of the live clock and input
 *   digest=<file>   write the per-frame state digest (with record or replay, or alone)
 * With none of them the game runs as before: every Replay_* call returns its live value unchanged.
 */

void Replay_Start(void);    /* at sim load (launcher Sim_Begin), after the settings are read */
void Replay_End(void);      /* at sim exit (launcher Sim_End) */

/* Once per simulation frame, before the clock runs (SimMain's loop): the frame mark and the digest of the state. */
void Replay_Frame(void);

/* The number of 5 ms clock steps this frame runs (Clock_RunSteps): live, recorded, or read back. */
uint64_t Replay_Steps(uint64_t live);

/* The next key event (W28_PumpKeys): Input_NextKey live and recorded, or the recorded ones (live keys dropped). */
int Replay_NextKey(InputKey *key);

/* A value the simulation reads from outside, tagged (mouse buttons, window active, modifier keys, voice status). */
uint32_t Replay_Value(char tag, uint32_t live);

/* The mouse movement of one read (Mouse_Read). */
void Replay_MouseMove(float *dx, float *dy);

/* A window message that reached the game's window procedure: written to the recording for the report, not replayed. */
void Replay_NoteMessage(uint32_t message, uint32_t wParam);

#endif
