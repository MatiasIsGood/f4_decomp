// src/f4staging/f4blk_141920000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14192b530
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14192b530 {
// src: rebuilt from the listing and PDB layouts; logic is hkTransform::_setMulInverseMul (havokstuff 2014SDK hkTransform.inl, HK_FORCE_INLINE there) applied to each body
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setInWorldSpace@hkpFixedConstraintData@@QEAAXAEBVhkTransformf@@00@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Physics/Constraint/Data/Fixed/hkpFixedConstraintData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkp3dAngConstraintAtom;
struct hkpBallSocketConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
class hkpFixedConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpSetupStabilizationAtom;
struct hkpConstraintAtom
{
	enum AtomType {};
	enum SolvingMethod {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hkp3dAngConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_padding[14];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
	hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char> m_solvingMethod;
	unsigned char m_bodiesToNotify;
	hkUFloat8 m_velocityStabilizationFactor;
	hkBool m_enableLinearImpulseLimit;
	float m_breachImpulse;
	float m_inertiaStabilizationFactor;
};
class hkpConstraintData : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;
	hkTransformf m_transformB;
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
	hkBool m_enabled;
	unsigned char m_padding[1];
	float m_maxLinImpulse;
	float m_maxAngImpulse;
	float m_maxAngle;
};
class hkpFixedConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpSetupStabilizationAtom m_setupStabilization;
		hkpBallSocketConstraintAtom m_ballSocket;
		hkp3dAngConstraintAtom m_ang;
	};
	void setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkTransformf const & pivot);
	hkpFixedConstraintData::Atoms m_atoms;
};
void hkpFixedConstraintData::setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkTransformf const & pivot)
{
	m_atoms.m_transforms.m_transformA._setMulInverseMul(bodyATransform, pivot);
	m_atoms.m_transforms.m_transformB._setMulInverseMul(bodyBTransform, pivot);
}
}   // namespace f4m_14192b530
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
