// src/f4staging/f4blk_141940000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194fb90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194fb90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase {
    struct Triangle;
    struct Edge {
        Triangle *m_triangle;
        int m_index;
        Edge() : m_triangle(0), m_index(0) {}
        static const Edge &invalid();
    };
};
extern unsigned DAT_145b07e70;
extern hkgpMeshBase::Edge DAT_145b07e60;

inline const hkgpMeshBase::Edge &hkgpMeshBase::Edge::invalid() {
    if (!(DAT_145b07e70 & 1)) {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}
class hkgpMesh : public hkgpMeshBase {
  public:
    struct Location {
        struct Region {
            int m_type;
            Edge m_feature;
            Region() : m_type(0), m_feature(Edge::invalid()) {}
        };
        hkVector4f m_normal, m_pseudoNormal, m_coordinates, m_projection;
        hkSimdFloat32 m_squaredDistance, m_inside;
        Region m_region;
        __forceinline hkSimdFloat32 stepLength(const hkSimdFloat32 &offset,
                                               const hkSimdFloat32 &projection) const {
            return (offset - m_inside * m_squaredDistance.sqrt()) / projection;
        }
        Location() {
            m_normal.setZero();
            m_pseudoNormal.setZero();
            m_coordinates.setZero();
            m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
        }
    };
    void locate(const hkVector4f &, Location &, hkBool useTree) const;
    bool computeOffsetPoint(const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, int, bool) const;
};

// src: PC_PDB_2019 0x14194fb90
bool hkgpMesh::computeOffsetPoint(const hkSimdFloat32 &offset, const hkVector4f &normal, hkVector4f &point,
                                  int maxIterations, bool checkInside) const {
    const hkSimdFloat32 minimum = offset * hkSimdFloat32::fromFloat(0.99f);
    const hkSimdFloat32 minimumSquared = minimum * minimum;
    const hkSimdFloat32 maximum = offset * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
    Location location;
    hkSimdFloat32 zero;
    zero.setZero();
    bool inside = false;
    for (int i = 0; i < maxIterations; ++i) {
        locate(point, location, true);
        inside = checkInside ? (location.m_inside < zero) : false;
        const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
        if (location.m_squaredDistance + epsilon >= minimumSquared)
            break;
        if (i && inside)
            return false;
        hkVector4f direction = location.m_normal;
        if (direction.lengthSquared<3>().isLessEqual(epsilon) | location.m_squaredDistance.isLessEqual(epsilon))
            direction = normal;
        if (!direction.normalizeIfNotZero<3>())
            return false;
        const hkSimdFloat32 projection = direction.dot<3>(normal);
        const hkSimdFloat32 step = location.stepLength(offset, projection);
        if (projection < epsilon || step > maximum)
            break;
        point.addMul(step, normal);
    }
    const hkSimdFloat32 distance = location.m_squaredDistance.sqrt();
    point.setW(distance);
    return !inside && distance >= minimum && distance < maximum;
}
}   // namespace f4m_14194fb90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
