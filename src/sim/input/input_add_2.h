#ifndef HG_SIM_INPUT_INPUT_ADD_2_H
#define HG_SIM_INPUT_INPUT_ADD_2_H
#include <stdint.h>
#include "../data/input.h"
#include "../hud/hud_draw_8.h"

/* input/input_add_2.c */
int __cdecl Input_AddAnalog(const InputBinding *src, const char *device, int32_t index);

struct CrtStream;
int __cdecl Input_ReadChord(struct CrtStream *stream, int32_t *count, InputChordKey *out);

int __cdecl Input_LoadMaps(void);

#endif
