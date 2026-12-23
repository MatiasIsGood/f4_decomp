// src/f4staging/f4blk_141e10000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141e1e2b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141e1e2b0 {
#define BSTARRAY_SPECIAL_MEMBERS


// The engine's 16-byte aligned array block.  src: RTTI (vtable of the nested functor)
template <unsigned int ALIGN>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize) const;
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) const;
        void Deallocate() const;

        BSTAlignedHeapArrayAllocator* pAllocator;
    };

    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Add(T aItem)
    {
        const uint32_t index = AddUninitialized(typename Allocator::AllocatorFunctor(this), this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + index) T(aItem);
    }
};

struct hknpBodyId
{
    hkUint32 m_value;
};

class hknpSolverData;
class hknpWorld;
class hknpCharacterRigidBody;

class hknpMaterial
{
public:
    hknpMaterial();

    hkStringPtr m_name;                     // +0x00
    hkUint32 m_isExclusive;                 // +0x08
    hkInt32 m_flags;                        // +0x0c
    hkUint8 m_triggerType;                  // +0x10
    hkUint8 m_triggerManifoldTolerance;     // +0x11
    hkHalf m_dynamicFriction;               // +0x12
    hkHalf m_staticFriction;                // +0x14
    char m_pad16[0x50 - 0x16];
};

class hknpCharacterRigidBody
{
public:
    struct ContactPointInfo
    {
        hkVector4f m_position;              // +0x00
        hkVector4f m_separatingNormal;      // +0x10
        hknpBodyId m_bodyId;                // +0x20
        hkUint32 m_shapeKey;                // +0x24
        hkUint32 m_materialId;              // +0x28
        hkUint32 m_userData;                // +0x2c
        hkUint8 m_contactType;              // +0x30
        hkUint8 m_isNew;                    // +0x31
    };

    class Listener
    {
    public:
        virtual ~Listener();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual hkBool32 contactPointAddedCallback(const hknpCharacterRigidBody* characterRB, const ContactPointInfo& cpi);
    };

    char m_pad0[0x10];
    hknpBodyId m_bodyId;                    // +0x10
    char m_pad14[0x28 - 0x14];
    Listener* m_listener;                   // +0x28
    char m_pad30[0x68 - 0x30];
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_contactPointInfo;  // +0x68
    char m_pad78[0x80 - 0x78];
};

namespace bhkCharRigidBodyManager
{
    struct DeferredContact
    {
        DeferredContact(const hknpCharacterRigidBody::ContactPointInfo& arInfo, hknpSolverData* apSolverData,
            hknpBodyId aCharacterId, float afFriction)
        {
            CharacterId = aCharacterId;
            OtherId = arInfo.m_bodyId;
            Position = arInfo.m_position;
            Normal = arInfo.m_separatingNormal;
            pSolverData = apSolverData;
            fFriction = afFriction;
        }

        DeferredContact(const hknpCharacterRigidBody::ContactPointInfo& arInfo, hknpSolverData* apSolverData,
            hknpBodyId aCharacterId)
        {
            CharacterId = aCharacterId;
            OtherId = arInfo.m_bodyId;
            Position = arInfo.m_position;
            Normal = arInfo.m_separatingNormal;
            pSolverData = apSolverData;
            fFriction = arInfo.m_contactType == 1 ? 0.0f : 1.0f;
        }

        hkVector4f Position;                // +0x00
        hkVector4f Normal;                  // +0x10
        hknpSolverData* pSolverData;        // +0x20
        hknpBodyId CharacterId;             // +0x28
        hknpBodyId OtherId;                 // +0x2c
        float fFriction;                    // +0x30
    };

    struct ThreadLocalCharRBDeferredCmds
    {
        char pad0[0x18];
        BSTArray<DeferredContact, BSTAlignedHeapArrayAllocator<16> > Contacts;  // +0x18
    };
}

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    void BetweenPhysicsCollideAndSolve(hknpWorld*, hknpSolverData* apCollideOut,
        hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& arNewContacts);

    __forceinline void QueueContact(const ContactPointInfo& arInfo, hknpSolverData* apCollideOut, float afFriction)
    {
        pDeferredCommands->Contacts.Add(bhkCharRigidBodyManager::DeferredContact(arInfo, apCollideOut, m_bodyId, afFriction));
    }

    __forceinline void QueueContact(const ContactPointInfo& arInfo, hknpSolverData* apCollideOut)
    {
        pDeferredCommands->Contacts.Add(bhkCharRigidBodyManager::DeferredContact(arInfo, apCollideOut, m_bodyId));
    }

    hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;        // +0x80
    hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;  // +0x90
    void* m_userData;                                                          // +0xa0
    bool m_subscribedToWorld;                                                  // +0xa8
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands; // +0xb0
};

// src: PC_PDB_2019 0x141e1e2b0
void hknpBSCharacterRigidBody::BetweenPhysicsCollideAndSolve(hknpWorld*, hknpSolverData* apCollideOut,
    hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& arNewContacts)
{
    hknpMaterial blockingMaterial;
    blockingMaterial.m_dynamicFriction.setZero();
    blockingMaterial.m_staticFriction.setZero();

    for (int i = 0; i < m_contactPointInfo.getSize(); ++i)
    {
        const ContactPointInfo& info = m_contactPointInfo[i];
        if (info.m_contactType == 1)
            QueueContact(info, apCollideOut, 0.0f);
    }

    if (arNewContacts.getSize() > 0)
    for (int i = 0; i < arNewContacts.getSize(); ++i)
    {
        const ContactPointInfo& info = arNewContacts[i];
        if (m_listener && !m_listener->contactPointAddedCallback(this, info))
            continue;
        m_contactPointInfo.pushBack(info);
        QueueContact(info, apCollideOut);
    }
}
}   // namespace f4m_141e1e2b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
