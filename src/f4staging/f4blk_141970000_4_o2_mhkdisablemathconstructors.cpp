// src/f4staging/f4blk_141970000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141974640
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141974640 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];
    };
};
struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& point,
        const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
        hkVector4f& normal, hkVector4f* coordinates);
};
struct NearestFeaturePolicy
{
    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
    unsigned int processLeaf(hkgpMeshBase::Triangle* triangle,
        const hkVector4f& point, hkSimdFloat32& distanceSquared);
};

// src: PC_PDB_2019 0x141974640
unsigned int NearestFeaturePolicy::processLeaf(hkgpMeshBase::Triangle* triangle,
    const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
    hkVector4f v[3] = {
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[0]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[1]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[2]) + 32)
    };
    hkVector4f c, n;
    hkSimdFloat32 sqd = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], n, &c);
    if (sqd.isLess(distanceSquared))
    {
        distanceSquared = sqd;
        m_nearestTriangle = triangle;
        m_normal = n;
        m_coordinates = c;
    }
    return 1;
}



}   // namespace f4m_141974640
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
