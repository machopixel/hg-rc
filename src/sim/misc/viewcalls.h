#ifndef HG_SIM_MISC_VIEWCALLS_H
#define HG_SIM_MISC_VIEWCALLS_H
#include <stdint.h>
#include "../hud/viewcalls.h"

int __cdecl View_HasRoutine(uint32_t number);

int __cdecl View_Seen(uint32_t number, const void *pane, uint32_t x, uint32_t y);

/* +0x80 */
void __cdecl View_Edge(uint32_t number, const void *pane, uint32_t *x, uint32_t *y);

/* +0x84 */
void __cdecl View_Needle(uint32_t number, const void *pane, float angle, int32_t *end);

/* +0x88 */
void __cdecl View_End(uint32_t number, const void *pane, uint32_t arg);

#endif
