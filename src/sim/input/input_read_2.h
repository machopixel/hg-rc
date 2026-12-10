#ifndef HG_SIM_INPUT_INPUT_READ_2_H
#define HG_SIM_INPUT_INPUT_READ_2_H
#include <stdint.h>
#include "../gear/gear_scale.h"

/*
 * Updates a value `p` = [param+0x14] (a record with unaligned fields) from its input flags:
 * +0x15 byte state (also the return value), +0x2a / +0x2e / +0x22 / +0x26 pointers to bytes
 * that act as flags, +4 pointer to the int being driven, +0x1a int result, +0x10 int,
 * +0xc / +8 ints, +0 pointer to a float, +0x14 / +0x1e shift counts.
 * With the flag at +0x2a set, param+8 non-zero calls the method at +0x10 of the object
 * table 0x1015fd20[param[0]] with (dword at 0x1015f8f0 + param[0] * 0x74, param[1]).
 * Returns the new state (1 when anything was set).
 */
int __cdecl Input_ReadAnalog(void *param);

#endif
