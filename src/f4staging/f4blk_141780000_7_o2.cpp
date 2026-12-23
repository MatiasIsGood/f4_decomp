// src/f4staging/f4blk_141780000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141787060
namespace f4m_141787060 {
// src: PDB 1.10.155
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
	enum FlagsEnum
	{
		DROP_MANIFOLD_CACHE = 0x1,
		FORCE_GSK_EXECUTION = 0x2,
		FORCE_GSK_SINGLE_POINT_MANIFOLD = 0x4,
		ALLOW_INTERIOR_TRIANGLE_COLLISIONS = 0x8,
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
	hkFlags<FlagsEnum, unsigned int> m_supportedFlags;
	hkFlags<FlagsEnum, unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};

// src: PDB 1.10.155
struct hknpCollisionCache
{
	unsigned int m_bodyA;
	unsigned int m_bodyB;
	unsigned char m_type;
	unsigned char m_sizeDiv16;
	unsigned short m_scratch;
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hknpSolverInfo;
struct hknpBody;
struct hknpMaterial;
struct hknpShape;

// src: PDB 1.10.155
struct hknpGskCollisionCache : hknpCollisionCache
{
	unsigned char m_gskCache[5];
	unsigned char m_propertyKeysUsed;
	unsigned short m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	unsigned int m_separatingNormal;

	void setQuality(hknpSolverInfo const& solverInfo, hknpBody const& bodyA, hknpBodyQuality const* qualityA, hknpMaterial const& materialA, hknpShape const& shapeA, hknpBody const& bodyB, hknpBodyQuality const* qualityB, hknpMaterial const& materialB, hknpShape const& shapeB);
};

// src: PDB 1.10.155
struct hknpSolverInfo
{
	unsigned char m_padding[96];
	hkSimdFloat32 m_distanceToLinearTim;
	unsigned char m_padding2[208];
};

// src: PDB 1.10.155
struct hknpBody
{
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	unsigned char m_padding2[44];
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	unsigned char m_padding3[20];
};

// src: PDB 1.10.155
struct hknpMaterial
{
	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	unsigned char m_padding2[40];
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned char m_padding3[22];
};

// src: PDB 1.10.155
struct hknpShape : hkReferencedObject
{
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 0x1,
		IS_CONVEX_POLYTOPE_SHAPE = 0x2,
		IS_COMPOSITE_SHAPE = 0x4,
		IS_HEIGHT_FIELD_SHAPE = 0x8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	hkFlags<FlagsEnum, unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	unsigned char m_dispatchType;
	float m_convexRadius;
	unsigned char m_padding[24];
};

extern __m128 const DAT_142dba620;

// src: PC_PDB_2019 0x141787060
void hknpGskCollisionCache::setQuality(hknpSolverInfo const& solverInfo, hknpBody const& bodyA, hknpBodyQuality const* qualityA, hknpMaterial const& materialA, hknpShape const& shapeA, hknpBody const& bodyB, hknpBodyQuality const* qualityB, hknpMaterial const& materialB, hknpShape const& shapeB)
{
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> v10;
	// Q14: Use requested flags only when qualityA has lower priority.
	if (qualityA->m_priority >= qualityB->m_priority)
	{
		v10.setAll(qualityB->m_supportedFlags.get());
		v10.andWith(qualityA->m_requestedFlags.get());
	}
	else
	{
		v10.setAll(qualityB->m_requestedFlags.get());
		v10.andWith(qualityA->m_supportedFlags.get());
	}

	if ((((materialB.m_flags.get() | materialA.m_flags.get()) & 0x200000) |
		 ((shapeB.m_flags.get() | shapeA.m_flags.get()) & 0x10)) != 0)
		v10.orWith(4);

	m_qualityFlagsOrTriggerFlags.setAll((unsigned short)v10.get());

	if ((bodyB.m_flags.get() & bodyA.m_flags.get() & 0x800) != 0)
	{
		__m128 v11 = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyA.m_maxContactDistance);
		__m128 v12 = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyB.m_maxContactDistance);
		// Q14: Reuse one scalar slot for both half-distance bit patterns.
		unsigned int factorBits = (unsigned int)((int)materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v13 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));
		factorBits = (unsigned int)((int)materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v14 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));

		m_linearTim = _mm_cvtsi128_si32(_mm_cvttps_epi32(_mm_min_ps(_mm_max_ps(_mm_add_ps(_mm_mul_ps(_mm_max_ps(_mm_shuffle_ps(v13, v13, 0), _mm_shuffle_ps(v14, v14, 0)), solverInfo.m_distanceToLinearTim.m_real), _mm_add_ps(_mm_shuffle_ps(v12, v12, 0), _mm_shuffle_ps(v11, v11, 0))), _mm_setzero_ps()), DAT_142dba620)));
	}
}
}   // namespace f4m_141787060

// @f4 0x1417871e0
namespace f4m_1417871e0 {
struct hknpThreadSafetyCheck
{
};
struct hknpContactJacobian
{
};
struct hknpManifoldCollisionCache
{
};
struct hknpCollisionCacheStream
{
};
struct hknpCdBodyBase
{
};
struct hknpModifierSharedData
{
};
struct hknpContactSolverType
{
    enum Enum
    {
        ENUM_0
    };
};
struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        ENUM_0
    };
};

struct hknpWorld
{
    char m_pad0[0x310];
    hknpContactSolverType::Enum m_contactSolverType;
    char m_pad314[0x37c];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpSimulationThreadContext
{
    hknpWorld* m_world;
};

struct hknpCollisionCache
{
    char m_pad0[9];
    unsigned char m_sizeDiv16;
    char m_padA[0x1e];
    __int64 m_jacobianBase;
    unsigned short m_jacobianIndex;
};

struct hknpThreadSafetyCheckRef
{
    hknpThreadSafetyCheck* m_check;
};

void FUN_1414b2500(hknpThreadSafetyCheck* check);
void FUN_1414b2640(hknpThreadSafetyCheck* check);
void FUN_141894690(hknpContactSolverType::Enum type, hknpContactJacobian* jacobian);
void FUN_1418948d0(hknpContactSolverType::Enum type, hknpContactJacobian* jacobian, hknpManifoldCollisionCache* cache);

struct hknpCollisionDetector
{
    virtual void unknown0();
    virtual void unknown1();
};

struct hknpConvexConvexCollisionDetector : hknpCollisionDetector
{
    virtual void destructCollisionCache(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* cdBodyA,
        hknpCdBodyBase* cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);

    virtual void destructAndKillJacobian(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* cdBodyA,
        hknpCdBodyBase* cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1417871e0
void hknpConvexConvexCollisionDetector::destructAndKillJacobian(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpCollisionCache* cacheToDestruct,
    hknpCollisionCacheStream* childCdCacheStream,
    hknpCollisionCacheStream* childCdCacheStreamPpu,
    hknpCdBodyBase* cdBodyA,
    hknpCdBodyBase* cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    if (cacheToDestruct->m_sizeDiv16 > 2)
    {
        hknpContactJacobian* jacobian = (hknpContactJacobian*)(cacheToDestruct->m_jacobianBase + cacheToDestruct->m_jacobianIndex);
        if (jacobian != nullptr)
        {
            hknpThreadSafetyCheckRef check = { &tl.m_world->m_threadSafetyCheck };
            hknpWorld* world = tl.m_world;
            FUN_1414b2500(check.m_check);
            hknpContactSolverType::Enum type = world->m_contactSolverType;
            FUN_1414b2640(check.m_check);
            FUN_141894690(type, jacobian);

            check.m_check = &tl.m_world->m_threadSafetyCheck;
            world = tl.m_world;
            FUN_1414b2500(check.m_check);
            type = world->m_contactSolverType;
            FUN_1414b2640(check.m_check);
            FUN_1418948d0(type, jacobian, nullptr);

            cacheToDestruct->m_jacobianBase = 0;
            cacheToDestruct->m_jacobianIndex = 0;
        }
    }
    destructCollisionCache(tl, sharedData, cacheToDestruct, childCdCacheStream, childCdCacheStreamPpu, cdBodyA, cdBodyB, reason);
}
}   // namespace f4m_1417871e0

// @f4 0x1417872c0
namespace f4m_1417872c0 {
void FUN_1417872c0(uint8_t *self,uint8_t *a1, uint8_t *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5, uint8_t *a6,uint8_t *a7,uint32_t a8)
{
    struct { uint32_t v; } w_v1;
    uint32_t *v2;
    int64_t *v3;
    uint32_t *v4;
    int v5;

    if (2 < (uint8_t)a3[9]) {
        w_v1.v = *(uint32_t *)(a3 + 0x24);
        v2 = *(uint32_t **)(a1 + 0x30);
        if ((*v2 & w_v1.v) != 0) {
            v5 = 0;
            v4 = v2;
            do {
                if ((v4[2] & w_v1.v) != 0) {
                    v3 = *(int64_t **)(v4 + 4);
                    (*(void (**)(int64_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t))(*v3 + 0x20))(v3,a1,a2,a6,a7,a3,a8);
                }
                v5 = v5 + 1;
                v4 = v4 + 4;
            } while (v5 < (int)v2[1]);
        }
    }
    return;
}
}   // namespace f4m_1417872c0

// @f4 0x141787380
namespace f4m_141787380 {
struct hknpCdBodyBase;
class hknpManifoldCollisionCache;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
namespace hknpCollisionCacheDestructReason {
enum Enum {};
}
class hknpManifoldCollisionCache {
public:
    void _fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x141787380
void hknpManifoldCollisionCache::_fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&tl;
    uint8_t * a2 = (uint8_t *)&sharedData;
    uint8_t * a3 = (uint8_t *)&cdBodyA;
    uint8_t * a4 = (uint8_t *)&cdBodyB;
    uint32_t a5 = (uint32_t)reason;
    struct { uint32_t v; } w_v1;
    uint32_t *v2;
    int64_t *v3;
    uint32_t *v4;
    int v5;

    v2 = *(uint32_t **)(a1 + 0x30);
    w_v1.v = *(uint32_t *)(self + 0x24);
    if ((*v2 & w_v1.v) != 0) {
        v5 = 0;
        v4 = v2;
        do {
            if ((v4[2] & w_v1.v) != 0) {
                v3 = *(int64_t **)(v4 + 4);
                (*(void (**)(int64_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t))(*v3 + 0x20))(v3,a1,a2,a3,a4,self,a5);
            }
            v5 = v5 + 1;
            v4 = v4 + 4;
        } while (v5 < (int)v2[1]);
    }
    return;
}
}   // namespace f4m_141787380
