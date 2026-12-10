#ifndef HG_SIM_VIEW_VIEW_REQUEST_H
#define HG_SIM_VIEW_VIEW_REQUEST_H
#include <stdint.h>
#include "../fx/view_request.h"

/* Calls View_RequestNext when dword 0x1015d1ac is 4. */
void __cdecl View_RequestNextIf4(void);

/*
 * With a = dword 0x1015d1ac and b = dword 0x1015d1cc: if a == 4 and b == 4
 * then b = 5, else if a <= 2 and b <= 2 (signed) then b = 3.
 */
void __cdecl View_RequestNext(void);

#endif
