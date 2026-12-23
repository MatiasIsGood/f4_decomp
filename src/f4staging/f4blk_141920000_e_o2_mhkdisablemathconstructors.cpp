// src/f4staging/f4blk_141920000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14192e800
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192e800 {
// src: rebuilt from the listing and PDB layouts; hkVector4Util::calculatePerpendicularVector Havok 2014 hkVector4Util.inl:515 (in prelude)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct hkp2dAngConstraintAtom;
struct hkpBallSocketConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
class hkpHingeConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpSetupStabilizationAtom;
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    enum SolvingMethod {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
    unsigned char m_freeRotationAxis;   // 0x2
    unsigned char m_padding[12];   // 0x3
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char> m_solvingMethod;   // 0x2
    unsigned char m_bodiesToNotify;   // 0x3
    hkUFloat8 m_velocityStabilizationFactor;   // 0x4
    hkBool m_enableLinearImpulseLimit;   // 0x5
    float m_breachImpulse;   // 0x8
    float m_inertiaStabilizationFactor;   // 0xc
};
class hkpConstraintData : public hkReferencedObject
{
public:
    unsigned __int64 m_userData;   // 0x10
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
    hkBool m_enabled;   // 0x2
    unsigned char m_padding[1];   // 0x3
    float m_maxLinImpulse;   // 0x4
    float m_maxAngImpulse;   // 0x8
    float m_maxAngle;   // 0xc
};
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms;
    // havok/source/physics/constraint/data/hinge/hkphingeconstraintdata.h:41  (size 0xc0)
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // 0x0
        hkpSetupStabilizationAtom m_setupStabilization;   // 0x90
        hkp2dAngConstraintAtom m_2dAng;   // 0xa0
        hkpBallSocketConstraintAtom m_ballSocket;   // 0xb0
    };
    void setInBodySpace(hkVector4f const & pivotA, hkVector4f const & pivotB, hkVector4f const & axisA, hkVector4f const & axisB);   // the target
    hkpHingeConstraintData::Atoms m_atoms;   // 0x20
};

typedef hkpHingeConstraintData hkl_t0;
typedef hkpConstraintData hkl_t1;
typedef hkpHingeConstraintData::Atoms hkl_t2;
typedef hkpSetLocalTransformsConstraintAtom hkl_t3;
typedef hkpConstraintAtom hkl_t4;
typedef hkpSetupStabilizationAtom hkl_t5;
typedef hkp2dAngConstraintAtom hkl_t6;
typedef hkpBallSocketConstraintAtom hkl_t7;

void hkpHingeConstraintData::setInBodySpace(hkVector4f const & pivotA, hkVector4f const & pivotB, hkVector4f const & axisA, hkVector4f const & axisB)
{
    hkRotationf& rA = m_atoms.m_transforms.m_transformA.getRotation();
    hkRotationf& rB = m_atoms.m_transforms.m_transformB.getRotation();
    m_atoms.m_transforms.m_transformA.setTranslation(pivotA);
    m_atoms.m_transforms.m_transformB.setTranslation(pivotB);

    rA.getColumn<0>() = axisA;
    rA.getColumn<0>().normalize<3>();
    hkVector4f perp; hkVector4Util::calculatePerpendicularVector(rA.getColumn<0>(), perp);
    rA.getColumn<1>() = perp;
    perp.normalize<3>();
    rA.getColumn<1>() = perp;
    rA.getColumn<2>().setCross(rA.getColumn<0>(), rA.getColumn<1>());


    rB.getColumn<0>() = axisB;
    rB.getColumn<0>().normalize<3>();
    hkVector4Util::calculatePerpendicularVector(rB.getColumn<0>(), rB.getColumn<1>());
    rB.getColumn<1>().normalize<3>();
    hkVector4f cB; cB.setCross(rB.getColumn<0>(), rB.getColumn<1>());
    rB.getColumn<2>() = cB;
}
}   // namespace f4m_14192e800
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
