#ifndef HG_SIM_WORLD_NODE_IS_H
#define HG_SIM_WORLD_NODE_IS_H
#include <stdint.h>
#include "../render/list_move.h"

struct ModelObject;
/* Whether bit 0x1000 of the word at obj is set. */
int __cdecl Node_IsUnlinked(const struct ModelObject *obj);

#endif
