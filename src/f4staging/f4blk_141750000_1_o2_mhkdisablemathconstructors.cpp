// src/f4staging/f4blk_141750000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"

// @f4 0x141751830
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141751830 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h and hkAabb16.inl
struct hkAabb16
{
	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;

	__forceinline void set(const hkAabb16& other)
	{
		hkIntVector packedCopy;
		packedCopy.m_quad = ((const hkIntVector&)other).m_quad;
		((hkIntVector*)this)->m_quad = packedCopy.m_quad;
	}

	__forceinline bool isValid() const
	{
		return (m_max[0] > m_min[0]) && (m_max[1] > m_min[1]) && (m_max[2] > m_min[2]);
	}

	__forceinline bool isEqual(const hkAabb16& testAabb) const
	{
		hkUint16 maxDiffX = m_max[0] - testAabb.m_max[0];
		hkUint16 maxDiffY = m_max[1] - testAabb.m_max[1];
		hkUint16 maxDiffZ = m_max[2] - testAabb.m_max[2];
		hkUint16 minDiffX = testAabb.m_min[0] - m_min[0];
		hkUint16 minDiffY = testAabb.m_min[1] - m_min[1];
		hkUint16 minDiffZ = testAabb.m_min[2] - m_min[2];
		maxDiffX |= maxDiffY;
		minDiffX |= minDiffY;
		maxDiffX |= maxDiffZ;
		minDiffX |= minDiffZ;
		maxDiffX |= minDiffX;
		return maxDiffX == 0;
	}

	__forceinline hkUint32 contains(const hkAabb16& testAabb) const
	{
		hkUint16 maxDiffX = m_max[0] - testAabb.m_max[0];
		hkUint16 maxDiffY = m_max[1] - testAabb.m_max[1];
		hkUint16 maxDiffZ = m_max[2] - testAabb.m_max[2];
		hkUint16 minDiffX = testAabb.m_min[0] - m_min[0];
		hkUint16 minDiffY = testAabb.m_min[1] - m_min[1];
		hkUint16 minDiffZ = testAabb.m_min[2] - m_min[2];
		maxDiffX |= maxDiffY;
		minDiffX |= minDiffY;
		maxDiffX |= maxDiffZ;
		minDiffX |= minDiffZ;
		maxDiffX |= minDiffX;
		hkUint32 ovl = (~maxDiffX) & 0x8000;
		return ovl;
	}
};

// hknpMotionUtil.cpp's file-scope constants for this unit: piTo512 (512/pi), nearlyOne (0.999), max255 (255).
extern const hkVector4f DAT_142dc4220;	// hknpMotionUtil_piTo512
extern const hkVector4f DAT_142dc4230;	// hknpMotionUtil_nearlyOne
extern const hkVector4f DAT_142dc4240;	// hknpMotionUtil_max255
extern const hkVector4f DAT_142dc0030;	// hkIntSpaceUtil::s_aabb16Max
extern const hkIntVector DAT_142dccd70;	// 65535 in each component
extern const hkUint32 DAT_142dc4250[4];	// hkPackedUnitVector's offset

class hknpShape;
class hknpMotion;
class hknpSimulationThreadContext;
class hknpWorld;
class hknpMotionManager;
class hknpBodyManager;
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hkContainerHeapAllocator;

// src: PDB 1.10.155 (class, base, members, methods, the size, 0x4)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId(int i);
	hknpBodyId();
};

// src: PDB 1.10.155 (class, base, members, methods, the size, 0x4)
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
	hknpMotionId(int i);
	hknpMotionId();
};

// src: PDB 1.10.155 (class, base, members, methods, the size, 0x2)
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId(int i);
	hknpMaterialId();
};

// src: PDB 1.10.155 (class, base, members, methods, the size, 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId(int i) : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>(i) {}
	hknpBodyQualityId();
};

// src: PDB 1.10.155 (class, base, the size, 0x4)
struct hknpCollisionFlags : public hkFlags<void, int>
{
	hknpCollisionFlags(const int& other);
	hknpCollisionFlags();
};

// src: PDB 1.10.155 (class, members, methods, the size, 0x90)
class hknpBody
{
public:
	enum SpuFlagsEnum
	{
	};

	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<enum hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;

	hkSimdFloat32 getCollisionLookAheadDistance() const
	{
		hkSimdFloat32 d;
		d.load<1>(&m_transform.getTranslation()(3));
		return d;
	}

	void setTransform(const hkTransformf& t)
	{
		m_transform.setTranslation(t.getTranslation());
		m_transform.getRotation().setCols(t.getRotation().getColumn(0), t.getRotation().getColumn(1), t.getRotation().getColumn(2));
	}
};

// src: PDB 1.10.155 (class, members, methods, the size, 0x80)
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int, 2147483647, struct hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	struct hknpMotionPropertiesIdTag
	{
	};
	unsigned char unknown0038[0x40 - 0x38];
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};

// src: PDB 1.10.155 (class, nested enumeration, members, methods, the size, 0x10)
class hknpBodyQuality
{
public:
	enum FlagsEnum
	{
		DROP_MANIFOLD_CACHE = 1,
		FORCE_GSK_EXECUTION = 2,
		FORCE_GSK_SINGLE_POINT_MANIFOLD = 4,
		ALLOW_INTERIOR_TRIANGLE_COLLISIONS = 8,
		ENABLE_SILHOUETTE_MANIFOLDS = 0x10,
		USE_HIGHER_QUALITY_CONTACT_SOLVING = 0x40,
		ENABLE_NEIGHBOR_WELDING = 0x80,
		ENABLE_MOTION_WELDING = 0x100,
		ENABLE_TRIANGLE_WELDING = 0x200,
		ANY_WELDING = 0x380,
		ENABLE_CONTACT_CACHING = 0x400,
		REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x800,
		FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x1000,
		ENABLE_FRICTION_ESTIMATION = 0x2000,
		CUSTOM_NO_SHAPE_KEY_IN_CACHE = 0x4000,
		FIRST_NON_CACHABLE_FLAG = 0x10000,
		CLIP_ANGULAR_VELOCITY = 0x10000,
		USE_DISCRETE_AABB_EXPANSION = 0x20000,
		MERGE_FRICTION_JACOBIANS = 0x40000
	};

	int m_priority;
	hkFlags<enum hknpBodyQuality::FlagsEnum, unsigned int> m_supportedFlags;
	hkFlags<enum hknpBodyQuality::FlagsEnum, unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h and hkIntSpaceUtil.inl
// src: PDB 1.10.155 (class, members, methods, the size, 0x60)
class hkIntSpaceUtil
{
public:
	static const hkVector4f s_aabb16Max;

	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl
__forceinline void hkIntSpaceUtil::convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
{
	hkVector4f mi; mi.setAdd(m_bitOffsetLow, aabbF.m_min);
	hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max);

	mi.mul(m_bitScale);
	ma.mul(m_bitScale);

	hkVector4f minVal; minVal.setZero();
	hkVector4f maxVal; maxVal.m_quad = DAT_142dc0030.m_quad;

	mi.setMax(minVal, mi);
	ma.setMax(minVal, ma);
	mi.setMin(maxVal, mi);
	ma.setMin(maxVal, ma);

	hkIntVector imi; imi.setConvertF32toS32(mi);
	hkIntVector ima; ima.setConvertF32toS32(ma);

	((hkIntVector&)aabbOut).setConvertU32ToU16(imi, ima);
}

// src: PDB 1.10.155 (class, members, methods, the size, 0x30)
class hknpShape : public hkReferencedObject
{
public:
	hkFlags<enum FlagsEnum, unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	unsigned char unknown0013[0x14 - 0x13];
	float m_convexRadius;
	unsigned __int64 m_userData;
	struct hkRefCountedProperties* m_properties;

	virtual unsigned int getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(const hkTransformf& aabbTransform, hkAabb& aabbOut) const;
};

// src: PDB 1.10.155 (class, members, methods)
class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
	unsigned char unknown0010[0x20 - 0x10];
	hknpBodyQuality m_qualities[32];

	const hknpBodyQuality& getEntry(hknpBodyQualityId id) const
	{
		return m_qualities[id.m_value];
	}
};

// src: PDB 1.10.155 (class, members, methods, the size, 0xc8)
class hknpBodyManager
{
public:
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
	unsigned char unknown0020[0xc8 - 0x20];

	hknpBody& accessBody(hknpBodyId id)
	{
		return m_bodies[id.m_value];
	}
};

// src: PDB 1.10.155 (class, members, methods, the size, 0x48)
class hknpMotionManager
{
public:
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
	unsigned char unknown0018[0x48 - 0x18];
};

// src: PDB 1.10.155 (class, bases, members, methods, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	unsigned char unknown0180[0x180 - 0x120];
	hkIntSpaceUtil m_intSpaceUtil;
	unsigned char unknown0330[0x330 - 0x1e0];
	hknpSolverInfo m_solverInfo;
	unsigned char unknown05d8[0x5d8 - 0x470];
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	unsigned char unknown06e0[0x6d0 - 0x5e0];

	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		return m_motionManager.m_motions[motionId.m_value];
	}
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb/hkAabbUtil.h and hkAabbUtil.inl
namespace hkAabbUtil
{
	__forceinline void expandAabbByMotion(const hkAabb& aabbIn, hkVector4fParameter motionA, hkVector4fParameter motionB, hkSimdFloat32Parameter anyDirectionExpansion, hkAabb& aabbOut)
	{
		hkVector4f zero; zero.setZero();
		hkVector4f expandLinMin;
		hkVector4f expandLinMax;

		expandLinMin.setMin(zero, motionA);
		expandLinMax.setMax(zero, motionA);

		expandLinMin.setMin(expandLinMin, motionB);
		expandLinMax.setMax(expandLinMax, motionB);

		expandLinMin.setSub(expandLinMin, anyDirectionExpansion);
		expandLinMax.setAdd(expandLinMax, anyDirectionExpansion);

		hkVector4f ma; ma.setAdd(aabbIn.m_max, expandLinMax);
		aabbOut.m_min.setAdd(aabbIn.m_min, expandLinMin);
		aabbOut.m_max = ma;
	}

}

// src: PDB 1.10.155 0x141752d00
inline void hknpMotionUtil_calcMxLinDeltaU16(const hknpSolverInfo* solverInfo, const hkVector4f& deltaDist, hkIntVector& deltaDistOut)
{
	hkVector4f deltaDistTimSpace; deltaDistTimSpace.setMul(deltaDist, solverInfo->m_distanceToLinearTim);
	deltaDistTimSpace.add(DAT_142dc4230);

	hkIntVector iDeltaDist; iDeltaDist.setConvertF32toS32(deltaDistTimSpace);
	hkIntVector zero; zero.setZero();
	iDeltaDist.setMaxS32(zero, iDeltaDist);
	iDeltaDist.setMinS32(DAT_142dccd70, iDeltaDist);

	deltaDistOut.m_quad = iDeltaDist.m_quad;
}

namespace hknpInternalMotionUtilFunctions
{
	template <int M>
	void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo, const hkMxVector<M>& deltaAngle, const hknpBody* const* bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut);

	// src: PC_PDB_2019 0x141752db0
	// @f4-second-body 0x141752db0
	// The radius is a packed hkVector4 (radius, 0, 0, 0); it multiplies angVel as a hkSimdReal operand.
	template <>
	void calcMxAngDeltaU8<1>(const hknpSolverInfo& solverInfo, const hkMxVector<1>& deltaAngle, const hknpBody* const* bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut)
	{
		hkVector4f radius; radius.load<1>(&bodies[0]->m_radiusOfComCenteredBoundingSphere);
		hkMxReal<1> angVelSqrd; angVelSqrd.setDot<3>(deltaAngle, deltaAngle);
		hkVector4f angVelSqrdMx; angVelSqrdMx.setZero(); angVelSqrd.storePacked(angVelSqrdMx);
		angVelSqrdMx.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f angVelInv; angVelInv.setSqrtInverse(angVelSqrdMx);
		hkVector4f angVel; angVel.setMul(angVelInv, angVelSqrdMx);

		deltaDistOut->m_quad = _mm_mul_ps(angVel.m_quad, radius.m_quad);

		angVel.m_quad = _mm_mul_ps(angVel.m_quad, DAT_142dc4220.m_quad);
		angVel.add(DAT_142dc4230);
		angVel.setMin(angVel, DAT_142dc4240);
		angDeltaU8Out->setConvertF32toU32(angVel);
	}
}

__forceinline void unpackPackedUnitVector(const hkPackedUnitVector<4>* packed, hkVector4f* vOut)
{
	hkIntVector zero; zero.setZero();
	hkIntVector iv16; iv16.loadNotAligned<2>((const hkUint32*)packed);
	hkIntVector iv32; iv32.setCombineHead16To32(iv16, zero);
	hkIntVector packedOffset; packedOffset.load<4>(DAT_142dc4250);
	iv32.setAddU32(iv32, packedOffset);
	hkVector4f v; iv32.convertS32ToF32(v);
	vOut->setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), v);
}

class hknpMotionUtil
{
public:
	static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion, const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo, hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out, hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);
	static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion, const hkSimdFloat32& deltaTime, hkAabb* aabbOut);

	static void updateBodyAfterMotionIntegration(hknpWorld* world, hknpBodyId bodyId);
};

static __forceinline void updateBodyAabbHelper(hknpBody* __restrict body, const hknpShape* __restrict shape, const hknpMotion* __restrict motion, const hknpBodyQuality* __restrict quality, const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil)
{
	if (!shape)
		return;
	
	hkAabb shapeAabb;
	shape->calcAabb(body->m_transform, shapeAabb);
	
	hkAabb newAabb;
	bool useFutureAabb;
	{
		hkVector4f expandLin1;
		hkVector4f expandLin0;
		hkSimdFloat32 anyDirectionExpansion;
		hkSimdFloat32 linearDirectionExpansion;
		hknpMotionUtil::calcSweepExpansion(body, *motion, solverInfo.m_collisionTolerance, solverInfo, &expandLin0, &expandLin1, &anyDirectionExpansion, &linearDirectionExpansion);
	
		hkSimdFloat32 anyDir = anyDirectionExpansion;
		((anyDir + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim).storeSaturateUint16(&body->m_maxContactDistance);
	
		useFutureAabb = !quality->m_requestedFlags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING) && quality->m_requestedFlags.anyIsSet(hknpBodyQuality::USE_DISCRETE_AABB_EXPANSION) && body->m_timAngle > 0x12;
		if (!useFutureAabb)
		{
			hkAabbUtil::expandAabbByMotion(shapeAabb, expandLin0, expandLin1, anyDir, newAabb);
		}
	}
	if (useFutureAabb)
	{
		hkSimdFloat32 maxContactDistance;
		maxContactDistance.setMax(body->getCollisionLookAheadDistance(), solverInfo.m_collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		hkAabb futureAabb;
		hknpMotionUtil::calcFutureAabb(*body, shape, *motion, solverInfo.m_deltaTime, &futureAabb);
		newAabb.setUnion(shapeAabb, futureAabb);
		newAabb.expandBy(maxContactDistance);
	}
	
	hkAabb16 newAabb16;
	intSpaceUtil.convertAabb(newAabb, newAabb16);
	if (body->m_aabb.isEqual(newAabb16))
		return;
	
	body->m_flags.orWith(0x1000);
	body->m_aabb.set(newAabb16);
}

class hknpInternalMotionUtil
{
public:
	template <int M>
	static __forceinline void _updateBodies(const hknpSimulationThreadContext* context, const int* bodyIds,
	hknpBody* __restrict* const bodies, const hknpShape* __restrict* const shapes,
	const hknpMotion* __restrict* const motions, const hknpBodyQuality* __restrict* const qualities,
	const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil)
{
	hkMxVector<1> linVel;
	linVel.gatherWithOffset<96>((const void**)motions);
	hkMxVector<1> angVel;
	angVel.gatherWithOffset<112>((const void**)motions);

	hkMxVector<1> angularTravel;
	angularTravel.m_vec.v[0].m_quad = _mm_mul_ps(solverInfo.m_deltaTime.m_real, angVel.m_vec.v[0].m_quad);
	hkIntVector angDeltaU8;
	hkTransformf transforms[1];
	hkIntVector deltaDistInt;
	hkVector4f deltaDist;
	hkMxReal<1> velSqrdMx;
	hkVector4f velInv;
	hkVector4f vel;
	hkVector4f velSqrd;
	hkMxVector<1> massCenterInBodySpace;
	hkMxQuaternion<1> worldQmotion;
	hkMxVector<1> centerShift;

	hknpInternalMotionUtilFunctions::calcMxAngDeltaU8<1>(solverInfo, angularTravel, &bodies[0], &angDeltaU8, &deltaDist);

	velSqrdMx.setDot<3>(linVel, linVel);
	velSqrd.setZero(); velSqrdMx.storePacked(velSqrd);
	velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
	velInv.setSqrtInverse(velSqrd);
	vel.setMul(velInv, velSqrd);
	hkMxQuaternion<1> motionToBody;
	hkMxVector<1> centerOfMass;
	vel.mul(solverInfo.m_deltaTime);
	deltaDist.setAdd(vel, deltaDist);

	hknpMotionUtil_calcMxLinDeltaU16(&solverInfo, deltaDist, deltaDistInt);

	worldQmotion.gatherWithOffset<16>((const void**)motions);
	unpackPackedUnitVector(&bodies[0]->m_motionToBodyRotation, &motionToBody.m_vec.v[0]);
	motionToBody.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();

	hkMxQuaternion<1> worldQbody;
	worldQbody.setMulInverseQ(worldQmotion, motionToBody);
	centerOfMass.gatherWithOffset<0>((const void**)motions);
	hkMxVectorUtil::gather3WComponents<1, 0>((const void**)bodies, massCenterInBodySpace);
	worldQbody.convertAndScatter<sizeof(hkTransformf)>(&transforms[0].getRotation());

	hkMxVectorUtil::rotateDirection(transforms, massCenterInBodySpace, centerShift);
	centerOfMass.sub(centerShift);

	if (bodies[0]->m_shape != nullptr)
	{
		hknpBody* body = bodies[0];
		hkVector4f w0;
		w0.setXYZ_W(transforms[0].getColumn<0>(), body->m_transform.getColumn<0>());
		hkVector4f w1;
		w1.setXYZ_W(transforms[0].getColumn<1>(), body->m_transform.getColumn<1>());
		hkVector4f w2;
		w2.setXYZ_W(transforms[0].getColumn<2>(), body->m_transform.getColumn<2>());
		hkVector4f w3;
		w3.setXYZ_W(centerOfMass.getVector<0>(), body->m_transform.getTranslation());
		body->m_timAngle = angDeltaU8.getU8<0>();
		body->m_maxTimDistance = deltaDistInt.m_quad.m128i_u16[0];
		body->m_transform.getRotation().setCols(w0, w1, w2);
		body->m_transform.setTranslation(w3);
	}

	for (int i = 0; i < M; ++i)
		updateBodyAabbHelper(bodies[i], shapes[i], motions[i], qualities[i], solverInfo, intSpaceUtil);
}
};


// src: PC_PDB_2019 0x141751830
void hknpMotionUtil::updateBodyAfterMotionIntegration(hknpWorld* world, hknpBodyId bodyId)
{
	hknpBody& body = world->m_bodyManager.accessBody(bodyId);
	const hknpMotion& motion = world->getMotion(body.m_motionId);
	const hknpBodyQuality& quality = world->m_qualityLibrary->getEntry(body.m_qualityId);
	hknpBody* bodies[1] = { &body };
	const hknpShape* shapes[1] = { body.m_shape };
	const hknpMotion* motions[1] = { &motion };
	const hknpBodyQuality* qualities[1] = { &quality };
	hknpInternalMotionUtil::_updateBodies<1>(0, 0, bodies, shapes, motions, qualities, world->m_solverInfo, world->m_intSpaceUtil);
}
}   // namespace f4m_141751830
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141751e70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141751e70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpWorld;
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpModifierManager;
struct hknpShapeTagCodec;
class hknpTriangleShape;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;
class hknpDeactivationStepInfo;
class hknpSpaceSplitterData;
class hkThreadLocalBlockStreamAllocator;
class hknpCsContactJacInjector;
class hknpCommandGrid;
class hknpIdxRange;
class hkRefCountedProperties;
template <typename T> class hknpGrid;

// src: PC_PDB_2019 0x141751e70
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 0x141751e70
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

extern const hkVector4f DAT_142dc0030; // Maximum quantized coordinate

// src: PC_PDB_2019 0x141751e70
class hkIntSpaceUtil
{
public:
    void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi; mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max);
        mi.mul(m_bitScale);
        ma.mul(m_bitScale);

        hkVector4f zero; zero.setZero();
        const hkVector4f maxVal = DAT_142dc0030;
        mi.setMax(zero, mi);
        ma.setMax(zero, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi; imi.setConvertF32toS32(mi);
        hkIntVector ima; ima.setConvertF32toS32(ma);
        hkIntVector result; result.setConvertU32ToU16(imi, ima);
        result.store<4>((hkUint32*)&aabbOut);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: PC_PDB_2019 0x141751e70
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x141751e70
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    // The rotation W lanes hold the center of mass in body space.
    // The translation W lane carries look-ahead distance.
    // Q14: Keep the high pairs separate from the final shuffles in the
    // SDK setXYZ_W operation. Each old W lane holds body metadata.
    __forceinline void setTransform(hkTransformf transform, hkUint16 distance)
    {
        hkQuadFloat32 zw[4];
        zw[1] = _mm_unpackhi_ps(transform.getColumn<1>().m_quad, m_transform.getColumn<1>().m_quad);
        zw[2] = _mm_unpackhi_ps(transform.getColumn<2>().m_quad, m_transform.getColumn<2>().m_quad);
        zw[3] = _mm_unpackhi_ps(transform.getTranslation().m_quad, m_transform.getColumn<3>().m_quad);
        m_maxTimDistance = distance;
        zw[0] = _mm_unpackhi_ps(transform.getColumn<0>().m_quad, m_transform.getColumn<0>().m_quad);

        hkQuadFloat32 cols[4];
        cols[0] = _mm_shuffle_ps(transform.getColumn<0>().m_quad, zw[0], _MM_SHUFFLE(3, 0, 1, 0));
        cols[1] = _mm_shuffle_ps(transform.getColumn<1>().m_quad, zw[1], _MM_SHUFFLE(3, 0, 1, 0));
        cols[2] = _mm_shuffle_ps(transform.getColumn<2>().m_quad, zw[2], _MM_SHUFFLE(3, 0, 1, 0));
        cols[3] = _mm_shuffle_ps(transform.getTranslation().m_quad, zw[3], _MM_SHUFFLE(3, 0, 1, 0));

        m_transform.getRotation().getColumn<1>() = cols[1];
        m_transform.getRotation().getColumn<0>() = cols[0];
        m_transform.getRotation().getColumn<2>() = cols[2];
        m_transform.getColumn(3) = cols[3];
    }
};

// src: PC_PDB_2019 0x141751e70
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x141751e70
class hknpBodyQuality
{
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

// src: reasoned from the command stores (size, primary type, secondary type, body id)
struct hknpBodyCommand
{
    hknpBodyCommand(hknpBodyId bodyId, hkUint16 secondaryType)
    {
        m_sizePaddedTo16 = (sizeof(hknpBodyCommand) + 15) & ~15;
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = secondaryType;
        m_bodyId = bodyId;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
    hknpBodyId m_bodyId;
};

// src: PC_PDB_2019 0x141751e70
class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const hknpBodyCommand& command);
};

// src: PC_PDB_2019 0x141751e70
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    hkUint8 m_storage[240];
};

// src: PC_PDB_2019 0x141751e70
class hknpSimulationThreadContext
{
public:
    void execCommand(const hknpBodyCommand& command) const { m_commandWriter->exec(command); }

    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<hkUint32> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<hkUint32> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
    int m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape*> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData*> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo*> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo*> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange>*> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkUint8 m_commandBlockStream[256]; // hkBlockStream<hkCommand>
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    hkPadSpu<hknpCommandGrid*> m_commandGrid;
    hkUint8 m_currentGridEntryRange[32]; // hkBlockStreamBase::LinkedRange
    int m_currentGridEntryDebug;
};

static_assert(sizeof(hknpBody) == 144, "Body layout");
static_assert(sizeof(hknpMotion) == 128, "Motion layout");
static_assert(sizeof(hknpShape) == 48, "Shape layout");
static_assert(sizeof(hknpBodyQuality) == 16, "Quality layout");
static_assert(sizeof(hknpSimulationThreadContext) == 992, "Thread context layout");

class hknpMotionUtil
{
public:
    static void updateAllBodies(const hknpSimulationThreadContext* tl, const hknpBodyId* dynamicBodyIds,
                                int numDynamicBodyIds, hknpBody* __restrict allBodies, hknpMotion* __restrict allMotions,
                                const hknpBodyQuality* __restrict allQualities, const hknpSolverInfo& solverInfo,
                                const hkIntSpaceUtil& intSpaceUtil);

    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
                                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                   hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
                                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                               const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);
};

extern const hkVector4f DAT_142dc4220; // hknpMotionUtil_piTo512
extern const hkVector4f DAT_142dc4230; // hknpMotionUtil_nearlyOne
extern const hkVector4f DAT_142dc4240; // hknpMotionUtil_max255
extern const hkIntVector DAT_142dccd70; // Maximum linear TIM distance

// src: PC_PDB_2019 0x141751e70
void hknpMotionUtil::updateAllBodies(const hknpSimulationThreadContext* tl, const hknpBodyId* dynamicBodyIds,
                                     int numDynamicBodyIds, hknpBody* __restrict allBodies, hknpMotion* __restrict allMotions,
                                     const hknpBodyQuality* __restrict allQualities, const hknpSolverInfo& solverInfo,
                                     const hkIntSpaceUtil& intSpaceUtil)
{
    const hknpBody* prefetchBody = allBodies;
    for (int i = 0; i < numDynamicBodyIds; i++)
    {
        hknpBody* bodies[1];
        const hknpMotion* motions[1];
        const hknpBodyQuality* qualities[1];
        const hknpShape* shapes[1];
        hkMath::prefetch128(&allMotions[prefetchBody->m_motionId]);
        // Prefetch the next body and keep its motion id available for the following iteration.
        const int nextIndex = i + 1;
        if (nextIndex < numDynamicBodyIds)
        {
            hkMath::prefetch128(&allBodies[int(dynamicBodyIds[nextIndex].value())]);
            prefetchBody = &allBodies[int(dynamicBodyIds[nextIndex].value())];
        }

        for (int lane = 0; lane < 1; ++lane)
        {
            // Q14: Keep the single-element arrays of the inlined _updateBodies<1>.
            bodies[lane] = &allBodies[int(dynamicBodyIds[i].value())];
            motions[lane] = &allMotions[int(bodies[lane]->m_motionId)];
            qualities[lane] = &allQualities[bodies[lane]->m_qualityId];
        }
        shapes[0] = bodies[0]->m_shape;
        if (shapes[0])
        {
            bodies[0]->m_flags &= ~0x3c00;
        }

        hknpBody& body = *bodies[0];
        const hknpMotion& motion = *motions[0];
        const hknpBodyQuality& quality = *qualities[0];
        const hknpMotion* const initialMotion = motions[0];
        hkMxVectorf<1> linVel, angVel;
        linVel.m_vec.v[0] = motions[0]->m_previousStepLinearVelocity;
        angVel.m_vec.v[0] = initialMotion->m_previousStepAngularVelocity;
        {
            hkVector4f angularDisplacement;
            angularDisplacement.setMul(angVel.getVector<0>(), solverInfo.m_deltaTime);
            hknpBody* const b = bodies[0];
            hkVector4f radius;
            radius.m_quad = _mm_castsi128_ps(
                _mm_cvtsi32_si128(b->m_radiusOfComCenteredBoundingSphere.getStorage() * 65536));

            hkMxRealf<1> velSqrdMx;
            velSqrdMx.m_real.r[0] = angularDisplacement.lengthSquared<3>();
            hkVector4f velSqrd;
            velSqrd.setZero();
            velSqrdMx.storePacked(velSqrd);
            velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
            hkVector4f inverseLength;
            inverseLength.setSqrtInverse(velSqrd);
            hkVector4f vel;
            vel.setMul(velSqrd, inverseLength);

            hkVector4f deltaDist;
            deltaDist.setMul(vel, radius);
            // Q14: Reuse the angular displacement for the encoded angle.
            hkVector4f& angle = angularDisplacement;
            angle.setMul(vel, DAT_142dc4220);
            angle.add(DAT_142dc4230);
            angle.setMin(angle, DAT_142dc4240);
            hkIntVector angDeltaU8;
            angDeltaU8.setConvertF32toU32(angle);

            velSqrdMx.setDot<3>(linVel, linVel);
            velSqrd.setZero();
            velSqrdMx.storePacked(velSqrd);
            velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
            inverseLength.setSqrtInverse(velSqrd);
            vel.setMul(velSqrd, inverseLength);

            deltaDist.addMul(vel, solverInfo.m_deltaTime);
            deltaDist.mul(solverInfo.m_distanceToLinearTim);
            deltaDist.add(DAT_142dc4230);
            hkIntVector deltaDistInt;
            deltaDistInt.setConvertF32toS32(deltaDist);
            // Clamp the encoded distance to the linear TIM range.
            hkIntVector minimum;
            minimum.setZero();
            deltaDistInt.setMaxS32(minimum, deltaDistInt);
            deltaDistInt.setMinS32(DAT_142dccd70, deltaDistInt);

            hkTransformf transforms[1];
            hkMxVectorf<1> massCenterInBodySpace;
            hkMxVectorf<1> centerShift;
            hkMxQuaternionf<1> motionToBody;
            hkMxQuaternionf<1> worldQmotion;

            hkMxVectorf<1> centerOfMass;
            worldQmotion.m_vec.v[0] = motions[0]->m_orientation.m_vec;
            centerOfMass.m_vec.v[0] = initialMotion->m_centerOfMassAndMassFactor;
            hkVector4f rotation;
            b->m_motionToBodyRotation.unpack(&rotation);
            motionToBody.m_vec.v[0] = rotation;
            const hkSimdFloat32 mcX = b->m_transform.getColumn<0>().getComponent<3>();
            motionToBody.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
            const hkSimdFloat32 mcY = b->m_transform.getColumn<1>().getComponent<3>();
            hkMxQuaternionf<1> worldQbody;
            worldQbody.setMulInverseQ(worldQmotion, motionToBody);
            const __m128 mcZ = _mm_shuffle_ps(b->m_transform.getColumn<2>().m_quad, b->m_transform.getColumn<2>().m_quad, 0xff);
            massCenterInBodySpace.m_vec.v[0].m_quad = _mm_movelh_ps(_mm_unpacklo_ps(mcX.m_real, mcY.m_real), _mm_unpacklo_ps(mcZ, mcZ));
            worldQbody.convertAndScatter<sizeof(hkTransformf)>(&transforms[0].getRotation());
            hkMxVectorUtil::rotateDirection(transforms, massCenterInBodySpace, centerShift);
            transforms[0].getTranslation().setSub(centerOfMass.getVector<0>(), centerShift.getVector<0>());

            if (shapes[0])
            {
                // Q14: Write to the same batch lane as the active shape.
                bodies[0]->m_timAngle = angDeltaU8.getU8<0>();
                bodies[0]->setTransform(transforms[0], deltaDistInt.m_quad.m128i_u16[0]);
            }
        }
        const hknpShape* shape = shapes[0];
        if (shape)
        {
            hkAabb shapeAabb;
            shape->calcAabb(body.m_transform, shapeAabb);

            hkAabb sweptAabb;
            {
                hkVector4f linExpansion0;
                hkVector4f linExpansion1;
                hkSimdFloat32 anyDirectionExpansion;
                hkSimdFloat32 linearDirectionExpansion;
                hknpMotionUtil::calcSweepExpansion(&body, motion, solverInfo.m_collisionTolerance, solverInfo,
                                                   &linExpansion0, &linExpansion1, &anyDirectionExpansion,
                                                   &linearDirectionExpansion);

                hkSimdFloat32 maxContactDistance = (anyDirectionExpansion + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim;
                maxContactDistance.storeSaturateUint16(&body.m_maxContactDistance);

                if (!(quality.m_requestedFlags & 0x80) && (quality.m_requestedFlags & 0x20000) && body.m_timAngle > 18)
                {
                    hkSimdFloat32 lookAhead = hkSimdFloat32::fromFloat(body.m_transform.getTranslation()(3));
                    hkSimdFloat32 halfTolerance = solverInfo.m_collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                    lookAhead.setMax(lookAhead, halfTolerance);
                    // Replace the radial expansion with the look-ahead used for the predicted bounds.
                    anyDirectionExpansion = lookAhead;

                    hkAabb futureAabb;
                    hknpMotionUtil::calcFutureAabb(body, shape, motion, solverInfo.m_deltaTime, &futureAabb);
                    sweptAabb.m_min.setMin(shapeAabb.m_min, futureAabb.m_min);
                    sweptAabb.m_max.setMax(shapeAabb.m_max, futureAabb.m_max);
                    sweptAabb.m_max.setAdd(sweptAabb.m_max, lookAhead);
                    sweptAabb.m_min.setSub(sweptAabb.m_min, lookAhead);
                }
                else
                {
                    // Build a displacement box from zero and the two sweep endpoints.
                    hkVector4f upper;
                    upper.setZero();
                    sweptAabb.m_min = upper;
                    upper.setMax(upper, linExpansion0);
                    sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion0);
                    upper.setMax(upper, linExpansion1);
                    sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion1);
                    upper.setAdd(upper, anyDirectionExpansion);
                    sweptAabb.m_min.setSub(sweptAabb.m_min, anyDirectionExpansion);
                    sweptAabb.m_min.add(shapeAabb.m_min);
                    sweptAabb.m_max.setAdd(upper, shapeAabb.m_max);
                }
            }

            __declspec(align(16)) hkAabb16 newAabb16;
            intSpaceUtil.convertAabb(sweptAabb, newAabb16);
            // Q14: Reuse the X extent in the validity check and quantized comparison.
            const hkUint16& updatedMaxX = newAabb16.m_max[0];
            if (!(updatedMaxX > newAabb16.m_min[0] && newAabb16.m_max[1] > newAabb16.m_min[1] && newAabb16.m_max[2] > newAabb16.m_min[2]) && tl)
            {
                tl->execCommand(hknpBodyCommand(body.m_id, 0xc));
            }

            // Only flag a body if one of the six quantized extents has changed.
            const hkUint16& previousMinX = bodies[0]->m_aabb.m_min[0];
            if (hkUint16((body.m_aabb.m_max[0] - updatedMaxX) |
                         (body.m_aabb.m_max[1] - newAabb16.m_max[1]) |
                         (body.m_aabb.m_max[2] - newAabb16.m_max[2]) |
                         (newAabb16.m_min[0] - previousMinX) |
                         (newAabb16.m_min[1] - body.m_aabb.m_min[1]) |
                         (newAabb16.m_min[2] - body.m_aabb.m_min[2])))
            {
                __declspec(align(16)) hkAabb16 shapeAabb16;
                intSpaceUtil.convertAabb(shapeAabb, shapeAabb16);
                // Each high bit signals that the current shape crossed an old bound.
                hkUint32 diff = hkUint16(body.m_aabb.m_max[0] - shapeAabb16.m_max[0]) |
                      hkUint16(body.m_aabb.m_max[1] - shapeAabb16.m_max[1]) |
                      hkUint16(body.m_aabb.m_max[2] - shapeAabb16.m_max[2]) |
                      hkUint16(shapeAabb16.m_min[0] - body.m_aabb.m_min[0]) |
                      hkUint16(shapeAabb16.m_min[1] - body.m_aabb.m_min[1]) |
                      hkUint16(shapeAabb16.m_min[2] - body.m_aabb.m_min[2]);
                if (!(~diff & 0x8000) && tl)
                {
                    tl->execCommand(hknpBodyCommand(body.m_id, 0xe));
                }
                body.m_flags |= 0x1000;
                hkIntVector packedBounds;
                packedBounds.load<4>(reinterpret_cast<const hkUint32*>(&newAabb16));
                packedBounds.store<4>(reinterpret_cast<hkUint32*>(&body.m_aabb));
            }
        }
    }
}
}   // namespace f4m_141751e70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
