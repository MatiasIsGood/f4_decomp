// src/f4staging/f4blk_141690000_f_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14169fd10
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_14169fd10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hkStridedVertices {
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};
class hkSphere {
public:
    hkVector4f m_pos;
};
class hkGeometryUtility {
public:
    static hkSphere createMinBoundingSphere(const hkStridedVertices& vertices);
};

// src: PC_PDB_2019 0x14169fd10
bool getIsBoxGeometry(const hkArray<hkVector4f>& vertices, hkVector4f& halfExtents,
                      hkTransformf& boxToGeom, hkReal epsilonR) {
    const hkSimdFloat32 epsilon = hkSimdFloat32::fromFloat(epsilonR);
    hkStridedVertices stridedVerts;
    stridedVerts.m_numVertices = vertices.getSize();
    stridedVerts.m_vertices = reinterpret_cast<const hkReal*>(vertices.begin());
    stridedVerts.m_striding = sizeof(hkVector4f);
    const hkVector4f sphereCenter = hkGeometryUtility::createMinBoundingSphere(stridedVerts).m_pos;
    const hkSimdFloat32 sphereRadius = sphereCenter.getComponent<3>();
    hkArray<hkVector4f> ttemp(8);
    hkArray<hkVector4f> possible_points;
    const int count = vertices.getSize();
    for (int i = 0; i < count; ++i) {
        hkVector4f delta; delta.setSub(vertices[i], sphereCenter);
        hkSimdFloat32 difference;
        difference.setAbs(delta.length<3>() - sphereRadius);
        if (difference < epsilon) possible_points.pushBack(vertices[i]);
    }
    if (possible_points.getSize() != 8) return false;
    for (int i = 0; i < 8; ++i) ttemp[i] = possible_points[i];
    hkVector4f edge0, edge1;
    edge0.setSub(ttemp[0], ttemp[1]);
    edge1.setSub(ttemp[0], ttemp[2]);
    for (int i = 3; i < 8; ++i) {
        hkVector4f edge; edge.setSub(ttemp[0], ttemp[i]);
        if (edge.lengthSquared<3>() < edge0.lengthSquared<3>()) {
            if (edge0.lengthSquared<3>() < edge1.lengthSquared<3>()) edge1 = edge0;
            edge0 = edge;
        } else if (edge.lengthSquared<3>() < edge1.lengthSquared<3>()) {
            edge1 = edge;
        }
    }
    if (edge1.dot<3>(edge0) > hkSimdFloat32::fromFloat(1e-5f)) return false;
    hkVector4f normal; normal.setCross(edge0, edge1);
    edge0.normalize<3>(); edge1.normalize<3>(); normal.normalize<3>();
    hkRotationf rot;
    rot.setCols(edge0, edge1, normal);
    rot.invert(0.01f);
    for (int i = 0; i < 8; ++i) rot.multiplyVector(ttemp[i], ttemp[i]);
    hkVector4f minimum = ttemp[0], maximum = ttemp[0];
    for (int i = 1; i < 8; ++i) {
        minimum.setMin(minimum, ttemp[i]);
        maximum.setMax(maximum, ttemp[i]);
    }
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(0.001f);
    for (int i = 0; i < 8; ++i) {
        if (!(ttemp[i].allEqual<3>(minimum, tolerance) |
              ttemp[i].allEqual<3>(maximum, tolerance))) return false;
    }
    halfExtents = maximum;
    halfExtents.sub(minimum);
    halfExtents.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkTransformf geomToBox;
    geomToBox.setRotation(rot);
    hkVector4f translation; translation.setAdd(maximum, minimum);
    hkSimdFloat32 minusHalf;
    hkSimdFloat32 zero; zero.setZero();
    minusHalf.setSub(zero, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    translation.mul(minusHalf);
    geomToBox.setTranslation(translation);
    boxToGeom.setInverse(geomToBox);
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkVector4f absolute;
    hkSimdFloat32 deviation;
    absolute.setAbs(rot.getColumn<0>());
    deviation.setAbs(absolute.horizontalMax<3>() - one);
    if (deviation < epsilon) {
        absolute.setAbs(rot.getColumn<1>());
        deviation.setAbs(absolute.horizontalMax<3>() - one);
        if (deviation < epsilon) {
            absolute.setAbs(rot.getColumn<2>());
            deviation.setAbs(absolute.horizontalMax<3>() - one);
            if (deviation < epsilon) {
                boxToGeom.getRotation().multiplyVector(halfExtents, halfExtents);
                halfExtents.zeroComponent<3>();
                halfExtents.setAbs(halfExtents);
                rot.setIdentity();
                boxToGeom.setRotation(rot);
            }
        }
    }
    geomToBox.setInverse(boxToGeom);
    hkVector4f limit;
    hkVector4f scale; scale.setAll(1.001f);
    limit.setMul(scale, halfExtents);
    for (int i = 0; i < vertices.getSize(); ++i) {
        hkVector4f point; geomToBox.getRotation().multiplyVector(vertices[i], point);
        point.add(geomToBox.getTranslation());
        if (limit.less(point).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) return false;
    }
    return true;
}
}   // namespace f4m_14169fd10
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
