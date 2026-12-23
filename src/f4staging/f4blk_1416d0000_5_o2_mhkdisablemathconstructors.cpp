// src/f4staging/f4blk_1416d0000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416d55f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416d55f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpModifierManager;

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes the PDB
// gives no member name for are gaps named by their offset)
struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x80, gaps named by their offset)
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    unsigned char unknown008[0x8];
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155 (base, the size, 0x80)
struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType
    {
        TYPE_NORMAL = 0,
        TYPE_TRIGGER = 1,
        TYPE_TOI = 2,
        TYPE_DISABLED = 3
    };
};

template <int I0> struct hknpPaddedManifold;

// src: PDB 1.10.155 (the instance hknpPaddedManifold<0>, base, the members used, at their offsets, the size, 0x100, gaps named by their offset)
template <>
struct hknpPaddedManifold<0> : public hknpManifoldBase
{
    unsigned char unknown080[0x10];
    hkEnum<enum hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char unknown091[0x2f];
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    unsigned char unknown0e0[0x20];
};

// src: PDB 1.10.155 (base, the size, 0x100)
struct hknpManifold : public hknpPaddedManifold<0>
{
};

namespace hknpBodyQuality
{
    enum FlagsEnum;
}
namespace hknpCollisionCacheType
{
    enum Enum;
}

// src: PDB 1.10.155 (members at their offsets, the size, 0x10)
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<enum hknpCollisionCacheType::Enum, unsigned char> m_type;
    unsigned char m_sizeDiv16;
    unsigned char unknown00a[0x2];
    unsigned short m_linearTim;
    hkFlags<enum hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

// src: PDB 1.10.155 (base, the constructor, the size, 0x20, gaps named by their offset)
struct hknpGskCollisionCache : public hknpCollisionCache
{
    hknpGskCollisionCache();

    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x4)
struct hknpManifoldSolverInfo
{
    enum FlagsEnum;

    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<enum hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

// src: PDB 1.10.155 (base, the constructors, the size, 0x4)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags(const int& other);
    hknpCollisionFlags();
};

namespace hkBlockStreamBase
{
    struct Block;
}

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0x50, gaps named by their offset)
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldCollisionCache();

    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    unsigned char unknown028[0xa];
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    unsigned char unknown036[0x2];
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char unknown03b[0x15];
};

// src: PDB 1.10.155 (the constructor, the members used, at their offsets, the size, 0x3e0, gaps named by their offset)
class hknpSimulationThreadContext
{
public:
    hknpSimulationThreadContext();

    unsigned char unknown000[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    unsigned char unknown038[0x3a8];
};

namespace hknpStreamContactSolverTypes
{
    // src: PDB 1.10.155 (the constructor, the members used, at their offsets, the size, 0xd0, gaps named by their offset)
    struct BuildConfig
    {
        BuildConfig();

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
        hknpCollisionFlags m_bodyFlags;
        unsigned short m_qualityFlags;
        const hknpModifierManager* m_modManager;
        const hknpSimulationThreadContext* m_tc;
        unsigned char unknown0c8[0x8];

        void initConfig(const hknpManifold& manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext& tc, const hknpManifoldCollisionCache& cache);
    };
}

// src: PC_PDB_2019 0x1416d55f0
void hknpStreamContactSolverTypes::BuildConfig::initConfig(const hknpManifold& manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext& tc, const hknpManifoldCollisionCache& cache)
{
    const hknpModifierManager* modManager = tc.m_modifierManager; // Q14: the modifier manager read from the thread context, kept for the bytes (the PDB lists no such local; read at its use instead, the target DIFFERS)
    const unsigned short qualityFlags = cache.m_qualityFlagsOrTriggerFlags.get(); // Q14: the quality flags read from the cache, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERS)
    const hknpCollisionFlags bodyFlags = cache.m_collisionFlags; // Q14: the collision flags read from the cache, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERS)

    switch (manifold.m_manifoldType)
    {
    case hknpManifoldBase::TYPE_NORMAL:
        m_maxImpulse = cache.m_maxImpulse;
        m_clipImpulseFraction = cache.m_fractionOfClippedImpulseToApply;
        m_friction = cache.m_friction;
        m_staticFrictionExtra = cache.m_staticFrictionExtra;
        m_frictionRhsMultiplier = cache.m_manifoldSolverInfo.m_frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_TRIGGER:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_TOI:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction = cache.m_friction;
        m_staticFrictionExtra = cache.m_staticFrictionExtra;
        m_frictionRhsMultiplier = cache.m_manifoldSolverInfo.m_frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_DISABLED:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags.clear();
        m_qualityFlags = 0;
        break;
    }

    m_comA.add(manifold.m_comAOffset);
    m_comB.add(manifold.m_comBOffset);
    m_linearRecoveryVel.load<1>(&linRecVel);
    m_exponentialRecoveryVel.load<1>(&expRecVel);
    m_modManager = modManager;
    m_tc = &tc;
}
}   // namespace f4m_1416d55f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
