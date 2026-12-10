/*
 * Functions of HGSIM.DLL at 0x100e122f.
 *
 * Callees (called by name; the original addresses): 0x100278c0 (name record, out record of 0x20 bytes) -> value
 * 0x100dcc12 (value) -> result 0x100bc280 (code, ...) the error report
 */
#ifndef HG_SIM_UNSORTED_100E_W8Z_H
#define HG_SIM_UNSORTED_100E_W8Z_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef uint32_t(__cdecl *W8zNameRecordFn)(void *record, void *out);
typedef int(__cdecl *W8zValueFn)(uint32_t value);
typedef void(__cdecl *W8zErrorFn)(int code, ...);

#endif
