/* The keys' long names. In its own header because the headers of its two old fields (records9.h, pool.h) are read
   before the types input.h needs. Defined in input.c. */
#ifndef HG_SIM_DATA_KEYNAMESET_H
#define HG_SIM_DATA_KEYNAMESET_H

#include <stdint.h>

/* The keys' long names, looked up in the language file once (Input_SetKeyNames, Input_SetupKeyboard). */
typedef struct KeyNameSet {
    uint32_t set;               /* the names were looked up (1.2 0x10138cf4) */
    void *longNames[125];       /* per key (1.2 0x107c7c40) */
} KeyNameSet;

extern KeyNameSet g_keyNameSet;

#endif
