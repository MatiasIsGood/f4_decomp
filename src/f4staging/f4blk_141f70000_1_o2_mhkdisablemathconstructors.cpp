// src/f4staging/f4blk_141f70000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f71270
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f71270 {
// src: rebuilt from the listing and PDB layouts; hkVector4Util::calculatePerpendicularVector (havokstuff 2014SDK Source/Common/Base/Math/Vector/hkVector4Util.inl:515, HK_FORCE_INLINE there), hkVector4f::normalize<3>, setCross
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
struct hkpCogWheelConstraintAtom;
class hkpCogWheelConstraintData;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpConstraintAtom
{
	enum AtomType {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
	float m_cogWheelRadiusA;
	float m_cogWheelRadiusB;
	hkBool m_isScrew;
	char m_memOffsetToInitialAngleOffset;
	char m_memOffsetToPrevAngle;
	char m_memOffsetToRevolutionCounter;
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
class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpCogWheelConstraintAtom m_cogWheels;
	};
	void setInBodySpace(hkVector4f const & rotationPivotAInA, hkVector4f const & rotationAxisAInA, float radiusA, hkVector4f const & rotationPivotBInB, hkVector4f const & rotationAxisBInB, float radiusB);
	hkpCogWheelConstraintData::Atoms m_atoms;
};
void hkpCogWheelConstraintData::setInBodySpace(hkVector4f const & rotationPivotAInA, hkVector4f const & rotationAxisAInA, float radiusA, hkVector4f const & rotationPivotBInB, hkVector4f const & rotationAxisBInB, float radiusB)
{
	hkRotationf& rA = m_atoms.m_transforms.m_transformA.getRotation();
	hkRotationf& rB = m_atoms.m_transforms.m_transformB.getRotation();
	rA.getColumn(0) = rotationAxisAInA;
	rB.getColumn(0) = rotationAxisBInB;
	hkVector4Util::calculatePerpendicularVector(rA.getColumn(0), rA.getColumn(1));
	hkVector4Util::calculatePerpendicularVector(rB.getColumn(0), rB.getColumn(1));
	rA.getColumn(1).normalize<3>();
	rB.getColumn(1).normalize<3>();
	rA.getColumn(2).setCross(rA.getColumn(0), rA.getColumn(1));
	rB.getColumn(2).setCross(rB.getColumn(0), rB.getColumn(1));
	m_atoms.m_transforms.m_transformA.getTranslation() = rotationPivotAInA;
	m_atoms.m_transforms.m_transformB.getTranslation() = rotationPivotBInB;
	m_atoms.m_cogWheels.m_cogWheelRadiusA = radiusA;
	m_atoms.m_cogWheels.m_cogWheelRadiusB = radiusB;
}
}   // namespace f4m_141f71270
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
