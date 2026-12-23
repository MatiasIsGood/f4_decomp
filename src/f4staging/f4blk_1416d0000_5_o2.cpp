// src/f4staging/f4blk_1416d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>

// @f4 0x1416d5470
namespace f4m_1416d5470 {
typedef uint32_t hkUint32;

namespace hkString
{
    inline void memClear4(void* dst, int numWords)
    {
        hkUint32* d = static_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; i--)
        {
            *(d++) = 0;
        }
    }
}

namespace StreamContactSolver
{
    struct SolveStateHdr
    {
        void init(int numPoints);

        float frictionFraction;
        float firstNormalImpulse;
    };

    // Clears the header word and one impulse per contact point.
    // src: PC_PDB_2019 0x1416d5470
    void SolveStateHdr::init(int numPoints)
    {
        int numBytes = int(sizeof(float)) * numPoints + int(sizeof(float));
        hkString::memClear4(this, numBytes / 4);
    }
}
}   // namespace f4m_1416d5470

// @f4 0x1416d5740
namespace f4m_1416d5740 {
extern "C"
{
	extern const float DAT_142c4b7a8;
	extern const float DAT_142c5b73c;
	extern const float DAT_142d3d798;
}

// Havok collision-detection types of the streaming contact solver. Only the
// members this code reads are declared. Layouts: hknpCdBodyBase, hknpManifold,
// hknpMotion, BuildConfig and ConstraintState follow the 1.10.155 symbols.
// src: PDB 1.10.155

struct hknpBody;                       // src: PDB 1.10.155
struct hknpBodyQuality;                // src: PDB 1.10.155
struct hknpShape;                      // src: PDB 1.10.155
struct hknpMaterial;                   // src: PDB 1.10.155
struct hknpManifoldCollisionCache;     // src: PDB 1.10.155
struct hknpSimulationThreadContext;    // src: PDB 1.10.155
class hknpModifierManager;             // src: PDB 1.10.155

struct hkcdManifold4
{
	int m_numPoints;              // 0x00
	float m_minimumDistance;      // 0x04
	hkVector4f m_normal;          // 0x10
	hkVector4f m_weldNormal;      // 0x20
	float m_distances[4];         // 0x30
	hkVector4f m_positions[4];    // 0x40
};

struct hknpManifoldBase : public hkcdManifold4
{
	enum ManifoldType
	{
		TYPE_NORMAL = 0,
		TYPE_TRIGGER,
		TYPE_TOI,
		TYPE_DISABLED
	};
};

struct hknpManifold : public hknpManifoldBase
{
	hkVector4f m_gskPosition;                                             // 0x080
	hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType; // 0x090
	unsigned char m_useIncreasedIterations;                               // 0x091
	unsigned char m_isNewSurface;                                         // 0x092
	unsigned char m_isNewManifold;                                        // 0x093
	int m_numVerticesOfQuad;                                              // 0x094
	const hknpMaterial* m_materialB;                                      // 0x098
	unsigned int m_shapeKeyA;                                             // 0x0a0
	unsigned int m_shapeKeyB;                                             // 0x0a4
	hknpManifoldCollisionCache* m_collisionCache;                         // 0x0a8
	hknpManifoldCollisionCache* m_collisionCacheInMainMemory;             // 0x0b0
	char m_unnamedPadding[8];                                             // 0x0b8
	hkVector4f m_comAOffset;                                              // 0x0c0
	hkVector4f m_comBOffset;                                              // 0x0d0
	hkVector4f m_invInertiaAndMassFactorA;                                // 0x0e0
	hkVector4f m_invInertiaAndMassFactorB;                                // 0x0f0
};

struct hknpMotion
{
	hkVector4f m_centerOfMassAndMassFactor;   // 0x00
	hkQuaternionf m_orientation;              // 0x10
	hkHalf m_inverseInertia[4];               // 0x20
};

struct hknpCdBodyBase
{
	const hknpBody* m_body;             // 0x00
	const hknpBodyQuality* m_quality;   // 0x08
	const hknpMotion* m_motion;         // 0x10
	const hknpShape* m_rootShape;       // 0x18
	const hknpMaterial* m_material;     // 0x20
	unsigned int m_shapeKey;            // 0x28
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

namespace hknpStreamContactSolverTypes
{
	struct BuildConfig
	{
		hkVector4f m_comA;                  // 0x00
		hkVector4f m_comB;                  // 0x10
		hkRotationf m_orientA;              // 0x20
		hkRotationf m_orientB;              // 0x50
		hkSimdFloat32 m_linearRecoveryVel;  // 0x80
		hkSimdFloat32 m_exponentialRecoveryVel; // 0x90
		hkHalf m_maxImpulse;                // 0xa0
		unsigned char m_clipImpulseFraction;    // 0xa2
		hkHalf m_friction;                  // 0xa4
		hkHalf m_staticFrictionExtra;       // 0xa6
		hkHalf m_frictionRhsMultiplier;     // 0xa8
		hknpCollisionFlags m_bodyFlags;     // 0xac
		unsigned short m_qualityFlags;      // 0xb0
		const hknpModifierManager* m_modManager;            // 0xb8
		const hknpSimulationThreadContext* m_tc;            // 0xc0
	};

	struct ConstraintState
	{
		hkVector4f m_invInertiaA;           // 0x00
		hkVector4f m_invInertiaB;           // 0x10
		hkVector4f* m_integratedFrictionRhs;    // 0x20
		float* m_distanceOffsets;           // 0x28
		float* m_prevFrameRhss;             // 0x30
		float* m_appliedImpulses;           // 0x38
	};
}

namespace StreamContactSolver
{
	// src: PC_PDB_2019 0x1416d5740
	void initContactBuildingParams(
		const hknpManifold& manifold,
		const hknpSolverInfo& solverInfo,
		const hknpModifierManager* modifierManager,
		float frictionIn,
		float maxImpulseIn,
		float clipImpulseFractionIn,
		hknpCollisionFlags bodyFlagsIn,
		unsigned short bodyQualityFlagsIn,
		const hknpBody* bodyA,
		const hknpMotion* motionA,
		const hknpMaterial* childMaterialA,
		const hknpBody* bodyB,
		const hknpMotion* motionB,
		const hknpMaterial* childMaterialB,
		hkVector4f* frictionRhsBuffer,
		float* distancesOfssetBuffer,
		float* prevRhsBuffer,
		float* prevImpulsesBuffer,
		hknpStreamContactSolverTypes::BuildConfig& bcfgOut,
		hknpStreamContactSolverTypes::ConstraintState& csOut,
		hknpCdBodyBase& cdBodyAOut,
		hknpCdBodyBase& cdBodyBOut)
	{
		// friction is kept as a half float and used by two of the types
		hkHalf maxImpulse;
		maxImpulse = maxImpulseIn;
		hkHalf friction;
		friction = frictionIn;

		bcfgOut.m_comA = motionA->m_centerOfMassAndMassFactor;
		bcfgOut.m_comB = motionB->m_centerOfMassAndMassFactor;

		hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, bcfgOut.m_orientA);
		hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, bcfgOut.m_orientB);

		switch (manifold.m_manifoldType.val())
		{
		case hknpManifoldBase::TYPE_NORMAL:
			bcfgOut.m_maxImpulse = maxImpulse;
			bcfgOut.m_clipImpulseFraction = (unsigned char)(clipImpulseFractionIn * 0.003921569f);
			bcfgOut.m_friction = friction;
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_TRIGGER:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction.setStorage(0);
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_TOI:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction = friction;
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_DISABLED:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction.setStorage(0);
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags.clear();
			bcfgOut.m_qualityFlags = 0;
			break;
		}

		bcfgOut.m_comA.add(manifold.m_comAOffset);
		hknpStreamContactSolverTypes::BuildConfig* __restrict bcfgPtr = &bcfgOut;
		bcfgPtr->m_comB.add(manifold.m_comBOffset);
		bcfgPtr->m_linearRecoveryVel.setFromFloat(DAT_142c4b7a8);
		bcfgOut.m_exponentialRecoveryVel.setFromFloat(DAT_142d3d798);
		bcfgPtr->m_modManager = modifierManager;
		bcfgPtr->m_tc = nullptr;

		// The inverse inertia is stored as four half floats and is widened to a
		// vector by placing each half in the high end of its float lane.
		_mm_store_ps(reinterpret_cast<float*>(&csOut.m_invInertiaA), _mm_castsi128_ps(_mm_unpacklo_epi16(
			_mm_setzero_si128(),
			_mm_castps_si128(_mm_castpd_ps(_mm_load_sd((const double*)&motionA->m_inverseInertia[0]))))));
		csOut.m_invInertiaB.getQuad() = _mm_castsi128_ps(_mm_unpacklo_epi16(
			_mm_setzero_si128(),
			_mm_castps_si128(_mm_castpd_ps(_mm_load_sd((const double*)&motionB->m_inverseInertia[0])))));

		hkVector4f invInertiaSum;
		invInertiaSum.setAdd(csOut.m_invInertiaA, csOut.m_invInertiaB);
		hkSimdFloat32 invInertia = invInertiaSum.getW();

		hkSimdFloat32 effMass;
		effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(invInertia);

		hkSimdFloat32 accPerSubStep;
		accPerSubStep.setFromFloat(solverInfo.m_nominalGravityLength);
		accPerSubStep.mul(solverInfo.m_subStepDeltaTime);
		effMass.mul(accPerSubStep);
		*prevImpulsesBuffer = effMass.getReal();

		csOut.m_integratedFrictionRhs = frictionRhsBuffer;
		csOut.m_distanceOffsets = distancesOfssetBuffer;
		csOut.m_prevFrameRhss = prevRhsBuffer;
		csOut.m_appliedImpulses = prevImpulsesBuffer;

		cdBodyAOut.m_body = bodyA;
		cdBodyAOut.m_rootShape = nullptr;
		cdBodyAOut.m_material = childMaterialA;
		cdBodyAOut.m_quality = nullptr;
		cdBodyAOut.m_motion = motionA;
		cdBodyAOut.m_shapeKey = 0xFFFFFFFF;

		cdBodyBOut.m_body = bodyB;
		cdBodyBOut.m_rootShape = nullptr;
		cdBodyBOut.m_material = childMaterialB;
		cdBodyBOut.m_quality = nullptr;
		cdBodyBOut.m_motion = motionB;
		cdBodyBOut.m_shapeKey = 0xFFFFFFFF;
	}
}
}   // namespace f4m_1416d5740

// @f4 0x1416d5af0
namespace f4m_1416d5af0 {
extern const __m128 DAT_142dba810;
extern const __m128 DAT_142dba820;
extern const __m128 DAT_143828620;

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[8];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[6];
    hkHalf m_integrationFactor;
    unsigned int m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

namespace hknpStreamContactSolverTypes {
struct BuildConfig {
    hkVector4f m_comA;
    hkVector4f m_comB;
    hkRotationf m_orientA;
    hkRotationf m_orientB;
    hkSimdFloat32 m_linearRecoveryVel;
    hkSimdFloat32 m_exponentialRecoveryVel;
    hkHalf m_maxImpulse;
    unsigned char m_clipImpulseFraction;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_frictionRhsMultiplier;
    unsigned int m_bodyFlags;
    unsigned short m_qualityFlags;
    const void* m_modManager;
    const void* m_tc;

    void initMotion(hknpMotion const* motionA, hknpMotion const* motionB);
};
}

static __forceinline void convertQuatToRot(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);

    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1, 0, 0, 1));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2, 2, 1, 1));
    tmp2 = _mm_mul_ps(tmp2, tmp3);

    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3, 3, 3, 2));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0, 1, 2, 2));
    tmp4 = _mm_mul_ps(tmp4, tmp5);

    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);

    hkQuadFloat32 tmp6 = DAT_143828620;
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);

    tmp2 = _mm_xor_ps(tmp2, DAT_142dba810);
    tmp4 = _mm_xor_ps(tmp4, DAT_142dba820);
    tmp4 = _mm_add_ss(tmp4, DAT_143828620);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);

    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, DAT_142dba810);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, _MM_SHUFFLE(2, 3, 0, 1));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);

    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, _MM_SHUFFLE(2, 0, 3, 1));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

// src: PC_PDB_2019 0x1416d5af0
void hknpStreamContactSolverTypes::BuildConfig::initMotion(
    hknpMotion const* motionA, hknpMotion const* motionB)
{
    m_comA = motionA->m_centerOfMassAndMassFactor;
    m_comB = motionB->m_centerOfMassAndMassFactor;
    convertQuatToRot(motionA->m_orientation, m_orientA);
    convertQuatToRot(motionB->m_orientation, m_orientB);
}
}   // namespace f4m_1416d5af0

// @f4 0x1416d5c20
namespace f4m_1416d5c20 {
struct hkVector4f { __m128 m_quad; };

struct hknpManifoldCollisionCache
{
    char pad00[0x0b];
    uint8_t m_b;                    // 0x0b
    char pad0c[0x15 - 0x0c];
    uint8_t m_flags;                // 0x15
    char pad16[2];
    uint32_t m_count;               // 0x18
    char pad1c[0x3b - 0x1c];
    uint8_t m_numContactPoints;     // 0x3b
    char pad3c[4];
    hkVector4f m_integratedFrictionRhs;     // 0x40
};

namespace hknpStreamContactSolverTypes {

struct ConstraintState
{
    hkVector4f m_invInertiaA;
    hkVector4f m_invInertiaB;
    hkVector4f* m_integratedFrictionRhs;
    float* m_distanceOffsets;
    float* m_prevFrameRhss;
    float* m_appliedImpulses;

    void initState(hknpManifoldCollisionCache& cache);
};

static inline float* getImpulsesApplied(hknpManifoldCollisionCache& cache)
{
    int jacSize = 1 - (cache.m_flags & 1);
    int a = (((cache.m_count & 0xf) * 4 + 15) & ~15) * jacSize;
    int b = (cache.m_b + (cache.m_flags & 1) * 4) * 16;
    return (float*)((char*)&cache + (a + b));
}

static inline float* getPreviousFrameRhs(hknpManifoldCollisionCache& cache)
{
    int n = (cache.m_numContactPoints + 3) & ~3;
    return (float*)((char*)getImpulsesApplied(cache) + n * 8);
}

static inline float* getDistanceOffsets(hknpManifoldCollisionCache& cache)
{
    int n = (cache.m_numContactPoints + 3) & ~3;
    return (float*)((char*)getImpulsesApplied(cache) + n * 4);
}

// src: PC_PDB_2019 0x1416d5c20
void ConstraintState::initState(hknpManifoldCollisionCache& cache)
{
    m_integratedFrictionRhs = &cache.m_integratedFrictionRhs;
    m_distanceOffsets = getDistanceOffsets(cache);
    m_prevFrameRhss = getPreviousFrameRhs(cache);
    m_appliedImpulses = getImpulsesApplied(cache);
}

}
}   // namespace f4m_1416d5c20

// @f4 0x1416d5fe0
namespace f4m_1416d5fe0 {
// hknpCsContactJacWriter: the solve-state info word is at +0x28.
struct hknpCsContactJacWriter {
    unsigned long long pad00;
    unsigned long long pad08;
    unsigned long long pad10;
    unsigned long long pad18;
    unsigned long long pad20;
    unsigned long long m_solveStateInfo;  // +0x28
};

// hknpCsContactJacRange: its own solve-state info copy is at +0x40.
struct hknpCsContactJacRange {
    unsigned long long pad00;
    unsigned long long pad08;
    unsigned long long pad10;
    unsigned long long pad18;
    unsigned long long pad20;
    unsigned long long pad28;
    unsigned long long pad30;
    unsigned long long pad38;
    unsigned long long m_solveStateInfo;  // +0x40
};

extern void FUN_14175eab0(hknpCsContactJacRange* self, const hknpCsContactJacWriter* it);

// src: PC_PDB_2019 0x1416d5fe0
void FUN_1416d5fe0(hknpCsContactJacRange* self, const hknpCsContactJacWriter* it)
{
    FUN_14175eab0(self, it);
    self->m_solveStateInfo = it->m_solveStateInfo;
}
}   // namespace f4m_1416d5fe0
