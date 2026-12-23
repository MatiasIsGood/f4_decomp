// src/f4staging/f4blk_141e10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141e1e1a0
namespace f4m_141e1e1a0 {
uint64_t FUN_141e1f210(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141e1f180(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1414c1bb0(uint64_t, uint32_t, uint32_t);
uint64_t FUN_141e1f0f0(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142e001d8[];
extern unsigned char DAT_141a725c0[];
extern unsigned char DAT_141a72890[];
extern unsigned char DAT_142e9b1c0[];
extern unsigned char DAT_141e1f788[];

void FUN_141e1e1a0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xa8);
    if (value2 != 0) {
        return;
    }
    FUN_141e1f210((value1 + 0x578), arg1, reinterpret_cast<uintptr_t>(DAT_141a725c0), reinterpret_cast<uintptr_t>(DAT_142e001d8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    FUN_141e1f180((value4 + 0x590), arg1, reinterpret_cast<uintptr_t>(DAT_141a72890), reinterpret_cast<uintptr_t>(DAT_142e001d8));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult3 = FUN_1414c1bb0(value7, 2, value6);
    FUN_141e1f0f0(callResult3, arg1, reinterpret_cast<uintptr_t>(DAT_141e1f788), reinterpret_cast<uintptr_t>(DAT_142e9b1c0));
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = 1;
    return;
}
}   // namespace f4m_141e1e1a0

// @f4 0x141e1e240
namespace f4m_141e1e240 {
uint64_t FUN_1416a5250(uint64_t, uint64_t);
uint64_t FUN_1414c1bb0(uint64_t, uint32_t, uint32_t);

void FUN_141e1e240(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xa8);
    if (value2 == 0) {
        return;
    }
    FUN_1416a5250((value1 + 0x578), arg1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    FUN_1416a5250((value4 + 0x590), arg1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult3 = FUN_1414c1bb0(value7, 2, value6);
    FUN_1416a5250(callResult3, arg1);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = 0;
    return;
}
}   // namespace f4m_141e1e240

// @f4 0x141e1e560
namespace f4m_141e1e560 {
class BSTAlignedHeapArrayAllocatorBase {
public:
    void *pBuffer;
    unsigned iAllocSize;
};
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};
template<class T, class Allocator> class BSTArray : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    const T *begin() const { return empty() ? 0 : static_cast<const T *>(pBuffer); }
    const T *end() const { return empty() ? 0 : static_cast<const T *>(pBuffer) + size; }
};
class hkContactPoint {
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};
class hknpCharacterRigidBody {
public:
    void setLinearVelocity(const hkVector4f &, const hkSimdFloat32 &, hkBool);
};
class bhkCharacterController {
public:
    void HandleBumpedCharacter(bhkCharacterController &, const hkContactPoint &);
};
class bhkCharacterCollisionHandler {
public:
    virtual ~bhkCharacterCollisionHandler();
    virtual void HandleCharacterCollision(bhkCharacterController &, bhkCharacterController &) = 0;
};
extern bhkCharacterCollisionHandler *DAT_145ad2f70;
extern const hkVector4f DAT_143828470, DAT_143828480;

struct hknpManifold {
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const void *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    void *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;

    void init(const hkVector4f &normal, const hkVector4f &position, float distance) {
        hkVector4f *block = reinterpret_cast<hkVector4f *>(this);
        for (int i = sizeof(*this) / sizeof(*block) - 1; i >= 0; --i)
            *block++ = DAT_143828470;
        m_isNewSurface = m_isNewManifold = 1;
        m_shapeKeyA = m_shapeKeyB = ~0u;
        m_invInertiaAndMassFactorA = DAT_143828480;
        m_invInertiaAndMassFactorB = DAT_143828480;
        m_numPoints = 1;
        m_distances[0] = distance;
        m_distances[1] = distance;
        m_distances[2] = distance;
        m_distances[3] = distance;
        m_minimumDistance = distance;
        m_positions[0] = position;
        m_positions[1] = position;
        m_positions[2] = position;
        m_positions[3] = position;
        m_normal = normal;
    }
};
struct hknpBodyId { unsigned value; };
class hknpMaterial;
template <int N> struct hknpMxContactJacobianBase;
class hknpSolverData : public hkBaseObject {
public:
    struct SimpleMaterial {
        float m_friction, m_maxImpulse, m_fractionOfClippedImpulseToApply;
    };
    virtual void clear() = 0;
    virtual void addImmediateContactConstraint(hknpBodyId, hknpBodyId, const hknpManifold &,
        const hknpMaterial *, const hknpMaterial *, const SimpleMaterial &, hknpMxContactJacobianBase<1> **, int *) = 0;
};

class bhkCharRigidBodyManager {
public:
    typedef BSTAlignedHeapArrayAllocator<16>::Allocator Storage;
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody *pCharRb;
        hkVector4f LinearVel;
        float TimeStep;
    };
    struct AddConstraintImmediateCmd {
        hkContactPoint ContactPoint;
        hknpSolverData *pSolverData;
        hknpBodyId BodyId, OtherBodyId;
        float MaterialFriction;
    };
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;
        bhkCharacterController *pMyController, *pOtherController;
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, Storage> SetCharRBLinVelCmdA;
        BSTArray<AddConstraintImmediateCmd, Storage> AddConstraintImmCmdA;
        BSTArray<HandleBumpedCharacterCmd, Storage> HandleBumpedCharacterCmdA;
    };
};
class hknpBSCharacterRigidBody {
    typedef BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,
        bhkCharRigidBodyManager::Storage> CommandArray;
public:
    static void BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA);
};

// src: PC_PDB_2019 0x141e1e560
void hknpBSCharacterRigidBody::BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA) {
    for (const auto &commands : *apDeferredCommandsA) {
        for (const auto &cmd : commands.SetCharRBLinVelCmdA)
            cmd.pCharRb->setLinearVelocity(cmd.LinearVel, hkSimdFloat32::fromFloat(cmd.TimeStep), false);
        for (const auto &cmd : commands.AddConstraintImmCmdA) {
            hknpSolverData::SimpleMaterial material = { cmd.MaterialFriction, 3.40282e38f, 1.0f };
            hknpManifold manifold;
            manifold.init(cmd.ContactPoint.m_separatingNormal, cmd.ContactPoint.m_position,
                cmd.ContactPoint.m_separatingNormal.getComponent<3>().getReal());
            cmd.pSolverData->addImmediateContactConstraint(cmd.BodyId, cmd.OtherBodyId, manifold,
                0, 0, material, 0, 0);
        }
        for (const auto &cmd : commands.HandleBumpedCharacterCmdA) {
            cmd.pMyController->HandleBumpedCharacter(*cmd.pOtherController, cmd.ContactPoint);
            if (DAT_145ad2f70)
                DAT_145ad2f70->HandleCharacterCollision(*cmd.pMyController, *cmd.pOtherController);
        }
    }
}
}   // namespace f4m_141e1e560

// @f4 0x141e1eae0
namespace f4m_141e1eae0 {
extern const float DAT_142c48d60;               // 1.0f, the "unclipped impulse" fraction
extern const unsigned char DAT_142c6b140[];     // the allocator functor's vftable
extern const float DAT_142cbf224;               // the largest usable impulse

// src: PDB 1.10.155
struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155
struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;              // w holds the distance
};

// src: PDB 1.10.155
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155
struct hknpPaddedManifold : hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const void* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    void* m_collisionCache;
    void* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : hknpPaddedManifold
{
};

// src: PDB 1.10.155
struct hknpCharacterRigidBody
{
    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        unsigned char m_contactType;
        unsigned char m_debugWasOtherBodyRemoved;
    };
};

// src: PDB 1.10.155
class hknpSolverData
{
public:
    struct SimpleMaterial
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual void dtr_hkBaseObject();
    virtual void firstVirtualTableFunction();
    virtual void clear();
    virtual void addImmediateContactConstraint(hknpBodyId aBodyId, hknpBodyId aOtherBodyId,
        const hknpManifold* apManifold, const void* apMaterialA, const void* apMaterialB,
        const SimpleMaterial* apSimpleMaterial, void** appJacobian, int* apiNumJacobians);
};

namespace bhkCharRigidBodyManager
{
    // One deferred character contact: the contact point, the solver to hand it to, both bodies and
    // the friction the character sees.  src: PDB 1.10.155
    struct __declspec(align(16)) AddConstraintImmediateCmd
    {
        hkContactPoint ContactPoint;
        hknpSolverData* pSolverData;
        hknpBodyId BodyId;
        hknpBodyId OtherBodyId;
        float MaterialFriction;
    };

    // The command queue of one thread; the allocator is the array's own heap block.
    // src: PDB 1.10.155
    struct AddConstraintImmediateCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct SetCharRBLinVelCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct ThreadLocalCharRBDeferredCmds
    {
        SetCharRBLinVelCmdArray SetCharRBLinVelCmdA;
        AddConstraintImmediateCmdArray AddConstraintImmCmdA;
    };
}

// Only the member this function reads is named; the rest of the character body is opaque here.
// src: PDB 1.10.155
struct hknpBSCharacterRigidBody
{
    unsigned char m_characterRigidBody[0xB0];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

class NiObject
{
public:
    virtual void DeleteThis();
    int m_uiRefCount;
};

class bhkCharacterRigidBody : public NiObject
{
public:
    void AddContactConstraintImmediateMT(const hknpCharacterRigidBody::ContactPointInfo& arContactPoint,
        hknpSolverData* apSolverData, hknpBodyId aBodyId);

    hkRefPtr<hkReferencedObject> spCharRigidObject;
};

// The allocator functor BSTArrayBase::AddUninitialized grows a block through: its vftable and the
// array's own heap allocator.
struct AddConstraintImmediateCmdFunctor
{
    const unsigned char* vftable;
    bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* allocator;

    AddConstraintImmediateCmdFunctor(bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* apAllocator)
        : vftable(DAT_142c6b140), allocator(apAllocator) {}
};

// Deferred path: the character runs inside the physics step, so the command goes into this thread's
// queue and the main thread adds it later.  Otherwise the constraint is added right away.
// src: PC_PDB_2019 0x141e1eae0
void bhkCharacterRigidBody::AddContactConstraintImmediateMT(
    const hknpCharacterRigidBody::ContactPointInfo& arContactPoint, hknpSolverData* apSolverData,
    hknpBodyId aBodyId)
{
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands =
        reinterpret_cast<hknpBSCharacterRigidBody*>(spCharRigidObject.val())->pDeferredCommands;

    if (pDeferredCommands != nullptr)
    {
        bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* pCommands =
            &pDeferredCommands->AddConstraintImmCmdA;

        AddConstraintImmediateCmdFunctor functor(pCommands);

        bhkCharRigidBodyManager::AddConstraintImmediateCmd cmd;
        cmd.ContactPoint = arContactPoint.m_contactPoint;
        cmd.pSolverData = apSolverData;
        cmd.BodyId = aBodyId;
        cmd.OtherBodyId.m_value = arContactPoint.m_otherBodyId.m_value;   // Q14: read out of the contact point up front
        cmd.MaterialFriction = 0.0f;

        uint32_t index = pCommands->AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pCommands->iAllocSize,
            sizeof(bhkCharRigidBodyManager::AddConstraintImmediateCmd));

        if (index != 0xFFFFFFFF)
        {
            bhkCharRigidBodyManager::AddConstraintImmediateCmd* pCmd =
                reinterpret_cast<bhkCharRigidBodyManager::AddConstraintImmediateCmd*>(pCommands->pBuffer) + index;

            if (pCmd != nullptr)
                *pCmd = cmd;
        }
    }
    else
    {
        hknpSolverData::SimpleMaterial material;
        hknpManifold manifold;

        const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(
            arContactPoint.m_contactPoint.m_separatingNormal.m_quad.m128_f32[3]);

        hkVector4f distances;
        distances.setAll(distance);

        hkString::memClear16(&manifold, sizeof(manifold) / sizeof(hkQuadFloat32));

        manifold.m_invInertiaAndMassFactorB = g_vectorfConstants[HK_QUADREAL_1];
        manifold.m_minimumDistance = distance;

        distances.store<4, HK_IO_SIMD_ALIGNED>(manifold.m_distances);
        manifold.m_positions[0] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[1] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[2] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[3] = arContactPoint.m_contactPoint.m_position;
        manifold.m_normal = arContactPoint.m_contactPoint.m_separatingNormal;

        manifold.m_invInertiaAndMassFactorA.setZero();
        manifold.m_isNewSurface = 1;
        manifold.m_isNewManifold = 1;

        material.m_maxImpulse = DAT_142cbf224;
        material.m_fractionOfClippedImpulseToApply = DAT_142c48d60;

        manifold.m_shapeKeyA = 0xFFFFFFFF;
        manifold.m_shapeKeyB = 0xFFFFFFFF;
        manifold.m_numPoints = 1;
        material.m_friction = 0.0f;

        apSolverData->addImmediateContactConstraint(aBodyId, arContactPoint.m_otherBodyId, &manifold,
            nullptr, nullptr, &material, nullptr, nullptr);
    }
}
}   // namespace f4m_141e1eae0

// @f4 0x141e1eca0
namespace f4m_141e1eca0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" unsigned long DAT_146577378;
extern "C" volatile long DAT_14657737c;

extern "C" void FUN_141e1eca0()
{
    unsigned long tid = GetCurrentThreadId();
    if (DAT_146577378 == tid) {
        _InterlockedIncrement(&DAT_14657737c);
        return;
    }
    unsigned int spin = 0;
    long one = 1;
    while (_InterlockedCompareExchange(&DAT_14657737c, one, 0) != 0) {
        unsigned long ms;
        if (spin < 0x2710U) {
            ++spin;
            ms = 0;
        } else {
            ms = 1;
        }
        Sleep(ms);
    }
    DAT_146577378 = tid;
    _mm_mfence();
}
}   // namespace f4m_141e1eca0

// @f4 0x141e1efa0
namespace f4m_141e1efa0 {
class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpCharacterRigidBody;

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* pBuffer;              // 0x00
        uint32_t uiBufferSize;      // 0x08
    };
};

class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd
    {
        hknpCharacterRigidBody* pCharRb;    // 0x00
        hkVector4f LinearVel;               // 0x10
        float TimeStep;                     // 0x20
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);
};

// src: PC_PDB_2019 0x141e1efa0
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = (T*)this->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const bhkCharRigidBodyManager::SetCharRBLinVelCmd&>(uint32_t, uint32_t, const bhkCharRigidBodyManager::SetCharRBLinVelCmd&);
}   // namespace f4m_141e1efa0
