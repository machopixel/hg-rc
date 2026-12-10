/* Original 0x1008b900. */
#ifndef HG_SIM_UNSORTED_1008_W4U_H
#define HG_SIM_UNSORTED_1008_W4U_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* When dword 0x1015ecd0 is 0: Timer_Pause(0x80, 0) and Music_ResumeCall (resumes the CD music). */
void __cdecl Game_ResumeTimers(void);

#endif
