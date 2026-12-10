#ifndef HG_SIM_VIEW_VIEW_REQUEST_2_H
#define HG_SIM_VIEW_VIEW_REQUEST_2_H
#include <stdint.h>

/*
 * With g = the signed dword 0x1015d1ac: nothing when g == v. When both are <= 2
 * the dword 0x1015d1cc becomes v. When g > 2 it becomes 5 and the dword
 * 0x1015d098 becomes v. Otherwise (g <= 2 < v) it becomes 3.
 */
void __cdecl View_RequestMode(int v);

#endif
