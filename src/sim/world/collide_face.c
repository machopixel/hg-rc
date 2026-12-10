#include "../data/segment.h"
#include "cache_dump.h"
#include "../data/mesh.h"
#include "../data/scenenode.h"
#include "../data/modelobject.h"
#include "poly_contains.h"
#include "collide_segment.h"
#include "obj_ray.h"
#include "gear_copy.h"
#include "../ai/segment_compute.h"
#include "bits_of.h"
#include "../weapon/blast_damage.h"
#include "../data/collide.h"
#include "../util/segment_compute.h"
#include "../util/segment_copy.h"
#include "poly_contains_2.h"

/*
 * The sphere test of one node: when its word +0 lacks bit 0x800 and Obj_RayHitsBoundSphere gives a distance below *dist
 * (or a NaN), Collide_SegmentObject checks the node's faces on a copy of the segment; a hit nearer than *dist (by
 * Segment_Length of the cut segment) becomes the new best: *dist, the segment, and the three dwords g_collide.normal..48.
 */
static void W8u_TestNode(MdlPtr node, Segment *seg, Segment *work, uint32_t *dist, MdlPtr *hit, uint32_t *a,
                         uint32_t *b, uint32_t *c)
{
    float d, len;

    if ((node->flags.u16 & 0x800) != 0)
        return;
    d = Obj_RayHitsBoundSphere(node, seg);
    if (!((double)d >= (double)Float_OfBits(*dist))) {
        Segment_Copy(work, seg);
        if (Collide_SegmentObject(node, work, d) != 0) {
            len = Segment_Length(work);
            if (!((double)len >= (double)Float_OfBits(*dist))) {
                *dist = Bits_OfFloat(len);
                Segment_Copy(seg, work);
                *hit = node;
                *a = g_collide.normal[0].u;
                *b = g_collide.normal[1].u;
                *c = g_collide.normal[2].u;
            }
        }
    }
}

// FUNCTION: HGSIM 0x1002dfbb
MdlPtr __cdecl Collide_SegmentNode(MdlPtr node, const Segment *seg, Segment *outSeg, uint32_t *dist, uint32_t *outA,
                              uint32_t *outB, uint32_t *outC)
{
    Segment best, work, sub;
    MdlPtr hit = 0;
    uint32_t a = 0x41200000, b = 0, c = 0;
    NodePtr list;
    NodePtr child;

    if (node == 0 || seg == 0 || dist == 0 || outA == 0 || outB == 0 || outC == 0)
        return 0;
    list = node->owner;
    Segment_Copy(&best, seg);
    if (list == 0 || list->firstChild == 0) {
        W8u_TestNode(node, &best, &work, dist, &hit, &a, &b, &c);
    } else {
        float d;

        Segment_Copy(&work, seg);
        d = Obj_RayHitsSphere(node, &best);
        if (!((double)d >= (double)Float_OfBits(*dist))) {
            W8u_TestNode(node, &best, &work, dist, &hit, &a, &b, &c);
            for (child = list->firstChild; child != 0; child = child->next) {
                uint32_t sd, sa, sb, sc;
                MdlPtr r;

                Segment_Copy(&work, &best);
                sd = *dist;
                r = Collide_SegmentNode(child->object, &work, &sub, &sd, &sa, &sb, &sc);
                if (r != 0 && !((double)Float_OfBits(sd) >= (double)Float_OfBits(*dist))) {
                    *dist = sd;
                    Segment_Copy(&best, &sub);
                    hit = r;
                    a = sa;
                    b = sb;
                    c = sc;
                }
            }
        }
    }
    if (hit != 0) {
        Segment_Copy(outSeg, &best);
        *outA = a;
        *outB = b;
        *outC = c;
    }
    return hit;
}

// FUNCTION: HGSIM 0x1002e91e
int __cdecl Collide_FacePlane(const ModelPoly *face, const SceneVertex *points, uint32_t x, uint32_t y, uint32_t z)
{
    float nx, ny, nz;

    if (face->count < 3)
        return 0;
    nx = (float)W8U_FABS_1002((double)face->worldNormal[0].f32);
    ny = (float)W8U_FABS_1002((double)face->worldNormal[1].f32);
    nz = (float)W8U_FABS_1002((double)face->worldNormal[2].f32);
    if ((double)ny > (double)nx && (double)ny > (double)nz)
        return Poly_ContainsXZ(face, points, Float_OfBits(x), Float_OfBits(z));
    if ((double)nx > (double)nz)
        return Poly_ContainsPoint(face, points, Float_OfBits(y), Float_OfBits(z));
    return Poly_ContainsXY(face, points, Float_OfBits(x), Float_OfBits(y));
}
