#include "obj_ray.h"
#include "../data/segment.h"
#include "../data/modelobject.h"
#include "../fx/vec_length.h"
#include "../ai/segment_compute.h"
#include "bits_of.h"
#include "../data/sight.h"
#include "../util/segment_compute.h"
#include "../util/vec_length.h"

// FUNCTION: HGSIM 0x1000946e
float __cdecl Obj_GetSphere(MdlPtr obj, uint32_t *x, uint32_t *y, uint32_t *z)
{
    if (obj == 0)
        return g_sightZero;
    if (x != 0)
        *(u32a *)x = obj->bounds[0].world[0].u32;
    if (y != 0)
        *(u32a *)y = obj->bounds[0].world[1].u32;
    if (z != 0)
        *(u32a *)z = obj->bounds[0].world[2].u32;
    return obj->bounds[0].radius.f32;
}

// FUNCTION: HGSIM 0x10009ca8
double __cdecl Obj_SphereDistance(MdlPtr obj, float x, float y, float z)
{
    float dx = (float)((double)obj->bounds[0].world[0].f32 - x);
    float dy = (float)((double)obj->bounds[0].world[1].f32 - y);
    float dz = (float)((double)obj->bounds[0].world[2].f32 - z);
    float r = obj->bounds[0].radius.f32;

    if (dx > r || -r > dx || dy > r || -r > dy || dz > r || -r > dz)
        return g_sightHuge;
    {
        double left = (double)r * r - (((double)dz * dz + (double)dx * dx) + (double)dy * dy);

        if (!(left > g_sightZero))
            return g_sightHuge;
    }
    return Vec_Length(dx, dy, dz);
}

/*
 * The two ray tests are the same code on different spheres of the object: the
 * bounds set is the only difference.
 */
static float RayHitSphere(MdlPtr obj, Segment *ray, int set)
{
    const ModelBounds *sphere = &obj->bounds[set];
    float r = sphere->radius.f32;
    float dx, dy, dzf, c, b, q, t;
    double dzu;

    if (!(r >= g_sightTiny))
        return g_sightHuge;
    dx = (float)((double)sphere->world[0].f32 - ray->startX);
    dy = (float)((double)sphere->world[1].f32 - ray->startY);
    dzu = (double)sphere->world[2].f32 - ray->startZ;
    dzf = (float)dzu;
    c = (float)(((dzu * dzf + (double)dx * dx) + (double)dy * dy) - (double)r * r);
    if (Bits_OfFloat(c) & 0x80000000u)
        return g_sightTen;
    b = (float)(((double)dx * ray->deltaX + (double)dy * ray->deltaY) + (double)dzf * ray->deltaZ);
    if (Bits_OfFloat(b) & 0x80000000u)
        return g_sightHuge;
    {
        double quotient = (double)b / ray->length.f32;
        float quotientF = (float)quotient;

        b = quotientF;
        q = (float)(quotient * quotientF - c);
    }
    if (Bits_OfFloat(q) & 0x80000000u)
        return g_sightHuge;
    t = (float)((double)b - r);
    if (Bits_OfFloat(t) & 0x80000000u)
        return g_sightZero;
    if (!(Segment_Length(ray) > t))
        return Float_OfBits(0x7f7fc99eu);
    return t;
}

// FUNCTION: HGSIM 0x10009d7e
float __cdecl Obj_RayHitsSphere(MdlPtr obj, void *ray)
{
    return RayHitSphere(obj, ray, MODEL_BOUNDS_ALT);
}

// FUNCTION: HGSIM 0x10009eb3
float __cdecl Obj_RayHitsBoundSphere(MdlPtr obj, void *ray)
{
    return RayHitSphere(obj, ray, MODEL_BOUNDS_OWN);
}
