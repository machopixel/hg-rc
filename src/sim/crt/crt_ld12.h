/*
 * Functions of HGSIM.DLL in 0x1010xxxx: the statically linked C runtime's number conversion code (integer arithmetic
 * on 96-bit mantissas, binary <-> decimal digits), a random number generator and a file-mode setter.
 *
 * Two layouts of 12 bytes ("ld12") are used. The mantissa helpers 0x10108880..
 * 0x10108b10 treat three dwords with word 0 as the most significant. The
 * helpers 0x1010b5c0.. 0x1010cd00 treat them with word 0 as the least
 * significant; there bytes 0..1 are extra low precision, bytes 2..9 the 64-bit
 * mantissa and the word at byte 10 the sign (0x8000) and biased exponent.
 */
#ifndef HG_SIM_UNSORTED_1010_W2F_H
#define HG_SIM_UNSORTED_1010_W2F_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* seed (dword 0x101596f8) = seed * 214013 + 2531011; returns bits 16..30 of it. */
int __cdecl Crt_Rand(void);
/*
 * Rounds the 96-bit value to its first n+1 bits (positions 0..n): clears the
 * rest, first adding 1 at position n-1 when bit n is set and some bit after
 * it is set. Returns the carry out of that addition (0 when none was done).
 */
/*
 * Converts the 10-byte extended value src (mantissa dwords at +2 and +6, word
 * +0, sign/exponent word at +0xa) to a binary format described by fmt (six
 * ints: [0] largest exponent, [1] smallest, [2] mantissa bits kept, [3]
 * exponent bits, [4] total bits 0x20 or 0x40, [5] bias) and stores it at dst.
 * Returns 0 for a normal result, 1 for overflow (infinity), 2 for zero or
 * underflow.
 */
/*
 * Turns the double given by value as two dwords into decimal digits and
 * returns the structure at 0x1017ec10: signed char of the sign ('-' or ' '),
 * decimal exponent, the result of Crt_I10Output and a pointer to the digit
 * string at 0x1017ebf4. Uses 17 digits.
 */
/*
 * Formats the extended value (lo, hi mantissa dwords; expw sign/exponent word)
 * as up to ndigits decimal digits: out+0 word decimal exponent, out+2 sign
 * char, out+3 digit count, out+4 the digits and a 0. Returns 1 for numbers,
 * 0 for the text of infinities and NaNs. When bit 0 of flag is set, ndigits is
 * counted after the decimal point.
 */
/* Sets the text (0x4000) or binary (0x8000) bit of file handle fd; returns the previous mode or -1 (error code in the dword g_crtErrno). */
int __cdecl Crt_SetMode(uint32_t fd, int mode);

#endif
