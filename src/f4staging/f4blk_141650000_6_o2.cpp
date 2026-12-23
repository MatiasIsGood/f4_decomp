// src/f4staging/f4blk_141650000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141656e30
namespace f4m_141656e30 {
class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32
{
public:
    static hkSimdFloat32 convert(const float& x)
    {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(_mm_load_ss(&x), _mm_load_ss(&x), 0);
        return r;
    }
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    struct Vertex;
    struct Triangle;
    Triangle* getFirstTriangle() const;
    Triangle* getNext(const Triangle* t) const;
    Vertex* getVertex(const Triangle* t, int i) const;
    hkVector4f getPosition(const Vertex* v) const;
};

namespace hkcdTriangleUtil
{
    unsigned int isDegenerate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& tolerance);
}

namespace {
// src: PC_PDB_2019 0x141656e30
bool checkForDegenerateTriangles(const hkgpConvexHull* hull)
{
    float tolerance = 1e-7f;
    hkSimdFloat32 tol = hkSimdFloat32::convert(tolerance);
    for (hkgpConvexHull::Triangle* t = hull->getFirstTriangle(); t; t = hull->getNext(t))
    {
        const hkVector4f v[3] = {
            hull->getPosition(hull->getVertex(t, 0)),
            hull->getPosition(hull->getVertex(t, 1)),
            hull->getPosition(hull->getVertex(t, 2)) };
        if (hkcdTriangleUtil::isDegenerate(v[0], v[1], v[2], tol))
            return true;
    }
    return false;
}
}
}   // namespace f4m_141656e30
