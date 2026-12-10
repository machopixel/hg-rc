/* the world loader's read-only constants (HGSIM.DLL .rdata 0x1012bd88..0x1012bdd7), named by value (was HGSIM.DLL
   .rdata 0x1012bd88..0x1012bdd7; the slots between them no code reads). */
#ifndef HG_SIM_DATA_WORLDCONST_H
#define HG_SIM_DATA_WORLDCONST_H


#include <stdint.h>

extern const float g_worldOneOver65536;  /* (was 0x1012bd88) */

/* the environment message texts */
extern const char g_envTextBreak[4];  /* "\n\n" (was 0x1012bde0) */
extern const char g_envTextDots[4];  /* "..." (was 0x1012bde8) */

#endif
