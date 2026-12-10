/*
 * Four wrappers of HGSIM.DLL around 0x100b4200 for the 0x88-byte records of the table at 0x101a2100 (count
 * [0x1017d218]); the callback list of a record is the pointer at +0x84 (see core/timer_remove.h).
 */
#ifndef HG_SIM_UNSORTED_100B_W4V_H
#define HG_SIM_UNSORTED_100B_W4V_H

#include <stdint.h>
#include "../routines.h"
#include "../core/timer_remove.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Timer_Add(list of record `index`, callback, interval, arg); returns the new node or NULL. */
struct TimerNode *__cdecl SceneObj_AddTask(int index, WorldTaskRt task, uint32_t interval, char *arg);
/* Timer_RunDue on the list of every record whose flags (+0x18) lack 0x800 and whose list pointer (+0x84) is not NULL. */
void __cdecl SceneObj_UpdateLists(void);
/* Timer_RemoveAll(list of record `index`). */
void __cdecl SceneObj_ListClear(int index);

#endif
