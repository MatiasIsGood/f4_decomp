// src/f4staging/f4blk_140f90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140f9c370
namespace f4m_140f9c370 {
// Reasoned: whether two ids differ in their high 16 bits (the owner is not used).
struct FUN_140f9c370_Owner
{
    bool FUN_140f9c370(uint32_t a, uint32_t b) const;
};

bool FUN_140f9c370_Owner::FUN_140f9c370(uint32_t a, uint32_t b) const
{
    return ((a ^ b) & 0xFFFF0000) != 0;
}
}   // namespace f4m_140f9c370

// @f4 0x140f9c390
namespace f4m_140f9c390 {
struct hknpBody;
struct bhkNPCollisionObject { char pad[0x10]; void* node; };
struct BSFadeNode;
struct TESObjectREFR;
struct ExtraDataList;
struct BSPointerHandle_TESObjectREFR { uint32_t m0; };

extern "C" {
bhkNPCollisionObject* FUN_141d7f270(const hknpBody& body);
bool FUN_141d80870(const bhkNPCollisionObject* object);
BSFadeNode* FUN_1427d2570(void* node);
TESObjectREFR* FUN_140408580(void* node);
bool FUN_140023f30(const ExtraDataList* list, uint8_t index);
void* FUN_140411410(TESObjectREFR* ref, uint32_t* out);
void* FUN_14008cae0(const ExtraDataList* list, uint32_t* out);
}

// src: PC_PDB_2019 0x140f9c390
bool ShouldBodiesCollide(const hknpBody& arRagdollBody, const hknpBody& arOtherBody)
{
    bhkNPCollisionObject* bhk1 = FUN_141d7f270(arRagdollBody);
    bhkNPCollisionObject* bhk2 = FUN_141d7f270(arOtherBody);
    BSFadeNode* fade1 = bhk1 ? FUN_1427d2570(bhk1->node) : 0;
    BSFadeNode* fade2 = bhk2 ? FUN_1427d2570(bhk2->node) : 0;
    bool result = true;
    if (fade1 && fade2 && fade1 == fade2) {
        result = false;
    } else if (bhk2 && FUN_141d80870(bhk2)) {
        result = false;
    } else {
        TESObjectREFR* ref1 = FUN_140408580(fade1);
        TESObjectREFR* ref2 = FUN_140408580(fade2);
        if (!ref1 || !ref2 || ref2 == ref1) {
        } else if (!FUN_140023f30(*(ExtraDataList**)((uint8_t*)ref2 + 0x100), 0x38)) {
        } else {
            ExtraDataList* extra2 = *(ExtraDataList**)((uint8_t*)ref2 + 0x100);
            uint32_t h1[2]; uint32_t h2[2];
            uint32_t* p1 = (uint32_t*)FUN_140411410(ref1, h1);
            uint32_t* p2 = (uint32_t*)FUN_14008cae0(extra2, h2);
            result = *p2 != *p1;
        }
    }
    return result;
}
}   // namespace f4m_140f9c390

// @f4 0x140f9c4a0
namespace f4m_140f9c4a0 {
// src: PC_PDB_2019 0x140f9c4a0 (function name and the parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset);
// the hknp classes are in source files the Havok 2014.1.0 SDK does not ship

class bhkPhysicsSystem;
class hknpBody;
class hknpWorld;
class hknpRagdoll;
struct hknpBinaryBodyEvent;
struct hknpManifoldProcessedEvent;
struct hknpMotionManager;
struct hknpPhysicsSystemData;
struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;

// src: PDB 1.10.155
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

namespace BSContainer
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags() {}
    hknpCollisionFlags(const int& other) : hkFlags<void, int>(other) {}
};

// src: PDB 1.10.155
class hknpBody
{
public:
    uint8_t unknown000[0x40];
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x90 - 0x48];
};

// src: PDB 1.10.155
class hknpThreadSafetyCheck
{
public:
    template <int TMode>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (TMode)
                m_owner.acquireReadAccess();
            else
                m_owner.acquireWriteAccess();
        }
        ~Accessor()
        {
            if (TMode)
                m_owner.releaseReadAccess();
            else
                m_owner.releaseWriteAccess();
        }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155
class hknpWorld
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.valueUnchecked())];
    }

    uint8_t unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155
class hkCommand
{
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

// src: PDB 1.10.155
struct hknpEvent : public hkCommand
{
    const hknpBinaryBodyEvent& asBinaryBodyEvent() const { return *reinterpret_cast<const hknpBinaryBodyEvent*>(this); }
    const hknpManifoldProcessedEvent& asManifoldProcessedEvent() const { return *reinterpret_cast<const hknpManifoldProcessedEvent*>(this); }
};

// src: PDB 1.10.155
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];
};

// src: PDB 1.10.155
struct hknpEventHandlerInput
{
    hknpBodyId getThisBody(const hknpBinaryBodyEvent& event) const { return event.m_bodyIds[m_bodiesAreReversed]; }
    hknpBodyId getOtherBody(const hknpBinaryBodyEvent& event) const { return event.m_bodyIds[1 - m_bodiesAreReversed]; }

    hknpWorld* m_world;
    uint8_t unknown008[0x18];
    unsigned int m_bodiesAreReversed;
    uint8_t unknown024[0x28 - 0x24];
};

// src: PDB 1.10.155
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    uint8_t unknown008[0x10 - 0x8];
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155
struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
    void getManifold(const hknpWorld& arWorld, hkcdManifold4& arManifold) const;

    uint8_t unknown010[0x30 - 0x10];
    hkcdManifold4 m_manifold;
};

// src: PDB 1.10.155
class hknpPhysicsSystem
{
public:
    uint8_t unknown000[0x10];
    hkRefPtr<hknpPhysicsSystemData const> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    uint8_t unknown030[0x40 - 0x30];
};

// src: PDB 1.10.155
class hknpRagdoll : public hknpPhysicsSystem
{
public:
    uint8_t unknown040[0x58 - 0x40];
};

// src: PDB 1.10.155
class BSRagdollContactListenerModifier
{
public:
    uint8_t unknown000[0x70];
    hkBool m_throwEvent;
    uint8_t unknown071[0x78 - 0x71];
};

// src: PDB 1.10.155
class hkBitField
{
public:
    uint8_t unknown000[0x18];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// [&systemContainsBody, ragdollBodyId](const NiPointer<bhkPhysicsSystem>& arspPhysicsSystem) -> BSContainer::ForEachResult
// The function is `anonymous namespace'::onManifoldEvent.
// src: PDB 1.10.155 (the closure class, its captures and its call operator)
class lambda_0290a2ceee75dec5baaa9e9fad7fd72e
{
public:
    lambda_0290a2ceee75dec5baaa9e9fad7fd72e(bool& _SystemContainsBody, const hknpBodyId& _RagdollBodyId)
        : systemContainsBody(_SystemContainsBody), ragdollBodyId(_RagdollBodyId)
    {
    }

    bool& systemContainsBody;
    const hknpBodyId ragdollBodyId;

    BSContainer::ForEachResult operator()(const NiPointer<bhkPhysicsSystem>& arspPhysicsSystem) const;
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the member)
template <class TSetLookup, class TSetStored>
struct BSTSetKeyValuePolicy
{
    TSetLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value policy base, pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TTableAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TTableAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TTableAllocator, unsigned int CHUNK>
class BSTScatterTable;

// src: PDB 1.10.155 (BSTSetBase's nested class template SetForEachConstShimFunctor: the member, the constructor with
// its parameter, the call operator); declared at namespace scope because the scatter table's placeholder member that
// takes it is declared before the set template can be complete
template <class TFunctor>
class SetForEachConstShimFunctor
{
public:
    SetForEachConstShimFunctor(const TFunctor& arFunctor) : rFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(const NiPointer<bhkPhysicsSystem>&, const NiPointer<bhkPhysicsSystem>&) const;

    const TFunctor& rFunctor;
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TSetLookup, template <class> class TSetHashPolicy, template <class> class TSetAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TSetLookup, TSetLookup, BSTSetKeyValuePolicy, TSetHashPolicy, TSetAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and ForEach)
template <class TSetTraits>
class BSTSetBase : public TSetTraits, protected TSetTraits::TableType
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        this->FUN_140f9d880(SetForEachConstShimFunctor<TFunctor>(arFunctor));
    }
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table; the ForEachImpl instance the set visit
// calls, under its placeholder name)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda_0290a2ceee75dec5baaa9e9fad7fd72e>>
    // (src: PDB 1.10.155): the shared map has no name at this address.
    void FUN_140f9d880(const SetForEachConstShimFunctor<lambda_0290a2ceee75dec5baaa9e9fad7fd72e>& arFunctor) const;

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TTableAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TTableAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class TSetLookup, template <class> class TSetHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TSetLookup, TSetHashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end with their bodies as the
// template defines them); an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

namespace
{
// src: PDB 1.10.155 (struct, members; the size, 0x58)
struct ContactListenerData
{
    BSTSet<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy> SystemSet;
    hkRefPtr<hknpRagdoll> spRagdoll;
    hkRefPtr<BSRagdollContactListenerModifier> spModifier;
    hkBitField ManifoldProcessedFlagSet;
};

// src: PDB 1.10.155 (ShouldBodiesCollide with its parameters, in the anonymous namespace)
bool ShouldBodiesCollide(const hknpBody& arRagdollBody, const hknpBody& arOtherBody);
}

// ContactListenerDataA (src: PDB 1.10.155), the contact listeners' data, in the anonymous namespace; the shared map
// does not name it, so it is read through its address
extern BSTSmallArray<ContactListenerData, 20> DAT_1437b1e70;

namespace
{
// src: PC_PDB_2019 0x140f9c4a0
void onManifoldEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpManifoldProcessedEvent& manifoldEvent = arEvent.asManifoldProcessedEvent(); // Q14: the event viewed as a manifold-processed event at the function's start, kept for the bytes (the PDB lists no such local); without it (the cast at each use, after the world test) the function is the same 524 B but the saved register and the set visitor's shim exchange their two parameter home slots (4 B differ)
    if (!arInput.m_world)
        return;

    hkcdManifold4 manifold;
    manifoldEvent.getManifold(*arInput.m_world, manifold);
    if (manifold.getMinimumDistance().isGreaterZero())
        return;

    const hknpBodyId ragdollBodyId = arInput.getThisBody(manifoldEvent);
    const hknpBody& ragdollBody = arInput.m_world->getBodyUnchecked(ragdollBodyId);
    const hknpBody& otherBody = arInput.m_world->getBodyUnchecked(arInput.getOtherBody(manifoldEvent));
    if (static_cast<unsigned short>(ragdollBody.m_collisionFilterInfo >> 16) ==
        static_cast<unsigned short>(otherBody.m_collisionFilterInfo >> 16))
        return;

    for (BSTArrayIterator<ContactListenerData> it = DAT_1437b1e70.begin(), itEnd = DAT_1437b1e70.end(); it != itEnd; ++it)
    {
        ContactListenerData& data = *it;
        if (data.spRagdoll)
        {
            if (data.spRagdoll->m_bodyIds.indexOf(ragdollBodyId) != -1)
                data.spModifier->m_throwEvent = ShouldBodiesCollide(ragdollBody, otherBody);
        }
        else
        {
            bool systemContainsBody = false;
            data.SystemSet.ForEach(lambda_0290a2ceee75dec5baaa9e9fad7fd72e(systemContainsBody, ragdollBodyId));
            if (systemContainsBody &&
                ((ragdollBody.m_collisionFilterInfo >> 8) & 0x1f) != 10 &&
                ((ragdollBody.m_collisionFilterInfo >> 8) & 0x1f) != 16)
                data.spModifier->m_throwEvent = ShouldBodiesCollide(ragdollBody, otherBody);
        }
    }
}
}
}   // namespace f4m_140f9c4a0

// @f4 0x140f9c6e0
namespace f4m_140f9c6e0 {
uint64_t FUN_141d83d40(uint64_t, uint32_t);

bool FUN_140f9c6e0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_141d83d40(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value4) = static_cast<uint8_t>(callResult1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
    return value7 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140f9c6e0

// @f4 0x140f9c720
namespace f4m_140f9c720 {
// src: PC_PDB_2019 0x140f9c720 (function name and the parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset);
// the hknp classes are in source files the Havok 2014.1.0 SDK does not ship

class hknpBody;
struct hknpEvent;
struct hknpEventHandlerInput;
struct hknpMotionManager;
class hknpWorld;

struct hknpBodyIdBaseDiscriminant;

// src: PDB 1.10.155 (struct, base hkHandle and its template arguments); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (struct and its enumeration with the enumerators); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpEventType
{
    enum Enum
    {
        TRIGGER = 0,
        MANIFOLD_STATUS = 1,
        MANIFOLD_PROCESSED = 2,
        CONTACT_IMPULSE = 3,
        CONTACT_IMPULSE_CLIPPED = 4,
        BINARY_BODY_DEBUG_EVENT = 5,
        USER_BINARY_0 = 6,
        USER_BINARY_1 = 7,
        USER_BINARY_2 = 8,
        USER_BINARY_3 = 9,
        END_OF_BINARY_BODY_EVENT = 10,
        BODY_ACTIVATION = 11,
        BODY_EXITED_BROAD_PHASE = 12,
        LINEAR_INTEGRATION_CLIPPED = 13,
        BODY_BREACHED_EXPANDED_AABB = 14,
        UNARY_BODY_DEBUG_EVENT = 15,
        USER_UNARY_0 = 0x10,
        USER_UNARY_1 = 0x11,
        USER_UNARY_2 = 0x12,
        USER_UNARY_3 = 0x13,
        END_OF_UNARY_BODY_EVENTS = 0x14,
        CONSTRAINT_FORCE = 0x15,
        CONSTRAINT_FORCE_EXCEEDED = 0x16,
        RESERVED_0 = 0x17,
        RESERVED_1 = 0x18,
        RESERVED_2 = 0x19,
        RESERVED_3 = 0x1a
    };
};

// src: PDB 1.10.155 (struct, base hkFlags, the constructors); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags() {}
    hknpCollisionFlags(const int& other) : hkFlags<void, int>(other) {}
};

// src: PDB 1.10.155 (class, members m_flags and m_collisionFilterInfo, isValid; the layout, 0x90); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBody
{
public:
    unsigned int isValid() const { return m_flags.anyIsSet(3); }

    uint8_t unknown000[0x40];
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x90 - 0x48];
};

// src: PDB 1.10.155 (class, nested template Accessor, the four access methods; the layout, 0x38); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpThreadSafetyCheck
{
public:
    template <int T0>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (T0)
                m_owner.acquireReadAccess();
            else
                m_owner.acquireWriteAccess();
        }
        ~Accessor()
        {
            if (T0)
                m_owner.releaseReadAccess();
            else
                m_owner.releaseWriteAccess();
        }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (class template, nested Slot, subscribe; the template parameter names are ours); the hknp source is not shipped with the Havok 2014.1.0 SDK
template <class TA, class TB>
class hkSignal2
{
public:
    struct Slot;

    template <class TC>
    Slot* subscribe(TC aFunc, const char* apName);
};

// src: PDB 1.10.155 (struct on hkSignal2); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

// src: PDB 1.10.155 (class, members m_world, m_motionManager and m_bodies; the layout, 0xc8); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (class, enumeration RebuildCachesMode, methods, members m_bodyManager and m_threadSafetyCheck; the layout, 0x6d0); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES = 0,
        KEEP_COLLISION_CACHES = 1
    };

    unsigned int isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return (bodyId.isValid() &&
                bodyId.valueUnchecked() < static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity()) &&
                m_bodyManager.m_bodies[static_cast<int>(bodyId.value())].isValid()) ? 1 : 0;
    }

    // __forceinline: the game inlines this accessor here and keeps its own copy (82 B, equal to this body); with plain inline the function
    // compiles to 231 bytes against 285, and the PDB records the function with no inline site
    __forceinline const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.valueUnchecked())];
    }

    hknpEventSignal& getEventSignal(hknpEventType::Enum aeType, hknpBodyId aBodyId);
    void enableBodyFlags(hknpBodyId aBodyId, hknpCollisionFlags aFlags, RebuildCachesMode aeMode);

    uint8_t unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155 (class, base hknpWorld; the layout, 0x730); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBSWorld : public hknpWorld
{
public:
    uint8_t unknown6d0[0x730 - 0x6d0];
};

namespace
{
// src: PC_PDB_2019 0x140f9c4a0 (function name and the parameter names)
void onManifoldEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);

// src: PC_PDB_2019 0x140f9c720
bool SubscribeToBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld)
{
    if (!apWorld || !aBodyId.isValid())
        return false;
    if (apWorld->isBodyValid(aBodyId))
    {
        apWorld->getEventSignal(hknpEventType::MANIFOLD_PROCESSED, aBodyId)
            .subscribe(&onManifoldEvent, "BSRagdollContactListenerModifierInterface");
        if (!apWorld->getBodyUnchecked(aBodyId).m_flags.anyIsSet(0x40))
        {
            apWorld->enableBodyFlags(aBodyId, hknpCollisionFlags(0x4000040), hknpWorld::REBUILD_COLLISION_CACHES);
            return true;
        }
    }
    return false;
}
}
}   // namespace f4m_140f9c720

// @f4 0x140f9c850
namespace f4m_140f9c850 {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int32_t getIndex() const { return static_cast<int32_t>(m_serialAndIndex); }
};

struct hknpCollisionFlags
{
    uint32_t m_value;
};

struct hknpEventType
{
    enum Enum
    {
        kContact = 2
    };
};

struct hknpThreadSafetyCheck
{
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    };
};

struct hkSignal
{
    hkBool unsubscribeInternal(void* object, const void* func, int funcSize);
};

struct hknpEventSignal : hkSignal
{
};

struct hknpBody
{
    uint64_t unk00[8];
    uint8_t m_flags;
    uint8_t unk41[0x4f];
};

struct hknpWorld
{
    enum RebuildCachesMode
    {
        kRebuildNone = 0
    };

    uint64_t unk00[4];
    hknpBody* m_bodies;
    uint32_t m_bodySize;
    uint32_t m_bodyCapacityAndFlags;
    uint8_t unk30[0x660];
    hknpThreadSafetyCheck m_threadSafety;

    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode mode);

    int isBodyValid(hknpBodyId bodyId)
    {
        hknpThreadSafetyCheck::ReadAccess guard(m_threadSafety);
        return bodyId.isValid()
            && static_cast<uint32_t>(bodyId.getIndex()) < (m_bodyCapacityAndFlags & 0x3fffffff)
            && (m_bodies[bodyId.getIndex()].m_flags & 3) != 0;
    }
};

class hknpBSWorld : public hknpWorld
{
};

extern "C" void FUN_140f9c4a0();

namespace
{
// src: PC_PDB_2019 0x140f9c850
void UnsubscribeFromBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld, bool aDisableBodyFlag)
{
    if (!apWorld)
    {
        return;
    }
    if (!aBodyId.isValid())
    {
        return;
    }
    if (!apWorld->isBodyValid(aBodyId))
    {
        return;
    }
    hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::kContact, aBodyId);
    void (*fn)() = &FUN_140f9c4a0;
    signal.unsubscribeInternal(0, &fn, sizeof(fn));
    if (aDisableBodyFlag)
    {
        hknpCollisionFlags flags;
        flags.m_value = 0x4000040;
        apWorld->disableBodyFlags(aBodyId, flags, hknpWorld::kRebuildNone);
    }
}
}
}   // namespace f4m_140f9c850

// @f4 0x140f9c940
namespace f4m_140f9c940 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTHashMap<short, short>: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
class BoneIndexMap
{
public:
    struct Entry
    {
        short sKey;
        short sValue;
        Entry* pNext;
    };

    // The entry of the key, or null.
    __forceinline Entry* Find(const short& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, static_cast<unsigned short>(arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->sKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to arValue; whether the key is in the map.
    __forceinline bool GetAt(const short& arKey, short& arValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->sValue;
        return bFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    char cData14[0x04];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};


// src: PC_PDB_2019 (NiAVObject)
class NiAVObject;

// src: PC_PDB_2019 (hkClass)
class hkClass;

// src: PC_PDB_2019 (hknpBodyId: the body's serial and index)
struct hknpBodyId
{
    enum
    {
        INVALID = 0x7fffffff,
    };

    hknpBodyId(unsigned int auiSerialAndIndex) : uiSerialAndIndex(auiSerialAndIndex) {}

    unsigned int uiSerialAndIndex;
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld;

// An object attached to the ragdoll; one kind of them remaps bones (names assumed).
class RagdollExtension
{
public:
    virtual ~RagdollExtension();
    virtual void unresolved_vfunc_001();
    virtual const hkClass* GetClassType() const;   // slot 2

    char cData08[0x10 - 0x08];
    BoneIndexMap kBoneRemap;   // 0x10
};

extern const hkClass DAT_145b06860;   // the class of the bone-remapping extension

// The ragdoll's extensions: entries at 0x60, count at 0x68 (names assumed).
struct RagdollExtensionList
{
    char cData00[0x60];
    RagdollExtension** ppExtensions;   // 0x60
    int iExtensionCount;               // 0x68
};

// The ragdoll: its extensions, its world and the body of each bone (names assumed).
struct RagdollInstance
{
    // The body of a bone, or the invalid body.
    hknpBodyId GetBodyId(short asBone) const
    {
        const int iBody = pBoneToBody[asBone];
        return iBody != -1 ? pBodies[iBody] : hknpBodyId(hknpBodyId::INVALID);
    }

    char cData00[0x10];
    RagdollExtensionList* pExtensionList;   // 0x10
    hknpBSWorld* pWorld;                    // 0x18
    hknpBodyId* pBodies;                    // 0x20
    char cData28[0x48 - 0x28];
    int* pBoneToBody;                       // 0x48
};

// The bones in contact: an array of shorts at 0x30, its count at 0x38 (names assumed).
struct ContactBoneList
{
    char cData00[0x30];
    short* pBones;       // 0x30
    int iBoneCount;      // 0x38
};

struct ContactSource
{
    char cData00[0x68];
    ContactBoneList* pBoneList;   // 0x68
};

namespace
{
    // src: PC_PDB_2019 (struct ContactListenerData)
    struct ContactListenerData
    {
        bool IsSubscribed(int aiBone) const { return ((puiSubscribedBits[aiBone >> 5] >> (aiBone & 0x1f)) & 1) != 0; }

        char cData00[0x30];
        RagdollInstance* pRagdoll;          // 0x30
        ContactSource* pSource;             // 0x38
        unsigned int* puiSubscribedBits;    // 0x40: a bit per bone
    };

    void UnsubscribeFromBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld, bool abSubscribed);
    void RevertRagdollState(ContactListenerData& arContactListenerData, NiAVObject* ap3D);
}

// The state handed to the ragdoll's scene graph walk (name assumed).
struct RagdollVisitState
{
    bool bValue;
};

void FUN_140f9e1d0(NiAVObject* apObject, RagdollVisitState& arState);

// Stops listening for contacts on the ragdoll's bodies of the contact's bones.
// src: PC_PDB_2019 0x140f9c940
void RevertRagdollState(ContactListenerData& arContactListenerData, NiAVObject* ap3D)
{
    ContactBoneList* pBoneList = arContactListenerData.pSource->pBoneList;
    RagdollInstance* pRagdoll = arContactListenerData.pRagdoll;
    if (pRagdoll)
    {
        hknpBSWorld* pWorld = pRagdoll->pWorld;
        RagdollExtensionList* pExtensionList = pRagdoll->pExtensionList;
        RagdollExtension* pRemap = 0;
        for (int i = 0; i < pExtensionList->iExtensionCount && !pRemap; ++i)
        {
            RagdollExtension* pExtension = pExtensionList->ppExtensions[i];
            if (pExtension && pExtension->GetClassType() == &DAT_145b06860)
                pRemap = pExtensionList->ppExtensions[i];
        }

        for (short* pBone = pBoneList->pBones, *pEnd = pBoneList->pBones + pBoneList->iBoneCount; pBone != pEnd; ++pBone)
        {
            short sBone = *pBone;
            short sRemapped;
            if (pRemap && pRemap->kBoneRemap.GetAt(sBone, sRemapped))
                sBone = sRemapped;
            const hknpBodyId kBodyId = arContactListenerData.pRagdoll->GetBodyId(sBone);
            UnsubscribeFromBodyContact(kBodyId, pWorld, arContactListenerData.IsSubscribed(sBone));
        }
    }
    else if (ap3D)
    {
        RagdollVisitState kState = RagdollVisitState();
        FUN_140f9e1d0(ap3D, kState);
    }
}
}   // namespace f4m_140f9c940

// @f4 0x140f9cb00
namespace f4m_140f9cb00 {
struct Local18;
struct Result0;

struct Local18
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

Result0* FUN_141d7f7c0(unsigned __int64, void*);
unsigned __int64 FUN_141d7f880(unsigned __int64);
void FUN_140f9c850(unsigned int, unsigned __int64, unsigned char);

unsigned int FUN_140f9cb00(void*, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	Result0* r0 = FUN_141d7f7c0(auiArg1, &kLocal18);
	unsigned __int64 r1 = FUN_141d7f880(auiArg1);
	FUN_140f9c850(r0->u0, r1, 1);
	return 0;
}
}   // namespace f4m_140f9cb00

// @f4 0x140f9cb50
namespace f4m_140f9cb50 {
struct Obj_140f9cb50
{
    int FUN_140f9cb50();
};

uint32_t* FUN_141d7f7c0(Obj_140f9cb50* self, uint64_t* param);
void* FUN_141d7f880(Obj_140f9cb50* self);
void FUN_140f9c850(uint32_t id, void* target, bool flag);

int Obj_140f9cb50::FUN_140f9cb50()
{
    uint64_t param;
    uint32_t* id = FUN_141d7f7c0(this, &param);
    FUN_140f9c850(*id, FUN_141d7f880(this), true);
    return 0;
}
}   // namespace f4m_140f9cb50

// @f4 0x140f9cbd0
namespace f4m_140f9cbd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object6
{
    int m0; // +0x0
};


void* FUN_140f9c720(int, void*);
int FUN_140f9df90(void*, void*, int, void*, void*, void*);
void* FUN_140f9fff0(void*);
void* FUN_141b10830(void*, void*, int);
Object6* FUN_141d7f7c0(Object*, void*);
void* FUN_141d7f880(Object*);

int FUN_140f9cbd0(Object3* apArg1, Object* apArg2)
{
    void* tmp;
    int tmp2;
    char tmp3;
    int tmp4;
    tmp = apArg2->m20;
    Object2* value2 = apArg2->m20;
    if (apArg2->m20 != 0)
    {
        void* value = apArg2->m20;
        _InterlockedIncrement((long*)&apArg2->m20->m8);
        value2 = (Object2*)value;
    }
    Object5* value3 = (Object5*)&apArg1->m8->m8;
    FUN_141b10830(&tmp2, value2, 0);
    int value5 = tmp2;
    int result2 = FUN_140f9df90(value3, value3->m20, tmp2, &tmp, &tmp, &tmp3);
    if (result2 == 0)
    {
        int result4;
        do
        {
            FUN_140f9fff0(value3);
            result4 = FUN_140f9df90(value3, value3->m20, value5, &tmp, &tmp, &tmp3);
        } while (result4 == 0);
    }
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    Object6* result6 = (Object6*)(FUN_141d7f7c0(apArg2, &tmp4));
    void* result7 = FUN_141d7f880(apArg2);
    FUN_140f9c720(result6->m0, result7);
    return 0;
}
}   // namespace f4m_140f9cbd0

// @f4 0x140f9cce0
namespace f4m_140f9cce0 {
struct Object
{
    void* m0;
    void* m8;
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
};

struct Object3
{
    uint8_t m0;
};

extern "C" void FUN_140f9c940(void*, void*);
extern "C" void* FUN_141622180(void*);
extern "C" void* FUN_141627da0(void*);

unsigned int FUN_140f9cce0(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    bool equal = apArg2->m38 == apArg1->m0;
    apArg3->m0 = equal;
    if (equal)
    {
        if (apArg2->m30 != 0)
        {
            FUN_140f9c940(apArg2, nullptr);
        }
        else
        {
            void* graph = FUN_141627da0(apArg1->m8);
            FUN_140f9c940(apArg2, graph ? FUN_141622180(graph) : nullptr);
        }
    }
    return apArg3->m0 == 0;
}
}   // namespace f4m_140f9cce0

// @f4 0x140f9cd70
namespace f4m_140f9cd70 {
uint64_t FUN_140fa0600(uint64_t, uint64_t, uint64_t);

uint32_t FUN_140f9cd70(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = value1;
    FUN_140fa0600(value2, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue1));
    return 0;
}
}   // namespace f4m_140f9cd70

// @f4 0x140f9cdc0
namespace f4m_140f9cdc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    Object3* __restrict m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x37];
    int m68; // +0x68
};

struct Object5
{
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* __restrict m18; // +0x18
};

int FUN_140f9ceb0(void*, void*);
int FUN_140f9de30(void*, void*);

bool FUN_140f9cdc0(Object2* apArg1, void* apArg2, Object* apArg3)
{
    void* value2;
    StackObj20 tmp;
    void* tmp2;
    void* value;
    void* value3;
    int32_t value10;
    __int64 value4;
    int value5;
    Object5* cur;
    void* value6;
    (&apArg3->m0)[0] = 0;
    int cur2;
    (&tmp.m8)[0] = apArg3;
    value = apArg1->m0;
    value2 = (&apArg1->m10)[0];
    (&tmp.m0)[0] = value;
    (&tmp.m10)[0] = apArg2;
    tmp.m18 = value2;
    tmp2 = &tmp;
    if (nullptr != (&apArg1->m8->m10)[0])
    {
        value10 = (&apArg1->m8->m10->m68)[0];
        if (0 != (&apArg1->m8->m10->m68)[0])
        {
            value3 = apArg1->m8;
            unsigned char* hoist0;
            hoist0 = &apArg1->m8->m10->m30;
            value5 = apArg1->m8->m10->m68;
            value6 = hoist0;
            cur = (Object5*)value6;
            value4 = ((uint8_t*)apArg1->m8->m10) - ((uint8_t*)hoist0);
            cur2 = value5;
            do
            {
                if (!((!cur->m0 || FUN_140f9de30((&cur->m0)[0], &tmp2) == 1) && (FUN_140f9ceb0(tmp2, (*(void**)((uint8_t*)cur + value4)))) == 1))
                {
                    goto L_9a;
                }
                cur = (Object5*)(0x8 + ((uint8_t*)cur));
                cur2 = cur2 - 1;
            } while (0 != (cur2));
            if ((&cur->m0)[0] != 0)
            {
                FUN_140f9de30((&cur->m0)[0], &tmp2);
                L_9a: ;
            }
            value10 = cur2;
        }
    }
    auto t1 = (&apArg3->m0)[0];
    return (0 == ((t1)));
}
}   // namespace f4m_140f9cdc0

// @f4 0x140f9ceb0
namespace f4m_140f9ceb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

template <class T>
struct NiPointer {
    NiPointer(T* object) throw() : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~NiPointer() throw()
    {
        if (ptr && AtomicDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    T* ptr;
};

struct Entry_140f9ceb0 {
    NiRefObject* key;
    Entry_140f9ceb0* next;
};

struct Table_140f9ceb0 {
    uint32_t pad00;
    uint32_t capacity;                  // 0x04
    uint32_t freeCount;                 // 0x08
    uint32_t pad0c;
    Entry_140f9ceb0* sentinel;          // 0x10
    uint64_t pad18;
    Entry_140f9ceb0* entries;           // 0x20

    Entry_140f9ceb0* Find(uint32_t hash, NiRefObject* key)
    {
        Entry_140f9ceb0* found = 0;
        if (entries) {
            Entry_140f9ceb0* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
};

class hknpPhysicsSystem;

struct Owner_140f9ceb0 {
    uint64_t pad00;
    Table_140f9ceb0 table;              // 0x08
    hknpPhysicsSystem* pFilter;         // 0x30
};

void FUN_141b10830(uint32_t* hash, NiRefObject* key, uint32_t seed) throw();
class bhkPhysicsSystem : public NiRefObject {
public:
    bool IsSameInstance(hknpPhysicsSystem* apSystem) const throw();
};
void FUN_140f9c940(Owner_140f9ceb0* owner, void* argument) throw();

struct Visitor_140f9ceb0 {
    uint32_t FUN_140f9ceb0(bhkPhysicsSystem* object);

    bool* done;                         // 0x00
    bool* found;                        // 0x08
    Owner_140f9ceb0* owner;             // 0x10
    void* argument;                     // 0x18
};

// src: PC_PDB_2019 0x140f9ceb0 (lambda operator()(apPhysicsSystem) in BSRagdollContactListenerModifierInterface.cpp;
// the lambda's captures are modelled as a plain functor struct)
uint32_t Visitor_140f9ceb0::FUN_140f9ceb0(bhkPhysicsSystem* object)
{
    hknpPhysicsSystem* filter = owner->pFilter;
    if (filter) {
        *found = object->IsSameInstance(filter);
    } else {
        NiPointer<NiRefObject> key(object);
        Owner_140f9ceb0* target = owner;
        uint32_t hash;
        FUN_141b10830(&hash, object, 0);
        Entry_140f9ceb0* entry = target->table.Find(hash, object);
        bool contains = entry != 0;
        if (contains)
            NiPointer<NiRefObject> value(entry->key);
        *found = contains;
    }
    if (*found) {
        *done = true;
        FUN_140f9c940(owner, argument);
    }
    return *found == 0;
}
}   // namespace f4m_140f9ceb0

// @f4 0x140f9cff0
namespace f4m_140f9cff0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f9cff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9cff0
