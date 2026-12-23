// src/f4staging/f4blk_141df0000_f_o2_mhkmasktocmpfdat142e8a4c0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e8a4c0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) extern const int DAT_142e8a4c0[16 * 4];

// @f4 0x141dff6b0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dff6b0 {

#define HK_MASKTOCMP_F DAT_142e8a4c0

class hclShape : public hkReferencedObject
{
public:
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void getClosestPoint4Virtual(
        const hkVector4f* const localPos,
        const hkVector4f& particleRadii,
        const unsigned short* const particleIndices,
        hkVector4f* const pointOnSurface,
        hkVector4f* const normal,
        hkVector4f& signedDistance) const = 0;

    hkUint32 m_type;
};

class hclPlaneShape : public hclShape
{
public:
    void getClosestPoint4(
        const hkVector4f* const localPos,
        const hkVector4f& particleRadii,
        const unsigned short* const particleIndices,
        hkVector4f* const pointOnSurface,
        hkVector4f* const normal,
        hkVector4f& signedDistance) const;

    hkVector4f m_planeEquation;
};

// src: PC_PDB_2019 0x141dff6b0
void hclPlaneShape::getClosestPoint4(
    const hkVector4f* const localPos,
    const hkVector4f&,
    const unsigned short* const,
    hkVector4f* const pointOnSurface,
    hkVector4f* const normal,
    hkVector4f& signedDistance) const
{
    hkVector4f plane = m_planeEquation;
    hkVector4f planeD;
    planeD.setBroadcast(3, plane);
    hkVector4f dist;
    hkVector4fUtil::dot3_1vs4(plane, localPos[0], localPos[1], localPos[2], localPos[3], dist);
    dist.add(planeD);

    hkSimdFloat32 d0 = dist.getComponent(0);
    hkSimdFloat32 d1 = dist.getComponent(1);
    hkSimdFloat32 d2 = dist.getComponent(2);
    hkSimdFloat32 d3 = dist.getComponent(3);

    hkVector4f p0, p1, p2, p3;
    p0.setSubMul(localPos[0], plane, d0);
    p1.setSubMul(localPos[1], plane, d1);
    p2.setSubMul(localPos[2], plane, d2);
    p3.setSubMul(localPos[3], plane, d3);

    pointOnSurface[0] = p0;
    pointOnSurface[1] = p1;
    pointOnSurface[2] = p2;
    pointOnSurface[3] = p3;

    normal[0] = plane;
    normal[1] = plane;
    normal[2] = plane;
    normal[3] = plane;

    signedDistance = dist;
}
}   // namespace f4m_141dff6b0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141dff870
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dff870 {

#define HK_MASKTOCMP_F DAT_142e8a4c0

class hclShape : public hkReferencedObject
{
public:
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void getClosestPoint4Virtual(
        const hkVector4f* const localPos,
        const hkVector4f& particleRadii,
        const unsigned short* const particleIndices,
        hkVector4f* const pointOnSurface,
        hkVector4f* const normal,
        hkVector4f& signedDistance) const = 0;

    hkUint32 m_type;
};

class hclPlaneShape : public hclShape
{
public:
    virtual void getClosestPoint4Virtual(
        const hkVector4f* const localPos,
        const hkVector4f& particleRadii,
        const unsigned short* const particleIndices,
        hkVector4f* const pointOnSurface,
        hkVector4f* const normal,
        hkVector4f& signedDistance) const;

    hkVector4f m_planeEquation;
};

// src: PC_PDB_2019 0x141dff870
void hclPlaneShape::getClosestPoint4Virtual(
    const hkVector4f* const localPos,
    const hkVector4f&,
    const unsigned short* const,
    hkVector4f* const pointOnSurface,
    hkVector4f* const normal,
    hkVector4f& signedDistance) const
{
    hkVector4f plane = m_planeEquation;
    hkVector4f planeD;
    planeD.setBroadcast(3, plane);
    hkVector4f dist;
    hkVector4fUtil::dot3_1vs4(plane, localPos[0], localPos[1], localPos[2], localPos[3], dist);
    dist.add(planeD);

    hkSimdFloat32 d0 = dist.getComponent(0);
    hkSimdFloat32 d1 = dist.getComponent(1);
    hkSimdFloat32 d2 = dist.getComponent(2);
    hkSimdFloat32 d3 = dist.getComponent(3);

    hkVector4f p0, p1, p2, p3;
    p0.setSubMul(localPos[0], plane, d0);
    p1.setSubMul(localPos[1], plane, d1);
    p2.setSubMul(localPos[2], plane, d2);
    p3.setSubMul(localPos[3], plane, d3);

    pointOnSurface[0] = p0;
    pointOnSurface[1] = p1;
    pointOnSurface[2] = p2;
    pointOnSurface[3] = p3;

    normal[0] = plane;
    normal[1] = plane;
    normal[2] = plane;
    normal[3] = plane;

    signedDistance = dist;
}
}   // namespace f4m_141dff870
#pragma pop_macro("HK_MASKTOCMP_F")
