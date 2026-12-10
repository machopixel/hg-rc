/*
 * A function around 0x1009ff33 that calls the C library's fread (0x100fe830).
 */
#ifndef HG_SIM_UNSORTED_1009_W5B_H
#define HG_SIM_UNSORTED_1009_W5B_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * For length = 0, 1, ... while length < size - 1 (unsigned): got = fread(buf + length, 1, 1, file), stopping when got is 0 or
 * the character read is '\n'. Unless length is 0 and the last fread returned 0, length is then incremented and
 * buf[length] = 0 (so after an fread that returned 0 the zero follows one unread byte). Returns length. The original's
 * size is only ever 0x200; for 1 it reads an uninitialised local, which this version treats as 0.
 */
uint32_t __cdecl File_ReadLine(void *file, char *buf, uint32_t size);

#endif
