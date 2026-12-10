/* Users of the view point scaling (view.h). */
#ifndef HG_SIM_VIEW_W2A_H
#define HG_SIM_VIEW_W2A_H

#include "../view/view.h"

/* Scales, in place, the three points at 0x1012dc80, 0x1012dc88 and 0x1012dc90 with View_ScalePoint. */
void __cdecl Mono_LayoutPoints(void);

#endif
