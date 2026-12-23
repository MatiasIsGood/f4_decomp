// src/f4staging/f4blk_141730000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417361c0
namespace f4m_1417361c0 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    static void removeReferences(const hkReferencedObject* const* objects, int numObjects, int pointerStriding);

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void setNull() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbnpRagdollInterface : public hkReferencedObject {
public:
    virtual ~hkbnpRagdollInterface();

    hkRefPtr<hkReferencedObject> m_world;
    hkRefPtr<hkReferencedObject> m_ragdoll;
    hkPodArray<const hkReferencedObject*> m_bodies;
    hkObjArray<hkRefPtr<hkReferencedObject> > m_constraints;
    hkPodArray<int32_t> m_bodyIds;
};

// src: PC_PDB_2019 0x1417361c0
hkbnpRagdollInterface::~hkbnpRagdollInterface() {
    m_ragdoll.setNull();
    hkReferencedObject::removeReferences(m_bodies.m_data, m_bodies.m_size, static_cast<int>(sizeof(hkReferencedObject*)));
}
}   // namespace f4m_1417361c0

// @f4 0x141736400
#pragma push_macro("g_vectorfConstants")
namespace f4m_141736400 {
#define g_vectorfConstants DAT_143828450
class hknpPhysicsSystemData : public hkReferencedObject {};
class hknpRagdollData : public hknpPhysicsSystemData {};
class hknpWorld {
public:
    enum AdditionMode : int;
    enum AdditionFlagsEnum : int;
};
class hknpPhysicsSystem : public hkReferencedObject {
public:
    enum Flags : int;
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    char m_bodyIdsAndConstraints[32];
};
class hknpRagdoll : public hknpPhysicsSystem {
    void* m_skeleton;
    hkArray<int> m_boneToBodyMap;
public:
    hknpRagdoll(const hknpRagdollData*, hknpWorld*, const hkTransformf&,
                hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, Flags);
};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbnpRagdollInterface : public hkbRagdollInterface {
    hkRefPtr<hkReferencedObject> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;
    char m_disabledRigidBodies[24];
    hkBool m_addedToWorld;
protected:
    hkbnpRagdollInterface();
    void cacheRigidBodyHandles();
public:
    virtual hkbRagdollInterface* clone() const;
};
extern const hkTransformf DAT_143828620;
// src: PC_PDB_2019 0x141736400
hkbRagdollInterface* hkbnpRagdollInterface::clone() const {
    hkbnpRagdollInterface* result = new hkbnpRagdollInterface();
    result->m_physicsInterface = m_physicsInterface;
    result->m_ragdoll.setAndDontIncrementRefCount(new hknpRagdoll(
        static_cast<const hknpRagdollData*>(m_ragdoll->m_data.val()), m_ragdoll->m_world.val(), DAT_143828620,
        hknpWorld::AdditionMode(0), 0, hknpPhysicsSystem::Flags(5)));
    result->m_scaledObjects = m_scaledObjects;
    for (int i = 0; i < m_scaledObjects.getSize(); ++i)
        result->m_scaledObjects[i]->addReference();
    result->cacheRigidBodyHandles();
    return result;
}
}   // namespace f4m_141736400
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141736aa0
namespace f4m_141736aa0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

struct hkBool
{
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename ID>
class hkFreeListArray
{
public:
    int getCapacity() const { return m_elements.getSize(); }
    T& operator[](ID id) { return m_elements.m_data[id.value()]; }
    const T& operator[](ID id) const { return m_elements.m_data[id.value()]; }

    hkArray<T, hkContainerHeapAllocator> m_elements;
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }
    bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    int value() const { return (int)m_serialAndIndex; }
};

struct hknpMotionId
{
    hkUint32 m_value;
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    char m_data[8];
};

struct hknpReadScope
{
    hknpReadScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    ~hknpReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1 << 0, IS_DYNAMIC = 1 << 1, IS_KEYFRAMED = 1 << 2 };

    bool isStaticOrKeyframed() const { return (m_flags & (IS_STATIC | IS_KEYFRAMED)) != 0; }

    char m_pad0[0x40];
    hkUint32 m_flags;
    char m_pad44[0x24];
    hknpMotionId m_motionId;
    char m_pad6c[0x24];
};

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    char m_pad8[0x30];
};

class hknpWorld
{
public:
    void disableConstraint(hknpConstraintId constraintId);
    void enableConstraint(hknpConstraintId constraintId, hknpActivationMode::Enum activationMode);

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadScope rs(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }
    const hknpConstraint& getConstraint(hknpConstraintId constraintId) const
    {
        hknpReadScope rs(m_threadSafetyCheck);
        { hknpReadScope rs2(m_threadSafetyCheck); }
        return m_constraints[constraintId];
    }
    bool isConstraintAdded(hknpConstraintId constraintId) const
    {
        return constraintId.isValid() && constraintId.value() < (hkUint32)m_constraints.getCapacity() &&
               m_constraints[constraintId].m_bodyIdA.m_serialAndIndex != 0x7fffffff;
    }

    char m_pad0[0x20];
    hknpBody* m_bodies;
    char m_pad28[0x100];
    hkFreeListArray<hknpConstraint, hknpConstraintId> m_constraints;
    char m_pad138[0x558];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkUint32 m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }
    T* val() const { return m_pntr; }
    T* m_pntr;
};

class hknpRagdoll : public hkReferencedObject
{
public:
    char m_pad10[0x20];
    hkArray<hknpConstraintId, hkContainerHeapAllocator> m_constraintIds;
};

class hkbnpPhysicsInterface : public hkReferencedObject
{
public:
    char m_pad10[0x8];
    hknpWorld* m_world;
    hknpWorld* getWorld() const { return m_world; }
};

class hkBitField
{
public:
    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    hkUint32 m_memSizeAndRefCount;
};

// src: PC_PDB_2019 0x141736aa0
class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual void updateConstraints();
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;

    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    hkBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

void hkbnpRagdollInterface::updateConstraints()
{
    hknpRagdoll* ragdoll = m_ragdoll.val();
    hknpWorld* world = m_physicsInterface->getWorld();

    for (int i = 0; i < ragdoll->m_constraintIds.getSize(); i++)
    {
        const hknpConstraint& constraint = world->getConstraint(ragdoll->m_constraintIds[i]);

        if (world->getBody(constraint.m_bodyIdA).isStaticOrKeyframed() &&
            world->getBody(constraint.m_bodyIdB).isStaticOrKeyframed())
        {
            if (world->isConstraintAdded(ragdoll->m_constraintIds[i]))
            {
                world->disableConstraint(ragdoll->m_constraintIds[i]);
            }
        }
        else if (world->isConstraintAdded(ragdoll->m_constraintIds[i]) &&
                 !isRigidBodyDisabled(constraint.m_bodyIdA) && !isRigidBodyDisabled(constraint.m_bodyIdB))
        {
            const hknpBody& bodyB = world->getBody(constraint.m_bodyIdB);
            const hknpBody& bodyA = world->getBody(constraint.m_bodyIdA);
            if (bodyA.m_motionId.m_value != bodyB.m_motionId.m_value)
            {
                world->enableConstraint(ragdoll->m_constraintIds[i], hknpActivationMode::ACTIVATE);
            }
        }
    }
}
}   // namespace f4m_141736aa0
