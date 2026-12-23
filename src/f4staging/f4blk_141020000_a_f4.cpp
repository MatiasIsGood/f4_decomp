// src/f4staging/f4blk_141020000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14102a210
namespace f4m_14102a210 {
class HandleManager;
class ScrapHeap;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name guessed: frees the object when the count reaches zero

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// The other bases and members of TESObjectREFR are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
public:
    bool IsInActiveCombat() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aspObject)
    {
        T* pObject = aspObject.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum  // names guessed
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int uiHandle;  // name guessed
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (aspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// Holds a reference to the object a handle names while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;  // name guessed
    void* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase* apArray);  // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(BSTArrayBase* apArray);  // BSTArrayBase::~BSTArrayBase
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiItemSize);  // BSTArrayBase::InitialReserve

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U aItem);
    T& operator[](uint32_t auiIndex) const { return ((T*)data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        FUN_141b10d50(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

struct CombatMember
{
    BSPointerHandle<Actor> hActor;  // name guessed
    uint32_t uiUnknown04;           // meaning unknown
    uint64_t uiUnknown08;           // meaning unknown
    uint64_t uiUnknown10;           // meaning unknown
};

class CombatTarget;

class CombatGroup
{
public:
    Actor* FindRandomMember(Actor* apIgnoreMember) const;

    unsigned int uiGroupID;                  // +00
    unsigned int uiGroupNum;                 // +04
    BSTArray<CombatTarget> TargetArray;      // +08 not used here
    BSTArray<CombatMember> MemberArray;      // +20
};

// src: PC_PDB_2019 0x14102a210
Actor* CombatGroup::FindRandomMember(Actor* apIgnoreMember) const
{
    BSScrapArray<Actor*> memberArray(MemberArray.size);
    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && spmember != apIgnoreMember && spmember->IsInActiveCombat())
            memberArray.Add(spmember);
    }
    uint32_t uiIndex = BSRandom::UnsignedInt(memberArray.size);
    return memberArray.size ? memberArray[uiIndex] : 0;
}
}   // namespace f4m_14102a210
