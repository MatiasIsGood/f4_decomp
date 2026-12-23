// src/f4staging/f4blk_141930000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419308b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419308b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1419308b0 (hkpPointToPlaneConstraintData::setInWorldSpace)
// src: Havok 2014.1.0 SDK hkpPointToPlaneConstraintData.h:71, hkVector4Util.inl:515 (names and layouts)

extern const hkMatrix3f DAT_143828620;

struct hkpSetLocalTransformsConstraintAtom {
    hkUint16 m_type;
    hkUint8 m_pad[14];
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpLinConstraintAtom {
    hkUint16 m_type;
    hkUint8 m_axisIndex;
    hkUint8 m_pad[13];
};

class hkpPointToPlaneConstraintData {
public:
    hkUint8 m_base[0x20];
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinConstraintAtom m_lin;
    } m_atoms;

    void setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform,
                         const hkVector4f& pivotW, const hkVector4f& planeNormalW);
};

void hkpPointToPlaneConstraintData::setInWorldSpace(const hkTransformf& bodyATransform,
                                                    const hkTransformf& bodyBTransform,
                                                    const hkVector4f& pivotW,
                                                    const hkVector4f& planeNormalW)
{
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivotW);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivotW);

    m_atoms.m_transforms.m_transformA.getRotation().setCols(
        DAT_143828620.getColumn(0), DAT_143828620.getColumn(1), DAT_143828620.getColumn(2));

    int axis = m_atoms.m_lin.m_axisIndex;
    hkMatrix3f& rotB = m_atoms.m_transforms.m_transformB.getRotation();
    rotB.getColumn(axis).setRotatedInverseDir(bodyBTransform.getRotation(), planeNormalW);
    hkVector4Util::calculatePerpendicularVector(rotB.getColumn(axis), rotB.getColumn((axis + 1) % 3));
    rotB.getColumn((axis + 1) % 3).normalize<3>();
    rotB.getColumn((axis + 2) % 3).setCross(rotB.getColumn(axis), rotB.getColumn((axis + 1) % 3));
}
}   // namespace f4m_1419308b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141930a80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141930a80 {
// 141930a80 hkpPointToPlaneConstraintData::setInBodySpace
// ?setInBodySpace@hkpPointToPlaneConstraintData@@QEAAXAEBVhkVector4f@@00@Z
// unit: -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP (no /EHsc)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
extern "C" __declspec(align(16)) const int DAT_143828620[4] = { 0x3f800000, 0, 0, 0 };
extern "C" __declspec(align(16)) const int DAT_143828630[4] = { 0, 0x3f800000, 0, 0 };
extern "C" __declspec(align(16)) const int DAT_143828640[4] = { 0, 0, 0x3f800000, 0 };
namespace hkMath { extern __declspec(align(16)) const int hkSse_floatThree[4]; extern __declspec(align(16)) const int hkSse_floatHalf[4]; }
extern "C" __declspec(align(16)) const int DAT_142db9ea0[4] = { 0x40400000, 0x40400000, 0x40400000, 0x40400000 };
extern "C" __declspec(align(16)) const int DAT_142db9eb0[4] = { 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000 };

struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpLinConstraintAtom;
class hkpPointToPlaneConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
class hkpConstraintData : public hkReferencedObject
{
public:
    unsigned __int64 m_userData;   // 0x10
};
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
struct hkpLinConstraintAtom : public hkpConstraintAtom
{
    unsigned char m_axisIndex;   // 0x2
    unsigned char m_padding[12];   // 0x3
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};
class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms;
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // 0x0
        hkpLinConstraintAtom m_lin;   // 0x90
    };
    void setInBodySpace(hkVector4f const & pivotA, hkVector4f const & pivotB, hkVector4f const & planeNormalB);
    hkpPointToPlaneConstraintData::Atoms m_atoms;   // 0x20
};

// src: PC_PDB_2019 0x141930a80
// body: pivot stores, identity rotation A, B column[axis] = normal, then
// hkVector4UtilImpl<f32>::calculatePerpendicularVector (kit hkPlanarPrelude.h:59198, SDK hkVector4Util.inl:515)
// inlined, with normalize<3> on column[(axis+1)%3] and setCross into column[(axis+2)%3].
void hkpPointToPlaneConstraintData::setInBodySpace(hkVector4f const & pivotA, hkVector4f const & pivotB, hkVector4f const & planeNormalB)
{
    hkTransformf& tA = m_atoms.m_transforms.m_transformA;
    hkTransformf& tB = m_atoms.m_transforms.m_transformB;
    tA.getTranslation() = pivotA;
    m_atoms.m_transforms.m_transformB.getTranslation() = pivotB;
    tA.getRotation().setIdentity();
    int a = m_atoms.m_lin.m_axisIndex;
    tB.getRotation().getColumn(a) = planeNormalB;
    hkVector4f vin;
    vin.m_quad = _mm_castsi128_ps(_mm_load_si128(reinterpret_cast<__m128i const*>(&tB.getRotation().getColumn(a).m_quad)));
    hkVector4f h; h.setXYZ_0(vin);
    hkVector4f d0; d0.setPermutation<hkVectorPermutation::YXWW>(h);
    hkVector4f d1; d1.setPermutation<hkVectorPermutation::ZWXW>(h);
    hkSimdFloat32 l0 = vin.lengthSquared<2>();
    hkSimdFloat32 l1 = d1.lengthSquared<4>();
    d0.setNeg<1>(d0);
    d1.setNeg<1>(d1);
    hkVector4fComparison c = l0.less(l1);
    tB.getRotation().getColumn((a + 1) % 3).setSelect(c, d1, d0);
    tB.getRotation().getColumn((a + 1) % 3).normalize<3>();
    tB.getRotation().getColumn((a + 2) % 3).setCross(tB.getRotation().getColumn(a), tB.getRotation().getColumn((a + 1) % 3));
}
}   // namespace f4m_141930a80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
