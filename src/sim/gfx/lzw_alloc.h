/*
 * SIM_FMOD only: the LZW buffer functions declared here before (Lzw_FreeBuffers, Lzw_AllocBuffers) went with the
 * GIF writer; ai_heading.c and angle_wrap.c still use the macro.
 */
#ifndef HG_SIM_UNSORTED_1004_W5B_H
#define HG_SIM_UNSORTED_1004_W5B_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* fmod(x, y): the original took both arguments on the stack as doubles and returned the result in st(0). */
#define SIM_FMOD hg_fmod

#endif
