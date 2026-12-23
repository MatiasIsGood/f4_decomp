// src/f4staging/f4blk_1424c0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1424ca030
namespace f4m_1424ca030 {
struct NiPoint3 {
    float x, y, z;

    float squaredDistanceXY(const NiPoint3& other) const
    {
        const float dx = x - other.x;
        const float dy = y - other.y;
        return dx * dx + dy * dy;
    }
};

extern bool FUN_1424c6560(const NiPoint3&, const NiPoint3&, const NiPoint3&,
                         const NiPoint3&, float& heightDifference, float above, float below);
extern bool FUN_14249b390(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);

bool FUN_1424ca030(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c,
                   const NiPoint3& d, const NiPoint3& e, const NiPoint3& f)
{
    // Shared vertices do not count as overlap in the projected triangles.
    const float vertexTolerance = 0.1f;
    const bool ad = a.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool bd = b.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool cd = c.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool ae = a.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool be = b.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool ce = c.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool af = a.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;
    const bool bf = b.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;
    const bool cf = c.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;

    float heightDifference;
    return (!ad && !bd && !cd &&
            FUN_1424c6560(a, b, c, d, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ae && !be && !ce &&
            FUN_1424c6560(a, b, c, e, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!af && !bf && !cf &&
            FUN_1424c6560(a, b, c, f, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ad && !ae && !af &&
            FUN_1424c6560(d, e, f, a, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!bd && !be && !bf &&
            FUN_1424c6560(d, e, f, b, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!cd && !ce && !cf &&
            FUN_1424c6560(d, e, f, c, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ad && !be && !ae && !bd &&
            FUN_14249b390(a, b, d, e)) ||
        (!bd && !ce && !be && !cd &&
            FUN_14249b390(b, c, d, e)) ||
        (!cd && !ae && !ce && !ad &&
            FUN_14249b390(c, a, d, e)) ||
        (!ae && !bf && !af && !be &&
            FUN_14249b390(a, b, e, f)) ||
        (!be && !cf && !bf && !ce &&
            FUN_14249b390(b, c, e, f)) ||
        (!ce && !af && !cf && !ae &&
            FUN_14249b390(c, a, e, f)) ||
        (!af && !bd && !ad && !bf &&
            FUN_14249b390(a, b, f, d)) ||
        (!bf && !cd && !bd && !cf &&
            FUN_14249b390(b, c, f, d)) ||
        (!cf && !ad && !cd && !af &&
            FUN_14249b390(c, a, f, d));
}
}   // namespace f4m_1424ca030

// @f4 0x1424ca750
namespace f4m_1424ca750 {
class BSNavmeshMath
{
public:
    static bool ComputeIntervalIntersectionLine(
        const float vertex0[3], const float vertex1[3], const float vertex2[3],
        float projection0, float projection1, float projection2,
        float distance0, float distance1, float distance2, float distance01, float distance02,
        float* interval0, float* interval1, float point0[3], float point1[3]);

    static void Intersect2(
        const float vertex0[3], const float vertex1[3], const float vertex2[3],
        float projection0, float projection1, float projection2,
        float distance0, float distance1, float distance2,
        float* interval0, float* interval1, float point0[3], float point1[3]);
};
// src: shared symbol map, 0x1424ca750

bool BSNavmeshMath::ComputeIntervalIntersectionLine(
    const float vertex0[3], const float vertex1[3], const float vertex2[3],
    float projection0, float projection1, float projection2,
    float distance0, float distance1, float distance2, float distance01, float distance02,
    float* interval0, float* interval1, float point0[3], float point1[3])
{
    if (distance01 > 0.0f) {
        Intersect2(vertex2, vertex0, vertex1, projection2, projection0, projection1,
                   distance2, distance0, distance1, interval0, interval1, point0, point1);
    } else if (distance02 > 0.0f) {
        Intersect2(vertex1, vertex0, vertex2, projection1, projection0, projection2,
                   distance1, distance0, distance2, interval0, interval1, point0, point1);
    } else if (distance1 * distance2 > 0.0f || distance0 != 0.0f) {
        Intersect2(vertex0, vertex1, vertex2, projection0, projection1, projection2,
                   distance0, distance1, distance2, interval0, interval1, point0, point1);
    } else if (distance1 != 0.0f) {
        Intersect2(vertex1, vertex0, vertex2, projection1, projection0, projection2,
                   distance1, distance0, distance2, interval0, interval1, point0, point1);
    } else if (distance2 != 0.0f) {
        Intersect2(vertex2, vertex0, vertex1, projection2, projection0, projection1,
                   distance2, distance0, distance1, interval0, interval1, point0, point1);
    } else {
        // All three vertices are coplanar with the other triangle.
        return true;
    }
    return false;
}
}   // namespace f4m_1424ca750
