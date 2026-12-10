#include "../weapon/cache_use.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../world/collide_segment.h"
#include "../world/obj_bounds.h"
#include "../world/cache_dump.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../data/records9.h"
#include "cache_dump.h"
#include "cache_use.h"
#include "res_build.h"

typedef uint32_t(__cdecl *Fn10020256)(uint32_t a, uint32_t b);
typedef uint32_t(__cdecl *Fn100246b3)(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6,
                                      uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10, uint32_t a11);
typedef uint32_t(__cdecl *Fn100282d4)(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
typedef void(__cdecl *Fn10027fb8)(uint32_t a);
typedef void(__cdecl *Fn1002ce45)(uint32_t obj, uint32_t f1, uint32_t f2, uint32_t f3, uint32_t *r, uint32_t *b, uint32_t *c);

