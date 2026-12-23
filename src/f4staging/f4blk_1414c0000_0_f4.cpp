// src/f4staging/f4blk_1414c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414c0390
namespace f4m_1414c0390 {
// Havok 2014.1 types, as far as this function needs them.  src: reasoned layouts (offsets from the game's code)

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// Holds write access to a physics world for its scope.  src: reasoned (the write counterpart of the verified
// hknpReadAccessScope in calcAerodynamics 0x141f957f0; with acquire/release written by hand the access pointer is not
// given the game's rbx and every other register moves)
class hknpWriteAccessScope
{
public:
    explicit hknpWriteAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireWriteAccess(); }
    ~hknpWriteAccessScope() { rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_POINTTOPATH = 3   // src: reasoned name (the type hknp does not support)
    };

    virtual int getType() const;   // slot 4 (+0x20)
};

class hknpConstraintCinfo
{
public:
    hkpConstraintData* m_constraintData;   // 0x00
    hknpBodyId m_bodyA;                    // 0x08
    hknpBodyId m_bodyB;                    // 0x0c
};

class hknpConstraint
{
public:
    enum FlagsEnum
    {
        IS_DISABLED = 4   // src: reasoned name
    };

    void init(const hknpConstraintCinfo& cinfo, hknpConstraintId id);

    hkUint8 m_pad00[0x16];
    hkUint8 m_flags;            // 0x16
    hkUint8 m_pad17[0x38 - 0x17];
};

class hknpConstraintManager
{
public:
    hknpConstraintId allocateConstraint();
    int freeDestroyedConstraintIds();

    void* m_unk00;                          // 0x00
    hkArray<hknpConstraint> m_constraints;  // 0x08
    hkUint32 m_unk18;                       // 0x18
    hknpConstraintId m_firstFreeConstraintId;   // 0x1c  src: reasoned name
};

class hknpWorld;

template <class P0, class P1>
class hkSignal2
{
public:
    void fire(P0 p0, P1 p1);

    void* m_slots;
    void* m_unk08;
};

template <class P0, class P1, class P2>
class hkSignal3
{
public:
    void fire(P0 p0, P1 p1, P2 p2);

    void* m_slots;
    void* m_unk08;
};

struct hknpActivationMode
{
    enum Enum
    {
        ACTIVATE = 0   // src: reasoned name
    };
};

class hknpWorld
{
public:
    hknpConstraintId createConstraint(const hknpConstraintCinfo& constraintCinfo);

    hkUint8 m_pad000[0x120];
    hknpConstraintManager m_constraintManager;                                      // 0x120
    hkUint8 m_pad140[0x540 - 0x140];
    hkSignal2<hknpWorld*, hknpConstraintManager*> m_constraintBufferFullSignal;      // 0x540
    hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId> m_constraintAddedSignal;   // 0x550
    hkSignal2<hknpWorld*, hknpConstraintId> m_constraintEnabledSignal;              // 0x560
    hkUint8 m_pad570[0x690 - 0x570];
    hknpThreadSafetyCheck m_threadSafetyCheck;                                      // 0x690
};

class hknpWorldEx : public hknpWorld
{
public:
    void handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum mode);
};

// src: PC_PDB_2019 0x1414c0390
hknpConstraintId hknpWorld::createConstraint(const hknpConstraintCinfo& constraintCinfo)
{
    hknpWriteAccessScope writeAccess(m_threadSafetyCheck);
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();

    if (!m_constraintManager.m_firstFreeConstraintId.isValid() && !m_constraintManager.freeDestroyedConstraintIds())
    {
        m_constraintBufferFullSignal.fire(this, &m_constraintManager);
        m_constraintManager.freeDestroyedConstraintIds();
    }

    hknpConstraintId constraintId = m_constraintManager.allocateConstraint();
    // Q14: the id indexes the buffer unsigned (zero-extended); hkArray::operator[](int) would sign-extend it
    hknpConstraint* constraint = m_constraintManager.m_constraints.begin() + constraintId.value();
    constraint->init(constraintCinfo, constraintId);
    m_constraintAddedSignal.fire(this, &constraintCinfo, constraintId);

    if (!(constraint->m_flags & hknpConstraint::IS_DISABLED))
    {
        if (constraintCinfo.m_constraintData->getType() == hkpConstraintData::CONSTRAINT_TYPE_POINTTOPATH)
        {
            // Q14: the warning in its own block, as Havok's warning macros expand: the stream is destroyed before the
            // flag is set, so this branch and the next end in the same flag store, which the compiler shares
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, 512);
                ostr << "Unsupported constraint type. Disabling the constraint.";
                FUN_1416ddfb0(0xa32e5834, assertBuf, "Dynamics\\World\\hknpWorld.cpp", 1215);
            }
            constraint->m_flags |= hknpConstraint::IS_DISABLED;
        }
        else if (constraintCinfo.m_bodyA == constraintCinfo.m_bodyB)
        {
            constraint->m_flags |= hknpConstraint::IS_DISABLED;
        }
        else
        {
            static_cast<hknpWorldEx*>(this)->handleConstraintActivationMode(constraint, hknpActivationMode::ACTIVATE);
            m_constraintEnabledSignal.fire(this, constraintId);
        }
    }

    return constraintId;
}
}   // namespace f4m_1414c0390

// @f4 0x1414c0520
namespace f4m_1414c0520 {
struct hknpBodyId
{
    int m_value;
};

struct hknpConstraintIdDiscriminant
{
};

template <typename T, T INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    T m_value;
};

typedef hkHandle<unsigned int, 0x7fffffffu, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    ~hknpConstraint();

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    unsigned char m_padding08_16[0x16 - 0x08];
    unsigned char m_flags;
    unsigned char m_padding17_38[0x38 - 0x17];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpWorld;

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    unsigned int m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

void FUN_1414cf4a0(hknpConstraint* constraint, unsigned int flags);

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    unsigned char m_mid[0x120 - 0x10];
    hknpConstraintManager m_constraintManager;
    unsigned char m_mid2[0x558 - 0x150];
    hkSignal2<hknpWorld*, hknpConstraintId> m_constraintRemovedSignal;
    unsigned char m_mid3[0x568 - 0x558 - sizeof(hkSignal2<hknpWorld*, hknpConstraintId>)];
    hkSignal2<hknpWorld*, hknpConstraintId> m_constraintDestroyedSignal;
    unsigned char m_mid4[0x690 - 0x568 - sizeof(hkSignal2<hknpWorld*, hknpConstraintId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void destroyConstraints(const hknpConstraintId* constraintIds, int numIds);
};

// src: PC_PDB_2019 0x1414c0520
void hknpWorld::destroyConstraints(const hknpConstraintId* constraintIds, int numIds)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    for (int i = 0; i < numIds; ++i)
    {
        hknpConstraintId constraintId = constraintIds[i];
        if ((~(m_constraintManager.m_constraintBuffer[constraintId.m_value].m_flags >> 2)) & 1)
            m_constraintDestroyedSignal.fire(this, constraintId);
        m_constraintRemovedSignal.fire(this, constraintId);
        hknpConstraint* constraint = &m_constraintManager.m_constraintBuffer[constraintId.m_value];
        FUN_1414cf4a0(constraint, 0);
        constraint->m_bodyIdA.m_value = 0x7fffffff;
        hknpConstraintId* firstDestroyed = &m_constraintManager.m_firstDestroyedConstraintId;
        constraint->m_bodyIdB.m_value = firstDestroyed->m_value;
        *firstDestroyed = constraintId;
        ++m_constraintManager.m_numDestroyedConstraints;
        --m_constraintManager.m_numAllocatedConstraints;
    }
}
}   // namespace f4m_1414c0520

// @f4 0x1414c08d0
namespace f4m_1414c08d0 {
// src: PC_PDB_2019 0x1414c08d0  hknpWorld::activateBody (Havok 2014.1, hknpWorld.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpBody
{
public:
    hkUint8 m_pad0[0x6c];
    hkUint32 m_deactivatedIslandIndex;
    hkUint8 m_pad1[0x90 - 0x70];
};

class hknpDeactivationManager
{
public:
    void markBodyForActivation(hknpBodyId bodyId);
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteScope
{
    __forceinline hknpWriteScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    hkUint8 m_pad0[0x10];
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }
    hknpBody* m_bodies;
};

class hknpWorld
{
public:
    void activateBody(hknpBodyId bodyId);

    __forceinline bool isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return true;
    }

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.getBody(bodyId);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x4a0 - 0x10 - sizeof(hknpBodyManager)];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_pad2[0x690 - 0x4a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::activateBody(hknpBodyId bodyId)
{
    hknpWriteScope scope(m_threadSafetyCheck);
    isBodyValid(bodyId);
    const hknpBody& body = getBody(bodyId);
    if (body.m_deactivatedIslandIndex + 1 != 0)
    {
        m_deactivationManager->markBodyForActivation(bodyId);
    }
}
}   // namespace f4m_1414c08d0

// @f4 0x1414c0960
namespace f4m_1414c0960 {
// src: PC_PDB_2019 0x1414c0960
// void hknpWorld::activateBodiesInAabb(const hkAabb& aabb) (Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp):
// converts the AABB into the world's 16-bit integer space and activates the bodies overlapping it.

// hkIntVector::setConvertF32toS32's 2^31 constant ("two31").
extern const hkQuadFloat32 DAT_142c67d70;

// The upper bound of the 16-bit integer space (32767.0f in every lane).
extern const hkQuadFloat32 DAT_142dc0030;

// src: Havok SDK (hkAabb16, reduced)
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[3];   // 00
    hkUint16 m_key;      // 06
    hkUint16 m_max[3];   // 08
    hkUint16 m_key1;     // 0e
};

// src: Havok SDK (hkIntSpaceUtil)
class hkIntSpaceUtil
{
public:
    __forceinline void convertAabb(const hkAabb& aabb, hkAabb16& aabbOut) const
    {
        const hkQuadFloat32 zero = _mm_setzero_ps();
        const hkQuadFloat32 maxVal = DAT_142dc0030;

        hkQuadFloat32 mi = _mm_mul_ps(_mm_add_ps(m_bitOffsetLow.m_quad, aabb.m_min.m_quad), m_bitScale.m_quad);
        hkQuadFloat32 ma = _mm_mul_ps(_mm_add_ps(m_bitOffsetHigh.m_quad, aabb.m_max.m_quad), m_bitScale.m_quad);
        mi = _mm_min_ps(maxVal, _mm_max_ps(zero, mi));
        ma = _mm_min_ps(maxVal, _mm_max_ps(zero, ma));

        __m128i imi = _mm_xor_si128(_mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, mi)), _mm_cvttps_epi32(mi));
        __m128i ima = _mm_xor_si128(_mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, ma)), _mm_cvttps_epi32(ma));
        imi = _mm_srai_epi32(_mm_slli_epi32(imi, 16), 16);
        ima = _mm_srai_epi32(_mm_slli_epi32(ima, 16), 16);
        _mm_store_si128((__m128i*)&aabbOut, _mm_packs_epi32(imi, ima));
    }

    hkVector4f m_bitOffsetLow;    // 00
    hkVector4f m_bitOffsetHigh;   // 10
    hkVector4f m_bitScale;        // 20
    hkVector4f m_bitScaleInv;     // 30
    hkAabb m_aabb;                // 40
};

// src: Havok SDK (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: Havok SDK (hknpWorld, reduced)
class hknpWorld : public hkReferencedObject
{
public:
    void activateBodiesInAabb(const hkAabb& aabb);
    void activateBodiesInAabb(const hkAabb16& aabb);

    char pad010[0x180 - 0x10];
    hkIntSpaceUtil m_intSpaceUtil;                // 180
    char pad1e0[0x690 - 0x1e0];
    hknpThreadSafetyCheck m_threadSafetyCheck;    // 690
};

// Holds write access to a world for a scope.  src: reasoned name (Havok's HKNP write-access check)
struct hknpWriteAccessScope
{
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

void hknpWorld::activateBodiesInAabb(const hkAabb& aabb)
{
    hknpWriteAccessScope scope(m_threadSafetyCheck);
    {
        hkAabb16 aabb16;
        m_intSpaceUtil.convertAabb(aabb, aabb16);
        activateBodiesInAabb(aabb16);
    }
}
}   // namespace f4m_1414c0960

// @f4 0x1414c0a30
namespace f4m_1414c0a30 {
extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct __declspec(align(16)) hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hknpBodyId
{
    int m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct hknpCollisionFilter;

struct hknpBody
{
    char m_pad0[0x40];
    unsigned int m_flags;
    char m_pad1[0x34];
    unsigned short m_indexIntoActiveListOrDeactivatedIslandId;
    char m_pad2[0x16];
};

struct hknpBodyList
{
    hknpBody* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyManager
{
    char m_pad0[0x10];
    hknpBodyList m_bodies;
    char m_pad1[0xA8];
};

struct hknpBodyIdList
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;
    hknpBodyId m_storage[512];

    hknpBodyIdList()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000 | 512;
    }

    ~hknpBodyIdList() { clearAndDeallocate(); }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & (int)0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hknpBroadPhase
{
public:
    struct AabbQuery
    {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter* m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody* m_bodies;
    };

    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void queryAabb(const AabbQuery& query, hknpBodyIdList& bodyIds);
};

class hknpDeactivationManager;

struct hknpThreadSafetyCheck
{
    char m_pad0[0x40];
};

void FUN_1414b2500(hknpThreadSafetyCheck* check);
void FUN_1414b2640(hknpThreadSafetyCheck* check);
void FUN_1414b2700(hknpThreadSafetyCheck* check);
void FUN_1414b28c0(hknpThreadSafetyCheck* check);
void FUN_141755af0(hknpDeactivationManager* manager, hknpBodyId bodyId);

struct WriteScope
{
    hknpThreadSafetyCheck* m_check;
    WriteScope(hknpThreadSafetyCheck* c) : m_check(c) { FUN_1414b2700(m_check); }
    ~WriteScope() { FUN_1414b28c0(m_check); }
};

struct ReadScope
{
    hknpThreadSafetyCheck* m_check;
    ReadScope(hknpThreadSafetyCheck* c) : m_check(c) { FUN_1414b2500(m_check); }
    ~ReadScope() { FUN_1414b2640(m_check); }
};

class hknpWorld
{
public:
    void activateBodiesInAabb(const hkAabb16& aabb);
    void checkReadOnly() const { ReadScope readScope(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck)); }
    hknpBroadPhase* getBroadPhase() const { checkReadOnly(); return m_broadPhase; }
    const hknpBody& getBody(hknpBodyId id) const { return m_bodyManager.m_bodies.m_data[id.m_value]; }

private:
    char m_padBase[0x10];
    hknpBodyManager m_bodyManager;
    char m_pad1[0xA0];
    hknpBroadPhase* m_broadPhase;
    char m_pad2[0x320];
    hknpDeactivationManager* m_deactivationManager;
    char m_pad3[0x1E8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c0a30
void hknpWorld::activateBodiesInAabb(const hkAabb16& aabb)
{
    WriteScope scope(&m_threadSafetyCheck);
    hknpBroadPhase* broadPhase = getBroadPhase();
    hknpBroadPhase::AabbQuery query;
    hknpBodyIdList bodyIds;
    query.m_aabb16 = aabb;
    query.m_filterData.m_collisionFilterInfo = 0;
    query.m_filterData.m_userData = 0;
    query.m_collisionFilter = 0;
    query.m_bodies = m_bodyManager.m_bodies.m_data;
    query.m_filterData.m_materialId.m_value = 0xFFFF;
    broadPhase->queryAabb(query, bodyIds);
    for (int i = 0; i < bodyIds.m_size; ++i)
    {
        hknpBodyId bodyId = bodyIds.m_data[i];
        const hknpBody* body = &getBody(bodyId);
        if (0 == (body->m_flags & 9) && body->m_indexIntoActiveListOrDeactivatedIslandId != 0xFFFF)
        {
            FUN_141755af0(m_deactivationManager, bodyId);
        }
    }
}
}   // namespace f4m_1414c0a30

// @f4 0x1414c0bb0
namespace f4m_1414c0bb0 {
struct __declspec(align(16)) Aabb16_1414c0bb0 {
    uint16_t min[3];
    uint16_t key;
    uint16_t max[3];
    uint16_t key1;
};

class Allocator;
extern Allocator DAT_14382a4d0;

struct HeapAllocator_1414c0bb0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* p, int numBytes) throw();   // frees a buffer
};

struct BodyIdArray_1414c0bb0 {
    BodyIdArray_1414c0bb0() : data(storage), size(0), capacityAndFlags(0x80000200) {}
    ~BodyIdArray_1414c0bb0()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            reinterpret_cast<HeapAllocator_1414c0bb0*>(&DAT_14382a4d0)->unk20(data,(capacityAndFlags & 0x3fffffff) * 4);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
    uint32_t* data;
    int32_t size;
    int32_t capacityAndFlags;
    uint32_t storage[512];
};

struct Query_1414c0bb0 {
    Query_1414c0bb0()
    {
        filterInfo = 0;
        materialId = 0xffff;
        userData = 0;
        filter = 0;
        bodies = 0;
    }
    Aabb16_1414c0bb0 aabb;
    void* filter;
    uint16_t materialId;
    uint32_t filterInfo;
    uint64_t userData;
    void* bodies;
};

struct BroadPhase_1414c0bb0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(const Query_1414c0bb0& query, BodyIdArray_1414c0bb0& bodyIds) throw();   // box query
};

struct ModifierManager_1414c0bb0 {
    char pad00[0x5e8];
    void* filter;
};

struct ThreadCheck_1414c0bb0 {
    void FUN_1414b2500() throw();
    void FUN_1414b2640() throw();
    void FUN_1414b2700() throw();
    void FUN_1414b28c0() throw();
    char state[0x10];
};

struct ReadAccess_1414c0bb0 {
    ReadAccess_1414c0bb0(ThreadCheck_1414c0bb0& c) : check(c) { check.FUN_1414b2500(); }
    ~ReadAccess_1414c0bb0() { check.FUN_1414b2640(); }
    ThreadCheck_1414c0bb0& check;
};

struct WriteAccess_1414c0bb0 {
    WriteAccess_1414c0bb0(ThreadCheck_1414c0bb0& c) : check(c) { check.FUN_1414b2700(); }
    ~WriteAccess_1414c0bb0() { check.FUN_1414b28c0(); }
    ThreadCheck_1414c0bb0& check;
};

struct World_1414c0bb0 {
    void* getFilter()
    {
        ReadAccess_1414c0bb0 access(threadSafetyCheck);
        return modifierManager->filter;
    }
    char pad00[0x20];
    void* bodies;
    char pad28[0x128];
    ModifierManager_1414c0bb0* modifierManager;
    char pad158[0x20];
    BroadPhase_1414c0bb0* broadPhase;
    char pad180[0x510];
    ThreadCheck_1414c0bb0 threadSafetyCheck;
};

void FUN_1414c0d00(World_1414c0bb0*, const BodyIdArray_1414c0bb0&, uint8_t) throw();

// Activates the bodies whose bounds overlap the box, for the given filter value and layer.
void FUN_1414c0bb0(World_1414c0bb0* world, const Aabb16_1414c0bb0& aabb, uint32_t collisionFilterInfo, uint8_t broadphaseLayer)
{
    WriteAccess_1414c0bb0 writeAccess(world->threadSafetyCheck);
    { ReadAccess_1414c0bb0 readAccess(world->threadSafetyCheck); }
    BodyIdArray_1414c0bb0 bodyIds;
    Query_1414c0bb0 query;
    query.aabb = aabb;
    void* filter = world->getFilter();
    query.bodies = world->bodies;
    query.filter = filter;
    query.filterInfo = collisionFilterInfo;
    world->broadPhase->unk50(query, bodyIds);
    FUN_1414c0d00(world, bodyIds, broadphaseLayer);
}
}   // namespace f4m_1414c0bb0

// @f4 0x1414c0d00
namespace f4m_1414c0d00 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags() : hkFlags<void, int>(0) {}
    hknpCollisionFlags(int s) : hkFlags<void, int>(s) {}

    hknpCollisionFlags operator&(const hknpCollisionFlags& other) const
    {
        return hknpCollisionFlags(get() & other.get());
    }
};

class hknpBody
{
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 8 };

    hkUint8 m_pad0[0x40];
    hknpCollisionFlags m_flags;
    hkUint8 m_pad44[0x78 - 0x44];
    hkUint16 m_motionId;
    hkUint8 m_pad7a[0x90 - 0x7a];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <bool WriteAccess>
    class Accessor
    {
    public:
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (WriteAccess)
                m_owner.acquireWriteAccess();
            else
                m_owner.acquireReadAccess();
        }
        ~Accessor()
        {
            if (WriteAccess)
                m_owner.releaseWriteAccess();
            else
                m_owner.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_owner;
    };
};

class hknpDeactivationManager
{
public:
    void markBodyForActivation(hknpBodyId bodyId);
};

namespace hknpBSBroadPhaseConfigUtil
{
    hkUint8 getBroadphaseLayer(const hknpBody& body);
    bool isCollisionEnabled(int layerA, int layerB);
}

class hknpWorld
{
public:
    void activateBodies(const hkArrayBase<hknpBodyId>& bodyIds, hkUint8 broadphaseLayer);

    hkUint8 m_pad0[0x20];
    hknpBody* m_bodies;
    hkUint8 m_pad28[0x4a0 - 0x28];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_pad4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c0d00
void hknpWorld::activateBodies(const hkArrayBase<hknpBodyId>& bodyIds, hkUint8 broadphaseLayer)
{
    hknpThreadSafetyCheck::Accessor<true> accessor(m_threadSafetyCheck);
    for (int i = 0; i < bodyIds.getSize(); i++)
    {
        const hknpBodyId bodyId = bodyIds[i];
        const hknpBody& body = m_bodies[int(bodyId.value())];
        if ((body.m_flags & hknpCollisionFlags(hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED)) == hknpCollisionFlags(0) && body.m_motionId != 0xffff &&
            hknpBSBroadPhaseConfigUtil::isCollisionEnabled(broadphaseLayer, hknpBSBroadPhaseConfigUtil::getBroadphaseLayer(body)))
        {
            m_deactivationManager->markBodyForActivation(bodyId);
        }
    }
}
}   // namespace f4m_1414c0d00

// @f4 0x1414c0eb0
namespace f4m_1414c0eb0 {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpDeactivationManager
{
public:
    void addBodyLink(hknpBodyId bodyIdA, hknpBodyId bodyIdB);
};

struct hknpReadAccessGuard_1414c0eb0
{
    hknpReadAccessGuard_1414c0eb0(hknpThreadSafetyCheck& check) throw() : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessGuard_1414c0eb0() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpWriteAccessGuard_1414c0eb0
{
    hknpWriteAccessGuard_1414c0eb0(hknpThreadSafetyCheck& check) throw() : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccessGuard_1414c0eb0() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    void linkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB);

    bool isDeactivationEnabled() const
    {
        hknpReadAccessGuard_1414c0eb0 guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_deactivationEnabled;
    }

    char pad000[0x498];
    bool m_deactivationEnabled;                         // 0x498
    char pad499[7];
    hknpDeactivationManager* m_deactivationManager;     // 0x4a0
    char pad4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;          // 0x690
};

// src: PC_PDB_2019 0x1414c0eb0
void hknpWorld::linkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    hknpWriteAccessGuard_1414c0eb0 guard(m_threadSafetyCheck);
    isDeactivationEnabled();    // assert remnant: only the read-access check survives
    m_deactivationManager->addBodyLink(bodyIdA, bodyIdB);
}
}   // namespace f4m_1414c0eb0

// @f4 0x1414c0f20
namespace f4m_1414c0f20 {
struct hknpBodyId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpDeactivationManager
{
public:
    void removeBodyLink(hknpBodyId bodyIdA, hknpBodyId bodyIdB);
};

class hknpWorld
{
public:
    unsigned char m_padding00_4a0[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
    unsigned char m_padding4a8_690[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void unlinkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB);
};

// src: PC_PDB_2019 0x1414c0f20
void hknpWorld::unlinkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    m_deactivationManager->removeBodyLink(bodyIdA, bodyIdB);
}
}   // namespace f4m_1414c0f20
