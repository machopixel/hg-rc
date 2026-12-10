#ifndef HG_SIM_INPUT_KEYBOARD_DRIVER_H
#define HG_SIM_INPUT_KEYBOARD_DRIVER_H
#include <stdint.h>
#include "../gear/gear_kind.h"

/* Returns 0 (the address is stored in a table of the DLL's data at 0x10143d74). */
int __cdecl Keyboard_DriverClose(void);

#endif
