#include "anim_is.h"
#include "../data/missions.h"
#include "../data/crt.h"


// FUNCTION: HGSIM 0x1001c618
int __cdecl Anim_IsMoveCode(uint32_t v)
{
    /* The original is a switch on (v & 0xff) - 4 through a 22-entry byte table. */
    switch (v & 0xFF) {
    case 4: case 5: case 6: case 7: case 8:
    case 13: case 17: case 21: case 23: case 24: case 25:
        return 1;
    }
    return 0;
}
