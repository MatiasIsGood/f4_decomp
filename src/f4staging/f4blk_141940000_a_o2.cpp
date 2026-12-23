// src/f4staging/f4blk_141940000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x14194aa10
namespace f4m_14194aa10 {
extern const __m128 DAT_143828660;
extern const __m128 DAT_143828460;

struct MeshEdge
{
    void* triangle;
    int index;
    static const MeshEdge& Invalid();
};

extern MeshEdge DAT_145b07e60;
extern uint32_t DAT_145b07e70;

inline const MeshEdge& MeshEdge::Invalid()
{
    if ((DAT_145b07e70 & 1) == 0)
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.triangle = 0;
        DAT_145b07e60.index = 0;
    }
    return DAT_145b07e60;
}

class hkgpMesh
{
public:
    struct Location
    {
        hkVector4f normal, point, weights, feature;
        hkSimdFloat32 distanceSquared, signedDistance;
        int type;
        MeshEdge edge;
        Location() : type(0), edge(MeshEdge::Invalid())
        {
            normal.m_quad = _mm_setzero_ps();
            point.m_quad = _mm_setzero_ps();
            weights.m_quad = _mm_setzero_ps();
            distanceSquared.m_real = DAT_143828660;
            signedDistance.m_real = DAT_143828460;
        }
    };
    void locate(const hkVector4f&, Location&, hkBool) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f&, hkVector4f&, hkVector4fComparison&) const;
};

// src: PC_PDB_2019 0x14194aa10
hkSimdFloat32 hkgpMesh::squaredDistanceToPoint(const hkVector4f& x, hkVector4f& normal, hkVector4fComparison& inside) const
{
    Location location;
    locate(x, location, true);
    inside.m_mask = _mm_cmplt_ps(location.signedDistance.m_real, _mm_setzero_ps());
    normal = location.normal;
    return location.distanceSquared;
}
}   // namespace f4m_14194aa10

// @f4 0x14194ab00
namespace f4m_14194ab00 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};


void* FUN_14194ab00(Object* apArg1)
{
    return apArg1->m80;
}
}   // namespace f4m_14194ab00

// @f4 0x14194ab10
namespace f4m_14194ab10 {
class hkSimdFloat32 { public: hkSimdFloat32() {} __m128 m_real; };
class hkgpConvexHull { public: hkSimdFloat32 getVolume() const; };
class hkgpMesh {
public:
    hkgpConvexHull* getConvexHull() const;
    hkSimdFloat32 getConvexHullVolume() const;
};

// src: PC_PDB_2019 0x14194ab10
hkSimdFloat32 hkgpMesh::getConvexHullVolume() const {
    return getConvexHull()->getVolume();
}
}   // namespace f4m_14194ab10
