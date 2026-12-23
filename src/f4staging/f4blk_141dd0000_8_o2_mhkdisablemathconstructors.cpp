// src/f4staging/f4blk_141dd0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dd8850
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dd8850 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Layout from the game's PDB (hknpMotion, size 0x80) via tools\pdb_types.py.
struct hknpBodyId
{
	hkUint32 m_value;
};

struct hknpSolverId
{
	hkUint32 m_value;
};

struct hknpMotionPropertiesId
{
	hkUint16 m_value;
};

struct hknpMotion
{
	hkVector4f m_centerOfMassAndMassFactor;			// 0x00
	hkQuaternionf m_orientation;					// 0x10
	hkHalf m_inverseInertia[4];						// 0x20
	hknpBodyId m_firstAttachedBodyId;				// 0x28
	hknpSolverId m_solverId;						// 0x2c
	hkHalf m_linearVelocityCage[3];					// 0x30
	hkHalf m_integrationFactor;						// 0x36
	hknpMotionPropertiesId m_motionPropertiesId;	// 0x38
	hkHalf m_maxLinearAccelerationDistancePerStep;	// 0x3a
	hkHalf m_maxRotationToPreventTunneling;			// 0x3c
	hkUint8 m_cellIndex;							// 0x3e
	hkUint8 m_spaceSplitterWeight;					// 0x3f
	hkVector4f m_linearVelocity;					// 0x40
	hkVector4f m_angularVelocity;					// 0x50
	hkVector4f m_previousStepLinearVelocity;		// 0x60
	hkVector4f m_previousStepAngularVelocity;		// 0x70
};

// PDB name: anonymous namespace::synchronizeMotion (hknpWorldSnapshot.cpp:45-53):
// copies the motion but keeps the destination's m_solverId and m_firstAttachedBodyId.
// The copy loop is hkString::memCpy16NonEmpty (Havok 2014.1 hkString.inl:44).
// src: PC_PDB_2019 0x141dd8850
void FUN_141dd8850( const hknpMotion& sourceMotion, hknpMotion& destMotion )
{
	const hknpSolverId solverId = destMotion.m_solverId;
	const hknpBodyId firstAttachedBodyId = destMotion.m_firstAttachedBodyId;
	hknpSolverId* dstSolverId = &destMotion.m_solverId;
	hknpBodyId* dstFirstAttachedBodyId = &destMotion.m_firstAttachedBodyId;
	{
		const hkVector4f* s = &sourceMotion.m_centerOfMassAndMassFactor;
		hkVector4f* d = &destMotion.m_centerOfMassAndMassFactor;
		int n = 8;
		do
		{
			*d = *s;
			++d;
			++s;
		}
		while ( --n > 0 );
	}
	*dstFirstAttachedBodyId = firstAttachedBodyId;
	*dstSolverId = solverId;
}
}   // namespace f4m_141dd8850
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
