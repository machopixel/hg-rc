/*
 * Functions of HGSIM.DLL's simulation core.
 */
#ifndef HG_SIM_CORE_H
#define HG_SIM_CORE_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The simulation clock (tick.c). Clock_RunSteps catches the simulation up with the clock: one step (Timer_Step) for
 * every whole 5 ms since the last call, the remainder kept, so the simulation runs at the same fixed rate whatever
 * the frame rate. Clock_Reset starts the count afresh (the timer start Clock_Restart, at every sim start).
 */
void Clock_Reset(void);
void Clock_RunSteps(void);

/*
 * The timer module (original 0x100e4550..0x100e470f). Two counters tick once per
 * simulation step: counter A for timer numbers with bit 0x80 set, counter B for
 * the others. A timer is a slot in a table that remembers the counter value at
 * its start (0 = slot free, -1 = end of the table). Pause bits in the flag word:
 * 0x200 stops counter A, 0x100 stops counter B.
 */
void __cdecl Timer_Step(void);
/* Starts a timer; returns its number, or 0xFFFF when the table is full. */
int __cdecl Timer_Alloc(unsigned which);
int __cdecl Timer_Elapsed(unsigned timer);
void __cdecl Timer_Reset(unsigned timer);
/* Makes the timer read as if it had been started `ago` steps back. */
void __cdecl Timer_SetElapsed(unsigned timer, int ago);
void __cdecl Timer_Free(unsigned timer);
/* which: 0x80 = counter A, 0x100 = counter B; on non-zero pauses, zero resumes. */
void __cdecl Timer_Pause(unsigned short which, short on);

#endif
