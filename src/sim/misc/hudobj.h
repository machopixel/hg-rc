#ifndef HG_SIM_MISC_HUDOBJ_H
#define HG_SIM_MISC_HUDOBJ_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/hudobj.h"

/* +0x104 */
void __cdecl HudObj_Method108(HudPtr obj);

/* +0x108 */
void __cdecl HudObj_Method10c(HudPtr obj, uint32_t value);

/* +0x10c */
void __cdecl HudObj_Method110(HudPtr obj, uint32_t value);

/* +0x110 */
void __cdecl HudObj_Method114(HudPtr obj, const char *text);

/* +0x114 */
void __cdecl HudObj_Method118(HudPtr obj, const void *src);

/* +0x118 */
void __cdecl HudObj_Method11c(HudPtr obj, uint32_t value);

/* +0x11c */
void __cdecl HudObj_Method120(HudPtr obj, void *value);

/* +0x120 */
void __cdecl HudObj_Method124(HudPtr obj, void *value);

/* +0x128 */
void __cdecl HudObj_Method12c(HudPtr obj, uint32_t value);

/* +0x12c */
void __cdecl HudObj_Method130(HudPtr obj);

/* +0x130 */
void __cdecl HudObj_Method134(HudPtr obj);

/* +0x134 */
void __cdecl HudObj_Method138(HudPtr obj);

/* +0x138 */
void __cdecl HudObj_Method13c(HudPtr obj);

/* +0x13c */
void __cdecl HudObj_Method140(HudPtr obj);

/* +0x140 */
void __cdecl HudObj_Method144(HudPtr obj);

#endif
