// src/f4staging/f4blk_1416b0000_3_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x1416b36c0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416b36c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: reasoned names from contact configuration use
extern const float DAT_142c4b7a8; // Linear recovery velocity
extern const float DAT_142d3d798; // Exponential recovery velocity

class hknpBody;
class hknpMaterial;
class hknpModifierManager;
class hknpCsContactJacWriter;
struct hknpStreamContactJacobian;

// src: PDB 1.10.155
struct hknpCollisionFlags
{
	int m_storage;
};

// src: PDB 1.10.155
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
};

// src: PDB 1.10.155 (hkcdManifold4 read through hknpPaddedManifold<0>)
struct hknpManifold
{
	public:
		int m_numPoints;                          // 0x00
		float m_minimumDistance;                  // 0x04
		hkVector4f m_normal;                      // 0x10
		hkVector4f m_weldNormal;                  // 0x20
		float m_distances[4];                     // 0x30
		hkVector4f m_positions[4];                // 0x40
		hkVector4f m_gskPosition;                 // 0x80
		unsigned char m_manifoldType;             // 0x90
		unsigned char m_useIncreasedIterations;   // 0x91
		unsigned char m_isNewSurface;             // 0x92
		unsigned char m_isNewManifold;            // 0x93
		int m_numVerticesOfQuad;                  // 0x94
		const hknpMaterial* m_materialB;          // 0x98
		unsigned int m_shapeKeyA;                 // 0xa0
		unsigned int m_shapeKeyB;                 // 0xa4
		void* m_collisionCache;                   // 0xa8
		void* m_collisionCacheInMainMemory;       // 0xb0
		hkVector4f m_comAOffset;                  // 0xc0
		hkVector4f m_comBOffset;                  // 0xd0
		hkVector4f m_invInertiaAndMassFactorA;    // 0xe0
		hkVector4f m_invInertiaAndMassFactorB;    // 0xf0
};

// src: PDB 1.10.155
struct hknpCdBodyBase
{
	public:
		const hknpBody* m_body;          // 0x00
		const void* m_quality;           // 0x08
		const hknpMotion* m_motion;      // 0x10
		const void* m_rootShape;         // 0x18
		const hknpMaterial* m_material;  // 0x20
		unsigned int m_shapeKey;         // 0x28
};

// src: PDB 1.10.155
class hknpStreamContactSolverTypes
{
	public:
		struct BuildConfig
		{
			public:
				hkVector4f m_comA;                        // 0x00
				hkVector4f m_comB;                        // 0x10
				hkRotationf m_orientA;                    // 0x20
				hkRotationf m_orientB;                    // 0x50
				hkSimdFloat32 m_linearRecoveryVel;        // 0x80
				hkSimdFloat32 m_exponentialRecoveryVel;   // 0x90
				hkHalf m_maxImpulse;                      // 0xa0
				unsigned char m_clipImpulseFraction;      // 0xa2
				hkHalf m_friction;                        // 0xa4
				hkHalf m_staticFrictionExtra;             // 0xa6
				hkHalf m_frictionRhsMultiplier;           // 0xa8
				hknpCollisionFlags m_bodyFlags;           // 0xac
				unsigned short m_qualityFlags;            // 0xb0
				const hknpModifierManager* m_modManager;  // 0xb8
				const void* m_tc;                         // 0xc0
		};

		struct MergeFriction
		{
			public:
				bool m_enable;            // 0x00
				int m_numSamples;         // 0x04
				float m_sumImpulses;      // 0x08
				hkVector4f m_applNormal;  // 0x10
				hkVector4f m_applPoint;   // 0x20
				hkVector4f m_M2;          // 0x30
		};

		struct BuildState
		{
			public:
				MergeFriction m_mergeFrict;
		};

		struct ConstraintState
		{
			public:
				hkVector4f m_invInertiaA;              // 0x00
				hkVector4f m_invInertiaB;              // 0x10
				hkVector4f* m_integratedFrictionRhs;   // 0x20
				float* m_distanceOffsets;              // 0x28
				float* m_prevFrameRhss;                // 0x30
				float* m_appliedImpulses;              // 0x38
		};
};

// src: PDB 1.10.155
class hknpStreamContactSolver
{
	public:
		static hknpStreamContactJacobian* buildJacobianCacheless( hknpManifold const& manifold, hknpSolverInfo const& solverInfo,
																  hknpModifierManager const* modifierManager, float frictionIn,
																  float maxImpulseIn, float clipImpulseFractionIn,
																  hknpCollisionFlags bodyFlagsIn, unsigned short bodyQualityFlagsIn,
																  hknpBody const* __restrict bodyA, hknpMotion const* motionA,
																  hknpMaterial const* childMaterialA, hknpBody const* __restrict bodyB,
																  hknpMotion const* motionB, hknpMaterial const* childMaterialB,
																  hknpCsContactJacWriter* writer );
};

namespace StreamContactSolver
{
	hknpStreamContactJacobian* buildContact( hknpSolverInfo const& solverInfo, hknpManifold const* manifold,
											 hknpStreamContactSolverTypes::BuildConfig const& bcfg,
											 hknpStreamContactSolverTypes::BuildState& bs,
											 hknpStreamContactSolverTypes::ConstraintState& cs,
											 hknpCdBodyBase const& cdBodyA, hknpCdBodyBase const& cdBodyB,
											 hknpCsContactJacWriter* writer );
}

// src: PC_PDB_2019 0x1416b36c0
hknpStreamContactJacobian* hknpStreamContactSolver::buildJacobianCacheless( hknpManifold const& manifold,
																		   hknpSolverInfo const& solverInfo,
																		   hknpModifierManager const* modifierManager,
																		   float frictionIn,
																		   float maxImpulseIn,
																		   float clipImpulseFractionIn,
																		   hknpCollisionFlags bodyFlagsIn,
																		   unsigned short bodyQualityFlagsIn,
																		   hknpBody const* __restrict bodyA,
																		   hknpMotion const* motionA,
																		   hknpMaterial const* childMaterialA,
																		   hknpBody const* __restrict bodyB,
																		   hknpMotion const* motionB,
																		   hknpMaterial const* childMaterialB,
																		   hknpCsContactJacWriter* writer )
{
	hknpStreamContactSolverTypes::BuildConfig bcfg;
	hknpStreamContactSolverTypes::BuildState bs;
	hknpStreamContactSolverTypes::ConstraintState cs;
	hknpCdBodyBase cdBodyA;
	hknpCdBodyBase cdBodyB;
	hkVector4f integratedFrictionRhs;

	// Nothing is cached on this path, so the per point data the builder reads
	// back (distance offsets, previous right hand sides, applied impulses) is zero.
	hkVector4f zeroedPointData[4];
	hkVector4f prevImpulses[4];

	bs.m_mergeFrict.m_enable = false;

	prevImpulses[0] = hkVector4f::getZero();
	prevImpulses[1] = hkVector4f::getZero();
	prevImpulses[2] = hkVector4f::getZero();
	prevImpulses[3] = hkVector4f::getZero();
	zeroedPointData[0] = hkVector4f::getZero();
	zeroedPointData[1] = hkVector4f::getZero();
	zeroedPointData[2] = hkVector4f::getZero();
	zeroedPointData[3] = hkVector4f::getZero();

	// Contact frame of both bodies.
	union FloatBits
	{
		float m_float;
		int m_int;
	} frictionBits, maxImpulseBits;

	maxImpulseBits.m_float = maxImpulseIn;
	frictionBits.m_float = frictionIn;
	hkHalf friction;
	friction.setStorage( (hkHalf::Storage)( frictionBits.m_int >> 16 ) );
	hkVector4Util::convertQuaternionToRotation( motionA->m_orientation, bcfg.m_orientA );

	integratedFrictionRhs.setZero();
	bcfg.m_comA = motionA->m_centerOfMassAndMassFactor;
	bcfg.m_comB = motionB->m_centerOfMassAndMassFactor;
	hkVector4Util::convertQuaternionToRotation( motionB->m_orientation, bcfg.m_orientB );

	switch ( manifold.m_manifoldType )
	{
		case 0:   // TYPE_NORMAL
			bcfg.m_maxImpulse.setStorage( (hkHalf::Storage)( maxImpulseBits.m_int >> 16 ) );
			bcfg.m_clipImpulseFraction = (unsigned char)( clipImpulseFractionIn * 0.003921569f );
			bcfg.m_friction = friction;
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 1:   // TYPE_TRIGGER
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction.setZero();
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 2:   // TYPE_TOI
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction = friction;
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 3:   // TYPE_DISABLED
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction.setZero();
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags.m_storage = 0;
			bcfg.m_qualityFlags = 0;
			break;
	}

	bcfg.m_comA.add( manifold.m_comAOffset );
	bcfg.m_comB.add( manifold.m_comBOffset );

	bcfg.m_linearRecoveryVel = hkSimdFloat32::fromFloat( DAT_142c4b7a8 );
	bcfg.m_exponentialRecoveryVel = hkSimdFloat32::fromFloat( DAT_142d3d798 );

	cs.m_integratedFrictionRhs = &integratedFrictionRhs;
	cs.m_distanceOffsets = (float*)&zeroedPointData[0];
	cs.m_prevFrameRhss = (float*)&zeroedPointData[0];
	cs.m_appliedImpulses = (float*)prevImpulses;

	cs.m_invInertiaA.load<4>( motionA->m_inverseInertia );
	cs.m_invInertiaB.load<4>( motionB->m_inverseInertia );

	bcfg.m_modManager = modifierManager;
	bcfg.m_tc = nullptr;

	// Gravity impulse of the step, scaled by the inverse mass of the pair, so a
	// fresh contact starts where the free motion would have taken it.
	hkVector4f invMassSum;
	invMassSum.setAdd( cs.m_invInertiaB, cs.m_invInertiaA );

	hkSimdFloat32 invMassTotal;
	invMassTotal.setReciprocal< HK_ACC_12_BIT, HK_DIV_SET_ZERO >( invMassSum.getComponent<3>() );

	hkSimdFloat32 nomGrav;
	nomGrav.load<1>( &solverInfo.m_nominalGravityLength );
	nomGrav.mul( solverInfo.m_subStepDeltaTime );
	invMassTotal.mul( nomGrav );
	invMassTotal.store<1>( cs.m_appliedImpulses );

	cdBodyA.m_body = bodyA;
	cdBodyA.m_motion = motionA;
	cdBodyA.m_rootShape = nullptr;
	cdBodyA.m_quality = nullptr;
	cdBodyA.m_material = childMaterialA;
	cdBodyA.m_shapeKey = (unsigned int)-1;

	cdBodyB.m_body = bodyB;
	cdBodyB.m_motion = motionB;
	cdBodyB.m_material = childMaterialB;
	cdBodyB.m_rootShape = nullptr;
	cdBodyB.m_quality = nullptr;
	cdBodyB.m_shapeKey = (unsigned int)-1;

	return StreamContactSolver::buildContact( solverInfo, &manifold, bcfg, bs, cs, cdBodyA, cdBodyB, writer );
}
}   // namespace f4m_1416b36c0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
