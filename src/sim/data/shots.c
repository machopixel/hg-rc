/* The shots and beams. */
#include <stddef.h>
#include "shots.h"

#if UINTPTR_MAX == 0xffffffffu
#endif
uint32_t g_effectCameraOn = 1;
uint32_t g_shotHitter = 0xffffffffu;
ShotRecord g_collisionShot = {.value4c = {.u = 0x1}, .shade = {.u = 0xc8}, .value70 = {.u = 0x2},
                              .value74 = {.u = 0x41a00000}, .value78 = {.u = 0x2}};
ShotRecord g_shots[SHOTS] = {0};
ShotRecord g_beams[BEAMS] = {0};
