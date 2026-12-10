/*
 * C runtime code of the DLL (0x10101000..0x10108000): a lookup, a date text, a heap block resize.
 */
#ifndef HG_SIM_UNSORTED_1010_W2I_H
#define HG_SIM_UNSORTED_1010_W2I_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Writes the two decimal digits of n / 10 and n % 10 (each plus '0', low byte) to
 * dst[0] and dst[1]; returns dst + 2.
 */
char *__cdecl Text_PutTwoDigits(char *dst, int n);
/*
 * Formats the broken-down time tm (dwords: seconds, minutes, hours, day of
 * month, month, years since 1900, weekday) as "Www Mmm dd hh:mm:ss yyyy\n" in
 * the static buffer at 0x1017e978 using the name tables at 0x1012c440
 * (weekdays) and 0x1012c458 (months), and returns the buffer.
 */
char *__cdecl Time_FormatTm(const int32_t *tm);
/* Code page 932, 936, 949 or 950 -> 0x411, 0x804, 0x412 or 0x404; 0 for any other. */
uint32_t __cdecl Crt_CpToLcid(uint32_t codePage);

#endif
