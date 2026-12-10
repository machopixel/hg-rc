/*
 * The stack pop next to Menu_Push and the tile map functions around 0x1007b400..0x1007cc00.
 */
#ifndef HG_SIM_UNSORTED_1007_W2I_H
#define HG_SIM_UNSORTED_1007_W2I_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * The maps are g_missions' sides (map a, row b): Objective_Condition(a, b, i) is 1 when
 * condition i of that objective says the state of the objective it names (row,
 * side's low nibble) is 5 or 6 (kind 1), 5 (kind 2) or 6 (kind 3).
 */
int __cdecl Objective_Condition(int a, int b, int i);
/* Folds Objective_Condition over the cells of the row (see the .c file). */
int __cdecl Objective_RowPasses(int a, int b);

#endif
