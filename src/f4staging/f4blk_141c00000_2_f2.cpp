// src/f4staging/f4blk_141c00000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c02240
namespace f4m_141c02240 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& p) const {
        NiPoint3 result(*this);
        result += p;
        return result;
    }
    NiPoint3& operator+=(const NiPoint3& p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
};
struct NiSegment { NiPoint3 origin, direction; };
struct NiTrigon { NiPoint3 origin, edge0, edge1; };
struct NiParallelogram { NiPoint3 origin, edge0, edge1; };
float FUN_141c00e50(const NiSegment&, const NiParallelogram&, float&, float&, float&);
float FUN_141bffdf0(const NiSegment&, const NiTrigon&, float&, float&, float&);
namespace NiSqrDistance {
    float Compute(const NiTrigon&, const NiParallelogram&, float&, float&, float&, float&);
}

// src: NiSqrDistance geometry types and overload identified in the 1.10.155 PDB.
float NiSqrDistance::Compute(const NiTrigon& tri, const NiParallelogram& pgm,
                             float& tri0, float& tri1, float& pgm0, float& pgm1)
{
    float p0, t1, t0, p1;
    NiSegment edge;
    edge.origin = tri.origin;
    edge.direction = tri.edge0;
    float best = FUN_141c00e50(edge, pgm, tri0, pgm0, pgm1);
    tri1 = 0.0f;

    edge.direction = tri.edge1;
    float distance = FUN_141c00e50(edge, pgm, t1, p0, p1);
    t0 = 0.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin += tri.edge0;
    edge.direction -= tri.edge0;
    distance = FUN_141c00e50(edge, pgm, t1, p0, p1);
    t0 = 1.0f - t1;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin = pgm.origin;
    edge.direction = pgm.edge0;
    distance = FUN_141bffdf0(edge, tri, p0, t0, t1);
    p1 = 0.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.direction = pgm.edge1;
    distance = FUN_141bffdf0(edge, tri, p1, t0, t1);
    p0 = 0.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin = pgm.origin + pgm.edge1;
    edge.direction = pgm.edge0;
    distance = FUN_141bffdf0(edge, tri, p0, t0, t1);
    p1 = 1.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin = pgm.origin + pgm.edge0;
    edge.direction = pgm.edge1;
    distance = FUN_141bffdf0(edge, tri, p1, t0, t1);
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = 1.0f;
        pgm1 = p1;
    }
    return best;
}
}   // namespace f4m_141c02240

// @f4 0x141c02630
namespace f4m_141c02630 {
extern "C" bool FUN_141c02630(const float* self, const float* other)
{
    if (self[0] == other[0] &&
        self[1] == other[1] &&
        self[2] == other[2] &&
        self[3] == other[3])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141c02630

// @f4 0x141c02670
namespace f4m_141c02670 {
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_fX, m_fY, m_fZ, m_fW;
};

// Tells whether the two vectors differ.  src: reasoned name
bool FUN_141c02670(const Vec4* a, const Vec4* b)
{
    int nEqual = a->m_fX == b->m_fX && a->m_fY == b->m_fY &&
                 a->m_fZ == b->m_fZ && a->m_fW == b->m_fW;

    return (uint8_t)nEqual == 0;
}
}   // namespace f4m_141c02670

// @f4 0x141c02b40
namespace f4m_141c02b40 {
struct TriangleVector
{
    float x, y, z;
    float squaredLength() const { return x * x + y * y + z * z; }
    float dot(const TriangleVector& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
};

struct EdgeTriangle
{
    TriangleVector origin, edge0, edge1;
};

float FUN_141c02b40(const TriangleVector& point, const EdgeTriangle& tri, float& s, float& t)
{
    TriangleVector offset(tri.origin);
    offset.x -= point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    const float edge0Sq = tri.edge0.squaredLength();
    const float edgeDot = tri.edge0.dot(tri.edge1);
    const float edge1Sq = tri.edge1.squaredLength();
    const float offset0 = tri.edge0.dot(offset);
    const float offset1 = tri.edge1.dot(offset);
    const float offsetSq = offset.squaredLength();
    const float det = fabsf(edge0Sq * edge1Sq - edgeDot * edgeDot);
    s = edgeDot * offset1 - edge1Sq * offset0;
    t = edgeDot * offset0 - edge0Sq * offset1;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (offset0 < 0.0f) {
                    t = 0.0f;
                    if (-offset0 >= edge0Sq) {
                        s = 1.0f;
                        return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
                    } else {
                        s = -offset0 / edge0Sq;
                        return fabsf(offset0 * s + offsetSq);
                    }
                } else {
                    s = 0.0f;
                    if (offset1 >= 0.0f) {
                        t = 0.0f;
                        return fabsf(offsetSq);
                    } else if (-offset1 >= edge1Sq) {
                        t = 1.0f;
                        return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
                    } else {
                        t = -offset1 / edge1Sq;
                        return fabsf(offset1 * t + offsetSq);
                    }
                }
            } else {
                s = 0.0f;
                if (offset1 >= 0.0f) {
                    t = 0.0f;
                    return fabsf(offsetSq);
                } else if (-offset1 >= edge1Sq) {
                    t = 1.0f;
                    return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
                } else {
                    t = -offset1 / edge1Sq;
                    return fabsf(offset1 * t + offsetSq);
                }
            }
        } else if (t < 0.0f) {
            t = 0.0f;
            if (offset0 >= 0.0f) {
                s = 0.0f;
                return fabsf(offsetSq);
            } else if (-offset0 >= edge0Sq) {
                s = 1.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                s = -offset0 / edge0Sq;
                return fabsf(offset0 * s + offsetSq);
            }
        } else {
            const float invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
            return fabsf(s * (edge0Sq * s + edgeDot * t + 2.0f * offset0) + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq);
        }
    } else if (s < 0.0f) {
        const float start = edgeDot + offset0;
        const float end = edge1Sq + offset1;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                s = 1.0f;
                t = 0.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                s = num / denom;
                t = 1.0f - s;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq - num * s);
            }
        } else {
            s = 0.0f;
            if (end <= 0.0f) {
                t = 1.0f;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
            } else if (offset1 >= 0.0f) {
                t = 0.0f;
                return fabsf(offsetSq);
            } else {
                t = -offset1 / edge1Sq;
                return fabsf(t * offset1 + offsetSq);
            }
        }
    } else if (t < 0.0f) {
        const float start = edgeDot + offset1;
        const float end = edge0Sq + offset0;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                t = 1.0f;
                s = 0.0f;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
            } else {
                t = num / denom;
                s = 1.0f - t;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq - num * t);
            }
        } else {
            t = 0.0f;
            if (end <= 0.0f) {
                s = 1.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else if (offset0 >= 0.0f) {
                s = 0.0f;
                return fabsf(offsetSq);
            } else {
                s = -offset0 / edge0Sq;
                return fabsf(s * offset0 + offsetSq);
            }
        }
    } else {
        const float num = (edge1Sq + offset1) - (edgeDot + offset0);
        if (num <= 0.0f) {
            s = 0.0f;
            t = 1.0f;
            return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
        } else {
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                s = 1.0f;
                t = 0.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                s = num / denom;
                t = 1.0f - s;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq - num * s);
            }
        }
    }
}
}   // namespace f4m_141c02b40
