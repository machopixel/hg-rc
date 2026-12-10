/* The table maths' constants and the arctangent table (see math.h). The constants are the DLL's stored values
   (each literal is exactly its float / double). */
#include "math.h"
const float g_mathTiny = 1e-07f;
float g_atanTable[0x201] = {0};
