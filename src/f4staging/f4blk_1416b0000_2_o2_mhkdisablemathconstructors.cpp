// src/f4staging/f4blk_1416b0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416b2d90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416b2d90 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpStreamContactJacobianUtil::scaleAngularPart (0x1416b2d90, 206 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?scaleAngularPart@hknpStreamContactJacobianUtil@@SAXPEAUhknpStreamContactJacobian@@UhknpBodyId@@MM@Z
// signature:  public: static void __cdecl hknpStreamContactJacobianUtil::scaleAngularPart(struct hknpStreamContactJacobian *,struct hknpBodyId,float,float)
// params:     hknpStreamContactJacobian * jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor
// locals:     ff, emfVector, bodyIndex, emf, ffVector, jf  (names only: the PDB facts carry no local types)
// inlined:    load, operator==, mul, getJacFriction
//   inlined callee candidates (same object file, by name): hkEnum<enum hknpManifoldBase::ManifoldType,unsigned char>::operator==
// lines:      20 statement groups from the dev PDB line table (1.10.155 rva 0x16b2d80, identical)
//   +0x00..+0x03 hknpstreamcontactjacobianutil.h:461  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x04..+0x08 hknpstreamcontactjacobianutil.h:465  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x09..+0x2e hknpstreamcontactjacobianutil.h:471  8 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x2f..+0x32 hknpstreamcontactjacobianutil.h:468  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x33..+0x36 hknpstreamcontactjacobianutil.h:471  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x37..+0x4f hknpstreamcontactjacobianutil.h:465  6 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x50..+0x52 hknpstreamcontactjacobianutil.h:473  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x53..+0x56 hknpstreamcontactjacobianutil.h:471  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x57..+0x5d hknpstreamcontactjacobianutil.h:473  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x5e..+0x62 hknpstreamcontactjacobianutil.h:471  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x63..+0x80 hknpstreamcontactjacobianutil.h:479  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x81..+0x84 hknpstreamcontactjacobianutil.h:477  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x85..+0x86 hknpstreamcontactjacobianutil.h:479  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x87..+0x8f hknpstreamcontactjacobianutil.h:481  3 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x90..+0x93 hknpstreamcontactjacobianutil.h:482  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x94..+0x96 hknpstreamcontactjacobianutil.h:481  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x97..+0xa4 hknpstreamcontactjacobianutil.h:482  4 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xa5..+0xb6 hknpstreamcontactjacobianutil.h:483  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xb7..+0xc8 hknpstreamcontactjacobianutil.h:484  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xc9..+0xcd hknpstreamcontactjacobianutil.h:486  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   statement order: 461 465 471 468 471 465 473 471 473 471 479 477 479 481 482 481 482 483 484 486
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpStreamContactSolver.obj  (module hknpStreamContactSolver.obj, compiler 17.0.61219.0, build_diff identical, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Stream/hknpStreamContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:204
// types:      14 defined here, 2 forward-declared, 3 enums; UNRESOLVED: hknpCollisionCache::<unnamed-type-m_scratch> (anonymous or compiler-generated type); hknpManifoldCollisionCache::<unnamed-type-m_scratch2> (anonymous or compiler-generated type)
// enums:      hknpBodyQuality::FlagsEnum, hknpCollisionCacheType::Enum, hknpManifoldSolverInfo::FlagsEnum (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkBlockStreamBase {
    struct Block;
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
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpStreamContactJacobian;
struct hknpStreamContactJacobianUtil;
// havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:204  (size 0x1)
struct hknpStreamContactJacobianUtil
{
    static void scaleAngularPart(hknpStreamContactJacobian * jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor);   // the target
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:25  (size 0x40)
struct hknpStreamContactJacobian
{
    unsigned char m_type;   // 0x0
    unsigned char m_flags;   // 0x1
    unsigned char m_numPoints;   // 0x2
    unsigned char m_frictionType;   // 0x3
    unsigned char m_modTypes;   // 0x4
    unsigned char m_manifoldType;   // 0x5
    unsigned char m_clipImpulseFraction;   // 0x6
    unsigned char m_padding0;   // 0x7
    hknpBodyId m_bodyA;   // 0x8
    hknpBodyId m_bodyB;   // 0xc
    unsigned int m_solverVelIdA;   // 0x10
    unsigned int m_solverVelIdB;   // 0x14
    float m_clipMaxImpulse;   // 0x18
    unsigned int m_padding1;   // 0x1c
    hkVector4f m_normal;   // 0x20
    hkPackedUnitVector<3> m_contactPlaneNormal;   // 0x30
    unsigned short m_padding2;   // 0x36
    hknpManifoldCollisionCache* m_manifoldCache;   // 0x38
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:17  (size 0x1)
struct hknpBodyIdBaseDiscriminant
{
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/common/base/math/vector/hkpackedvector3.h:317  (size 0x4)
struct hkPackedUnitVector8
{
    unsigned int m_packed;   // 0x0
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:21  (size 0x5)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}
// havok/source/physics/physics/dynamics/body/hknpbodyquality.h:19  (size 0x10)
class hknpBodyQuality
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    int m_priority;   // 0x0
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;   // 0x4
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;   // 0x8
    float m_contactCachingRelativeMovementThreshold;   // 0xc
};
// havok/source/physics/physics/hknptypes.h:355  (size 0x1)
struct hknpCollisionCacheType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h:51  (size 0x10)
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;   // 0x8
    unsigned char m_sizeDiv16;   // 0x9
    __declspec(align(2)) unsigned char m_scratch[0x2];   // 0xa: unnamed type in the PDB (no record); its bytes up to the next field
    unsigned short m_linearTim;   // 0xc
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;   // 0xe
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:27  (size 0x20)
struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;   // 0x10
    unsigned char m_propertyKeysUsed;   // 0x15
    hknpMaterialId m_shapeBmaterialId;   // 0x16
    unsigned int m_propertyOffsets;   // 0x18
    hkPackedUnitVector8 m_separatingNormal;   // 0x1c
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:145  (size 0x4)
struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkHalf m_frictionRhsMultiplier;   // 0x0
    unsigned char m_manifoldIndex;   // 0x2
    hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;   // 0x3
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:182  (size 0x50)
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;   // 0x20
    hknpCollisionFlags m_collisionFlags;   // 0x24
    hkBlockStreamBase::Block* m_contactJacobianBlock;   // 0x28
    unsigned short m_contactJacobianOffset;   // 0x30
    hkHalf m_friction;   // 0x32
    hkHalf m_staticFrictionExtra;   // 0x34
    hkHalf m_restitution;   // 0x36
    hkHalf m_maxImpulse;   // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;   // 0x3a
    unsigned char m_numContactPoints;   // 0x3b
    __declspec(align(4)) unsigned char m_scratch2[0x4];   // 0x3c: unnamed type in the PDB (no record); its bytes up to the next field
    hkVector4f m_integratedFrictionRhs;   // 0x40
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpStreamContactJacobianUtil hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hknpStreamContactJacobian hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 64 ? 1 : -1];
typedef char hkl_off1_m_type[offsetof(hkl_t1, m_type) == 0 ? 1 : -1];
typedef char hkl_off1_m_flags[offsetof(hkl_t1, m_flags) == 1 ? 1 : -1];
typedef char hkl_off1_m_numPoints[offsetof(hkl_t1, m_numPoints) == 2 ? 1 : -1];
typedef char hkl_off1_m_frictionType[offsetof(hkl_t1, m_frictionType) == 3 ? 1 : -1];
typedef char hkl_off1_m_modTypes[offsetof(hkl_t1, m_modTypes) == 4 ? 1 : -1];
typedef char hkl_off1_m_manifoldType[offsetof(hkl_t1, m_manifoldType) == 5 ? 1 : -1];
typedef char hkl_off1_m_clipImpulseFraction[offsetof(hkl_t1, m_clipImpulseFraction) == 6 ? 1 : -1];
typedef char hkl_off1_m_padding0[offsetof(hkl_t1, m_padding0) == 7 ? 1 : -1];
typedef char hkl_off1_m_bodyA[offsetof(hkl_t1, m_bodyA) == 8 ? 1 : -1];
typedef char hkl_off1_m_bodyB[offsetof(hkl_t1, m_bodyB) == 12 ? 1 : -1];
typedef char hkl_off1_m_solverVelIdA[offsetof(hkl_t1, m_solverVelIdA) == 16 ? 1 : -1];
typedef char hkl_off1_m_solverVelIdB[offsetof(hkl_t1, m_solverVelIdB) == 20 ? 1 : -1];
typedef char hkl_off1_m_clipMaxImpulse[offsetof(hkl_t1, m_clipMaxImpulse) == 24 ? 1 : -1];
typedef char hkl_off1_m_padding1[offsetof(hkl_t1, m_padding1) == 28 ? 1 : -1];
typedef char hkl_off1_m_normal[offsetof(hkl_t1, m_normal) == 32 ? 1 : -1];
typedef char hkl_off1_m_contactPlaneNormal[offsetof(hkl_t1, m_contactPlaneNormal) == 48 ? 1 : -1];
typedef char hkl_off1_m_padding2[offsetof(hkl_t1, m_padding2) == 54 ? 1 : -1];
typedef char hkl_off1_m_manifoldCache[offsetof(hkl_t1, m_manifoldCache) == 56 ? 1 : -1];
typedef hknpBodyId hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 4 ? 1 : -1];
typedef hknpBodyIdBaseDiscriminant hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hknpManifoldCollisionCache hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 80 ? 1 : -1];
typedef char hkl_off4_m_manifoldSolverInfo[offsetof(hkl_t4, m_manifoldSolverInfo) == 32 ? 1 : -1];
typedef char hkl_off4_m_collisionFlags[offsetof(hkl_t4, m_collisionFlags) == 36 ? 1 : -1];
typedef char hkl_off4_m_contactJacobianBlock[offsetof(hkl_t4, m_contactJacobianBlock) == 40 ? 1 : -1];
typedef char hkl_off4_m_contactJacobianOffset[offsetof(hkl_t4, m_contactJacobianOffset) == 48 ? 1 : -1];
typedef char hkl_off4_m_friction[offsetof(hkl_t4, m_friction) == 50 ? 1 : -1];
typedef char hkl_off4_m_staticFrictionExtra[offsetof(hkl_t4, m_staticFrictionExtra) == 52 ? 1 : -1];
typedef char hkl_off4_m_restitution[offsetof(hkl_t4, m_restitution) == 54 ? 1 : -1];
typedef char hkl_off4_m_maxImpulse[offsetof(hkl_t4, m_maxImpulse) == 56 ? 1 : -1];
typedef char hkl_off4_m_fractionOfClippedImpulseToApply[offsetof(hkl_t4, m_fractionOfClippedImpulseToApply) == 58 ? 1 : -1];
typedef char hkl_off4_m_numContactPoints[offsetof(hkl_t4, m_numContactPoints) == 59 ? 1 : -1];
typedef char hkl_off4_m_scratch2[offsetof(hkl_t4, m_scratch2) == 60 ? 1 : -1];
typedef char hkl_off4_m_integratedFrictionRhs[offsetof(hkl_t4, m_integratedFrictionRhs) == 64 ? 1 : -1];
typedef hknpGskCollisionCache hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 32 ? 1 : -1];
typedef char hkl_off5_m_gskCache[offsetof(hkl_t5, m_gskCache) == 16 ? 1 : -1];
typedef char hkl_off5_m_propertyKeysUsed[offsetof(hkl_t5, m_propertyKeysUsed) == 21 ? 1 : -1];
typedef char hkl_off5_m_shapeBmaterialId[offsetof(hkl_t5, m_shapeBmaterialId) == 22 ? 1 : -1];
typedef char hkl_off5_m_propertyOffsets[offsetof(hkl_t5, m_propertyOffsets) == 24 ? 1 : -1];
typedef char hkl_off5_m_separatingNormal[offsetof(hkl_t5, m_separatingNormal) == 28 ? 1 : -1];
typedef hknpCollisionCache hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_bodyA[offsetof(hkl_t6, m_bodyA) == 0 ? 1 : -1];
typedef char hkl_off6_m_bodyB[offsetof(hkl_t6, m_bodyB) == 4 ? 1 : -1];
typedef char hkl_off6_m_type[offsetof(hkl_t6, m_type) == 8 ? 1 : -1];
typedef char hkl_off6_m_sizeDiv16[offsetof(hkl_t6, m_sizeDiv16) == 9 ? 1 : -1];
typedef char hkl_off6_m_scratch[offsetof(hkl_t6, m_scratch) == 10 ? 1 : -1];
typedef char hkl_off6_m_linearTim[offsetof(hkl_t6, m_linearTim) == 12 ? 1 : -1];
typedef char hkl_off6_m_qualityFlagsOrTriggerFlags[offsetof(hkl_t6, m_qualityFlagsOrTriggerFlags) == 14 ? 1 : -1];
typedef hknpCollisionCacheType hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 1 ? 1 : -1];
typedef hknpBodyQuality hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_priority[offsetof(hkl_t8, m_priority) == 0 ? 1 : -1];
typedef char hkl_off8_m_supportedFlags[offsetof(hkl_t8, m_supportedFlags) == 4 ? 1 : -1];
typedef char hkl_off8_m_requestedFlags[offsetof(hkl_t8, m_requestedFlags) == 8 ? 1 : -1];
typedef char hkl_off8_m_contactCachingRelativeMovementThreshold[offsetof(hkl_t8, m_contactCachingRelativeMovementThreshold) == 12 ? 1 : -1];
typedef hkcdGsk::Cache hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 5 ? 1 : -1];
typedef char hkl_off9_m_vertexIds[offsetof(hkl_t9, m_vertexIds) == 0 ? 1 : -1];
typedef char hkl_off9_m_dimAb[offsetof(hkl_t9, m_dimAb) == 4 ? 1 : -1];
typedef hknpMaterialId hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 2 ? 1 : -1];
typedef hkPackedUnitVector8 hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 4 ? 1 : -1];
typedef char hkl_off11_m_packed[offsetof(hkl_t11, m_packed) == 0 ? 1 : -1];
typedef hknpManifoldSolverInfo hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 4 ? 1 : -1];
typedef char hkl_off12_m_frictionRhsMultiplier[offsetof(hkl_t12, m_frictionRhsMultiplier) == 0 ? 1 : -1];
typedef char hkl_off12_m_manifoldIndex[offsetof(hkl_t12, m_manifoldIndex) == 2 ? 1 : -1];
typedef char hkl_off12_m_flags[offsetof(hkl_t12, m_flags) == 3 ? 1 : -1];
typedef hknpCollisionFlags hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 4 ? 1 : -1];

struct hkl_JacPoint { hkVector4f m_ang[2]; };

// src: reconstructed from the PDB line map (hknpstreamcontactjacobianutil.h / hknpstreamcontactsolver.cpp); no SDK body for hknp in the 2014 tree
void hknpStreamContactJacobianUtil::scaleAngularPart(hknpStreamContactJacobian* jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor)
{
    const int bodyIndex = (bodyId == jh->m_bodyA) ? 0 : 1;
    const int numPoints = jh->m_numPoints;

    __declspec(align(16)) float emfVector[4] = { effMassFactor, effMassFactor, effMassFactor, 1.0f };
    hkVector4f emf; emf.load<4>(emfVector);
    hkl_JacPoint* pt = (hkl_JacPoint*)(jh + 1);
    for (int i = 0; i < numPoints; i++, pt++)
    {
        pt->m_ang[bodyIndex].mul(emf);
    }

    __declspec(align(16)) float ffVector[4] = { frictionFactor, frictionFactor, frictionFactor, 1.0f };
    hkVector4f ff; ff.load<4>(ffVector);
    if (jh->m_frictionType >= 3)
    {
        hkVector4f* jf = (hkVector4f*)((char*)jh + ((numPoints + 2) << 5));
        jf[(__int64)bodyIndex + 1].mul(ff);
        jf[(__int64)bodyIndex + 4].mul(ff);
        jf[(__int64)bodyIndex + 6].mul(ff);
    }
}
}   // namespace f4m_1416b2d90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416b2e70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416b2e70 {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: rebuilt from the listing, PDB layouts and PDB line map; inlined hkVector4f/hkSimdFloat32/hkVector4UtilImpl members are the SDK's (prelude); no stream bodies in 2014 SDK
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
namespace hkBlockStreamBase {
	struct Block;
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
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;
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
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};
	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};
struct hknpStreamContactJacobianUtil
{
	static hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh);
	static hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr);
	static void setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpStreamContactJacobian* jh, const hkVector4f& linVel4, const hkVector4f& angVel4);
};
void hknpStreamContactJacobianUtil::setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpStreamContactJacobian* jh, const hkVector4f& linVel4, const hkVector4f& angVel4)
{
	const hkVector4f normalInWorld = jh->m_normal;
	const hkSimdFloat32 angVel = normalInWorld.dot<3>(angVel4);

	hknpManifoldCollisionCache* cache = jh->m_manifoldCache;
	if (cache)
	{
		hkVector4f vel;
		vel.setXYZ_W(linVel4, angVel);
		hkSimdFloat32 dRhs1;
		dRhs1.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
		hkVector4f rhs4 = cache->m_integratedFrictionRhs;
		rhs4.addMul(dRhs1 * solverInfo.m_deltaTime, vel);
		rhs4.store<4>((hkFloat32*)&cache->m_integratedFrictionRhs);
	}

	if (jh->m_frictionType >= 3)
	{
		hkVector4f friction0Lin0, friction1Lin0;
		hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(normalInWorld, friction0Lin0, friction1Lin0);
		const hkSimdFloat32 linVel0 = friction0Lin0.dot<3>(linVel4);
		const hkSimdFloat32 linVel1 = friction1Lin0.dot<3>(linVel4);

		hknpStreamContactSolverTypes::JacModSurfaceVel* surfaceVel = getJacModSurfaceVel(getJacModHdr(jh));
		{
			const hkSimdFloat32 rhsFactor = -hkSimdFloat32::getConstant<HK_QUADREAL_1>();
			if (jh->m_flags & 8)
			{
				surfaceVel->m_deltaRhs.set(rhsFactor * linVel0, rhsFactor * linVel1, rhsFactor * angVel, surfaceVel->m_deltaRhs.getComponent<3>());
				jh->m_flags &= ~8;
			}
			else
			{
				hkVector4f dRhs = surfaceVel->m_deltaRhs;
				hkSimdFloat32 dRhs0 = dRhs.getComponent<0>();
				hkSimdFloat32 frictionRhsMultiplier = dRhs.getComponent<1>();
				hkSimdFloat32 dRhs2 = dRhs.getComponent<2>();
				dRhs0.addMul(rhsFactor, linVel0);
				frictionRhsMultiplier.addMul(rhsFactor, linVel1);
				dRhs2.addMul(rhsFactor, angVel);
				dRhs.setComponent<0>(dRhs0);
				dRhs.setComponent<1>(frictionRhsMultiplier);
				dRhs.setComponent<2>(dRhs2);
				dRhs.store<4>((hkFloat32*)&surfaceVel->m_deltaRhs);
			}
		}

		if (cache)
		{
			hkVector4f* jf = (hkVector4f*)((char*)jh + ((jh->m_numPoints + 2) << 5));
			hkSimdFloat32 dRhs0 = jf[0].getComponent<3>();
			hkSimdFloat32 frictionRhsMultiplier;
			frictionRhsMultiplier = jf[3].getComponent<3>();
			hkSimdFloat32 dRhs1;
			hkSimdFloat32 dRhs2;
			dRhs2 = jf[7].getComponent<3>();
			dRhs1.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
			const hkSimdFloat32 rhsFactor = solverInfo.m_frictionRhsFactor * solverInfo.m_deltaTime * dRhs1;
			dRhs0.addMul(rhsFactor, linVel0);
			frictionRhsMultiplier.addMul(rhsFactor, linVel1);
			dRhs2.addMul(rhsFactor, angVel);
			jf[0].setComponent<3>(dRhs0);
			jf[3].setComponent<3>(frictionRhsMultiplier);
			jf[7].setComponent<3>(dRhs2);
		}
	}
}
}   // namespace f4m_1416b2e70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
