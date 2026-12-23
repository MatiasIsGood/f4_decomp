// src/f4staging/f4blk_141f70000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f765f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f765f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class BSTweenerModifier {
protected:
    void InterpolateRotation(const hkQuaternionf& q0, const hkQuaternionf& q1, float t, hkQuaternionf& result);
};

// src: PC_PDB_2019 0x141f765f0
void BSTweenerModifier::InterpolateRotation(const hkQuaternionf& q0, const hkQuaternionf& q1, float t, hkQuaternionf& result)
{
    float sign = 1.0f;
    if (!(q1.m_vec.dot<4>(q0.m_vec).getReal() >= 0.0f))
        sign = -1.0f;
    hkVector4f r;
    r.setMul(hkSimdFloat32(sign * t), q1.m_vec);
    r.addMul(hkSimdFloat32(1.0f - t), q0.m_vec);
    r.normalize<4>();
    result.m_vec.set(r(0), r(1), r(2), r(3));
}
}   // namespace f4m_141f765f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f769d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f769d0 {
// src: rebuilt from the listing and PDB layouts; hkVector4Util::calculatePerpendicularVector, rotateInversePoints per Havok 2014 SDK hkVector4Util.inl (HK_FORCE_INLINE, in prelude)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpRackAndPinionConstraintAtom;
class hkpRackAndPinionConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
// havok/source/physics/constraint/data/hkpconstraintdata.h:33  (size 0x18)
class hkpConstraintData : public hkReferencedObject
{
public:
    unsigned __int64 m_userData;   // 0x10
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:32  (size 0x2)
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:1254  (size 0x10)
struct hkpRackAndPinionConstraintAtom : public hkpConstraintAtom
{
    float m_pinionRadiusOrScrewPitch;   // 0x4
    hkBool m_isScrew;   // 0x8
    char m_memOffsetToInitialAngleOffset;   // 0x9
    char m_memOffsetToPrevAngle;   // 0xa
    char m_memOffsetToRevolutionCounter;   // 0xb
    unsigned char m_padding[4];   // 0xc
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:507  (size 0x90)
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};
// Havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h:30  (size 0xc0)
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    struct Atoms;
    enum Type { TYPE_PINION = 0, TYPE_SCREW = 1 };
    // Havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h:65  (size 0xa0)
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // 0x0
        hkpRackAndPinionConstraintAtom m_rackAndPinion;   // 0x90
    };
    void setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & pinionARotationPivot, hkVector4f const & pinionARotationAxis, hkVector4f const & rackBShiftAxis, float pinionRadiusOrScrewPitch, hkpRackAndPinionConstraintData::Type type);   // the target
    hkpRackAndPinionConstraintData::Atoms m_atoms;   // 0x20
};

void hkpRackAndPinionConstraintData::setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & pinionARotationPivot, hkVector4f const & pinionARotationAxis, hkVector4f const & rackBShiftAxis, float pinionRadiusOrScrewPitch, hkpRackAndPinionConstraintData::Type type)
{
    {
        hkVector4f baseA[3];
        hkVector4f baseB[3];

        baseA[0] = pinionARotationAxis;
        baseB[0] = rackBShiftAxis;
        hkVector4Util::calculatePerpendicularVector(baseA[0], baseA[1]);
        hkVector4Util::calculatePerpendicularVector(baseB[0], baseB[1]);
        baseA[1].normalize<3>();
        baseB[1].normalize<3>();
        baseA[2].setCross(baseA[0], baseA[1]);
        baseB[2].setCross(baseB[0], baseB[1]);

        hkVector4f* dstRotationA = &m_atoms.m_transforms.m_transformA.getRotation().getColumn(0);
        hkVector4f* dstRotationB = &m_atoms.m_transforms.m_transformB.getRotation().getColumn(0);
        hkVector4Util::rotateInversePoints(bodyATransform.getRotation(), baseA, 3, dstRotationA);
        hkVector4Util::rotateInversePoints(bodyBTransform.getRotation(), baseB, 3, dstRotationB);
    }

    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pinionARotationPivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pinionARotationPivot);

    m_atoms.m_rackAndPinion.m_pinionRadiusOrScrewPitch = pinionRadiusOrScrewPitch;
    m_atoms.m_rackAndPinion.m_isScrew = (type == TYPE_SCREW);
}
}   // namespace f4m_141f769d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f76d40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f76d40 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: original reciprocal square root constants
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: reasoned from the constraint data and atom layouts
class hkpConstraintData : public hkReferencedObject
{
    hkUlong m_userData;
};

// src: reasoned name for the shared atom header
struct hkpConstraintAtom
{
    hkUint16 m_type;
};

// src: PC_PDB_2019 symbols and the two local transforms
struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

// src: PC_PDB_2019 symbols and the rack and pinion settings
struct hkpRackAndPinionConstraintAtom : hkpConstraintAtom
{
    hkReal m_pinionRadiusOrScrewPitch;
    hkBool m_isScrew;
};

// src: PC_PDB_2019 0x141f76d40
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    // src: reasoned from the constraint modes
    enum Type
    {
        TYPE_RACK_AND_PINION,
        TYPE_SCREW
    };

    void setInBodySpace(const hkVector4f& pinionARotationPivotInA,
        const hkVector4f& pinionARotationPivotInB, const hkVector4f& pinionARotationAxisInA,
        const hkVector4f& rackBShiftAxisInB, float pinionRadiusOrScrewPitch, Type type);

private:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpRackAndPinionConstraintAtom m_rackAndPinion;
    };

    Atoms m_atoms;
};

// src: PC_PDB_2019 0x141f76d40
void hkpRackAndPinionConstraintData::setInBodySpace(const hkVector4f& pinionARotationPivotInA,
    const hkVector4f& pinionARotationPivotInB, const hkVector4f& pinionARotationAxisInA,
    const hkVector4f& rackBShiftAxisInB, float pinionRadiusOrScrewPitch, Type type)
{
    hkTransformf& transformA = m_atoms.m_transforms.m_transformA;
    hkTransformf& transformB = m_atoms.m_transforms.m_transformB;
    hkRotationf& rotationA = transformA.getRotation();
    hkRotationf& rotationB = transformB.getRotation();

    rotationA.setColumn<0>(pinionARotationAxisInA);
    rotationB.setColumn<0>(rackBShiftAxisInB);

    hkVector4Util::calculatePerpendicularVector(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    hkVector4Util::calculatePerpendicularVector(rotationB.getColumn<0>(), rotationB.getColumn<1>());
    rotationA.getColumn<1>().normalize<3>();
    rotationB.getColumn<1>().normalize<3>();
    rotationA.getColumn<2>().setCross(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    rotationB.getColumn<2>().setCross(rotationB.getColumn<0>(), rotationB.getColumn<1>());

    transformA.setTranslation(pinionARotationPivotInA);
    // Q14: Read the second pivot before updating the rack and pinion settings.
    const hkVector4f pivotB = pinionARotationPivotInB;
    m_atoms.m_rackAndPinion.m_pinionRadiusOrScrewPitch = pinionRadiusOrScrewPitch;
    transformB.setTranslation(pivotB);
    m_atoms.m_rackAndPinion.m_isScrew = (type == TYPE_SCREW);
}
}   // namespace f4m_141f76d40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
