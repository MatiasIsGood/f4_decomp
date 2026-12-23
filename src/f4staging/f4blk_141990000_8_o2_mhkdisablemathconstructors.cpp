// src/f4staging/f4blk_141990000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141998050
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141998050 {
// src: rebuilt from the listing, PDB layouts and PDB line map; inlined hkVector4f/hkSimdFloat32/hkVector4UtilImpl members are the SDK's (prelude); no Mx bodies in 2014 SDK
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setSurfaceVelocity@hknpMxContactJacobianUtil@@YAXAEBUhknpSolverInfo@@PEIAUhknpManifoldCollisionCache@@PEIAU?$hknpMxContactJacobianBase@$00@@HAEBVhkVector4f@@3@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactJacobianUtil.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
template<int V0> struct hknpMxContactJacobianBase;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkPackedUnitVector8;
namespace hkcdGsk {
	struct Cache;
}
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpCollisionCache;
struct hknpCollisionCacheType;
struct hknpCollisionFlags;
struct hknpContactFrictionJacobian;
struct hknpContactJacobianTypes;
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpSolverInfo;
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hkPackedUnitVector8
{
	unsigned int m_packed;
};
namespace hkcdGsk {
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyQuality
{
public:
	enum FlagsEnum {};
	int m_priority;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};
struct hknpCollisionCacheType
{
	enum Enum {};
};
struct hknpCollisionCache
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;
	unsigned char m_sizeDiv16;
	__declspec(align(2)) unsigned char m_scratch[0x2];
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpGskCollisionCache : public hknpCollisionCache
{
	hkcdGsk::Cache m_gskCache;
	unsigned char m_propertyKeysUsed;
	hknpMaterialId m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	hkPackedUnitVector8 m_separatingNormal;
};
struct hknpManifoldSolverInfo
{
	enum FlagsEnum {};
	hkHalf m_frictionRhsMultiplier;
	unsigned char m_manifoldIndex;
	hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;
};
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
	hknpManifoldSolverInfo m_manifoldSolverInfo;
	hknpCollisionFlags m_collisionFlags;
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	hkHalf m_friction;
	hkHalf m_staticFrictionExtra;
	hkHalf m_restitution;
	hkHalf m_maxImpulse;
	unsigned char m_fractionOfClippedImpulseToApply;
	unsigned char m_numContactPoints;
	__declspec(align(4)) unsigned char m_scratch2[0x4];
	hkVector4f m_integratedFrictionRhs;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpContactFrictionJacobian
{
	float m_frictionEffMass[3];
	float m_frictionRadius[1];
	float m_frictionRhs[3];
	float m_maxFrictionImpulse[1];
	hkHalf m_deltaFictionRhs[3];
	hkHalf m_padding;
	unsigned char pad_0028[0x8];
	hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};
struct hknpContactJacobianTypes
{
	struct HeaderData;
	struct HeaderData
	{
		unsigned int m_solverVelIdA;
		unsigned int m_solverVelIdB;
		hknpBodyId m_bodyIdA;
		hknpBodyId m_bodyIdB;
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned char m_cellIndexA;
		unsigned char m_cellIndexB;
		unsigned char m_manifoldType;
		unsigned char m_isLinkFlipped;
		unsigned char m_numContactPoints;
		unsigned char m_frictionEnabled;
		unsigned char m_fractionOfClippedImpulseToApply;
		unsigned char m_padding[1];
		hknpCollisionFlags m_enabledModifiers;
		float m_contactPointMinusComA_DotNormal;
		hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
	};
	template<int V0> struct ContactPointData
	{
		hkHalf m_angular[1][8];
		float m_effectiveMass[1];
		float m_rhs[1];
		unsigned char pad_0018[0x8];
	};
};
template<> struct hknpMxContactJacobianBase<1>
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[1];
	unsigned char m_disableNegImpulseClip;
	unsigned char m_useIncreasedIterations;
	unsigned char m_maxNumContactPoints;
	unsigned char m_executeLastIterationOnly;
	float m_maxImpulsePerStep[1];
	unsigned char pad_0038[0x8];
	float m_massChangerData[1];
	hkVector4f m_linear0[1];
	hknpContactJacobianTypes::ContactPointData<1> m_contactPointData[4];
	hknpContactFrictionJacobian m_friction[1];
};
namespace hknpMxContactJacobianUtil {
	void setSurfaceVelocity(hknpSolverInfo const & solverInfo, hknpManifoldCollisionCache * __restrict cache, hknpMxContactJacobianBase<1> * __restrict mxJac, int mxJacIdx, hkVector4f const & linVel4, hkVector4f const & angVel4);
}
namespace hknpMxContactJacobianUtil {
void setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpManifoldCollisionCache* __restrict cache, hknpMxContactJacobianBase<1>* __restrict mxJac, int mxJacIdx, const hkVector4f& linVel4, const hkVector4f& angVel4)
{
    const hkVector4f normalInWorld = mxJac->m_linear0[mxJacIdx];
    const hkSimdFloat32 angVel = normalInWorld.dot<3>(angVel4);

    if (cache)
    {
        hkVector4f vel;
        vel.setXYZ_W(linVel4, angVel);
        hkSimdFloat32 frictionRhsMultiplier;
        frictionRhsMultiplier.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        hkVector4f rhs4 = cache->m_integratedFrictionRhs;
        rhs4.addMul(frictionRhsMultiplier * solverInfo.m_deltaTime, vel);
        rhs4.store<4>((hkFloat32*)&cache->m_integratedFrictionRhs);
    }

    hkVector4f friction0Lin0, friction1Lin0;
    hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(normalInWorld, friction0Lin0, friction1Lin0);
    const hkSimdFloat32 linVel0 = friction0Lin0.dot<3>(linVel4);
    const hkSimdFloat32 linVel1 = friction1Lin0.dot<3>(linVel4);

    hknpContactFrictionJacobian* fj = &mxJac->m_friction[mxJacIdx];
    {
        const hkSimdFloat32 rhsFactor = -hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        hkSimdFloat32 dRhs0; dRhs0.load<1>(&fj->m_deltaFictionRhs[0]);
        hkSimdFloat32 dRhs1; dRhs1.load<1>(&fj->m_deltaFictionRhs[1]);
        hkSimdFloat32 dRhs;  dRhs.load<1>(&fj->m_deltaFictionRhs[2]);
        dRhs0.addMul(rhsFactor, linVel0);
        dRhs1.addMul(rhsFactor, linVel1);
        dRhs.addMul(rhsFactor, angVel);
        dRhs0.store<1>(&fj->m_deltaFictionRhs[0]);
        dRhs1.store<1>(&fj->m_deltaFictionRhs[1]);
        dRhs.store<1>(&fj->m_deltaFictionRhs[2]);
    }

    if (cache)
    {
        hkSimdFloat32 frictionRhsMultiplier;
        frictionRhsMultiplier.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        const hkSimdFloat32 rhsFactor = solverInfo.m_frictionRhsFactor * solverInfo.m_deltaTime * frictionRhsMultiplier;
        hkSimdFloat32 dRhs0; dRhs0.load<1>(&fj->m_frictionRhs[0]);
        hkSimdFloat32 dRhs1; dRhs1.load<1>(&fj->m_frictionRhs[1]);
        hkSimdFloat32 dRhs;  dRhs.load<1>(&fj->m_frictionRhs[2]);
        dRhs0.addMul(rhsFactor, linVel0);
        dRhs1.addMul(rhsFactor, linVel1);
        dRhs.addMul(rhsFactor, angVel);
        dRhs0.store<1>(&fj->m_frictionRhs[0]);
        dRhs1.store<1>(&fj->m_frictionRhs[1]);
        dRhs.store<1>(&fj->m_frictionRhs[2]);
    }
}
}
}   // namespace f4m_141998050
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
