// src/f4staging/f4blk_1409b0000_6_f5_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <new>

// @f4 0x1409b6a50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1409b6a50 {
// src: PDB 1.10.155 0x1409b6a50
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class template over the kit's untyped handle: the copy constructor)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}
};

class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatController;
class CombatBehaviorController;
class CombatBlackboard;
class Actor;
class TESObjectREFR;

// src: PDB 1.10.155 (the class template: the member, the constructors, the destructor, the assignment, the conversion, the dereference, Acquire and Release; the bodies as the game's own copies of the reference instance have them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }
    bool operator==(T* pObject) const { return m_pObject == pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the struct template, its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    TFirst First;
    TSecond Second;
};

// src: PDB 1.10.155 (class over the kit's allocator and base, operator[], InsertUninitialized, Insert and ConstructItems)
template <class TElement, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(TArrayAllocator::data)[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return static_cast<const TElement*>(TArrayAllocator::data)[auiIndex]; }

    bool InsertUninitialized(unsigned int auiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TArrayAllocator>(this), TArrayAllocator::QBuffer(), TArrayAllocator::QAllocSize(), auiIndex, sizeof(TElement));
    }

    template <class TConstructArg>
    void ConstructItems(unsigned int auiStartIndex, unsigned int auiCount, TConstructArg aArg)
    {
        TElement* pItem = static_cast<TElement*>(TArrayAllocator::QBuffer()) + auiStartIndex;
        for (unsigned int uiIndex = 0; uiIndex < auiCount; ++uiIndex)
        {
            new (pItem) TElement(aArg);
            ++pItem;
        }
    }

    bool Insert(unsigned int auiIndex, const TElement& arValue)
    {
        bool bInserted = InsertUninitialized(auiIndex);
        if (bInserted)
            ConstructItems<const TElement&>(auiIndex, 1, arValue);
        return bInserted;
    }
};

// src: PDB 1.10.155 (class, members; the size, 0x18)
class BGSWorldLocation
{
public:
    NiPoint3 Point;          // 0x00
    uint8_t unknown00c[0x4];
    TESForm* pSpace;         // 0x10
};

// src: PDB 1.10.155 (enumeration)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class and its member; the size, 0x40)
class CombatEventSource
{
public:
    uint8_t unknown000[0x30];
    BSSpinLock Lock;            // 0x30
    uint8_t unknown038[8];
};

// src: PDB 1.10.155 (class and its member; the size, 0x50)
class CombatBlackboard
{
public:
    uint8_t unknown000[0x48];
    unsigned int uiFlags;    // 0x48
};

// src: PDB 1.10.155 (class, GetResource with its parameters; the size, 0x78)
class CombatBehaviorController
{
public:
    bool GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource);

    uint8_t unknown000[0x78];
};

// src: PDB 1.10.155 (base, member; the size, 0x58)
class CombatBehaviorResource : public NiRefObject
{
public:
    uint8_t unknown010[0x30];
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;    // 0x40
};

// src: PDB 1.10.155 (base, member; the size, 0x190)
class CombatController : public CombatEventSource
{
public:
    uint8_t unknown040[0x18];
    CombatBlackboard* pCombatBlackboard;            // 0x58
    CombatBehaviorController* pBehaviorController;  // 0x60
    uint8_t unknown068[0x128];
};

// src: PDB 1.10.155 (class template, member; the size, 0x4)
template <class T>
class CombatFlagsT
{
};

// src: PDB 1.10.155 (explicit specialization, the Flags member, its constructor and its conversion)
template <>
class CombatFlagsT<int>
{
public:
    CombatFlagsT(int aiFlags) : Flags(aiFlags) {}
    operator int() const { return Flags; }

    int Flags;    // 0x00
};

class TESObjectREFR;

// src: PDB 1.10.155 (base TESForm; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

// src: PDB 1.10.155 (base, members, the methods used; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    // Actor::IsPathing (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_140daf800() const;

    uint8_t unknown110[0x218];
    CombatController* pCombatController;    // 0x328
    uint8_t unknown330[0x160];
};

class lambda_be87cff8af2b271e3c28f2b28210baab;

// src: PDB 1.10.155 (class, the static methods used)
class CombatTacticalUtilities
{
    friend class lambda_be87cff8af2b271e3c28f2b28210baab;

protected:
    static bool CheckPartner(Actor& arActor, Actor& arPartner, CombatFlagsT<int> aFlags);
};

// src: PDB 1.10.155 (class, the static method used)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

namespace CombatCoverActorUtilities
{
    bool IsActorUsingCover(const Actor& arActor);
}

namespace TupleUtils
{
    // src: PDB 1.10.155 (struct template, its call operator)
    template <class TFirst, class TSecond>
    struct SecondObjectReverseSortingFunctor
    {
        int operator()(const BSTTuple<TFirst, TSecond>& a, const BSTTuple<TFirst, TSecond>& b) const
        {
            int r = 0;
            if (a.Second > b.Second)
                r = 1;
            else if (b.Second > a.Second)
                r = -1;
            return -r;
        }
    };
}

// src: PDB 1.10.155 (class over the kit's allocator and base; the size, 0x20)
template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (the sorted-array range search over the array, the key and the comparison)
template <class TSearchArray, class TSearchKey, class TSearchCompare>
static inline int SearchRange(const TSearchArray& array, const TSearchKey& key, const TSearchCompare& compare, int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result > 0)
            low = mid + 1;
        else if (result < 0)
            high = mid - 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

template <class TElement, class TCompare, class TArrayAllocator, class TSearchKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<TElement, TArrayAllocator>& arArray, const TSearchKey& arKey, const TCompare& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else
    {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}

template <class TElement, class TCompare, class TArrayAllocator, class TSearchKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<TElement, TArrayAllocator>& arArray, const TSearchKey& arKey, const TCompare& arFunctor)
{
    bool bFoundExact;
    return FindFirstGreaterEqualSorted(arArray, arKey, arFunctor, bFoundExact);
}

template <class TElement, class TCompare, class TArrayAllocator>
unsigned int SortedInsert(BSTArray<TElement, TArrayAllocator>& arArray, const TElement& arValue, const TCompare& arFunctor)
{
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor);
    if (uiIndex != (unsigned int)-1)
        arArray.Insert(uiIndex, arValue);
    return uiIndex;
}

extern const float DAT_143725688;    // fCombatFindPartnerUsingCoverScoreMult's value
extern const float DAT_1437256a0;    // fCombatFindPartnerPathingScoreMult's value

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the class, its capture members in the compiler's order and the call operator)
class lambda_be87cff8af2b271e3c28f2b28210baab
{
public:
    BSContainer::ForEachResult operator()(Actor* apMember) const;

    Actor& arActor;                                                                                 // 0x00
    float& fmaxDistanceSquared;                                                                     // 0x08
    CombatFlagsT<int>& aFlags;                                                                      // 0x10
    BSScrapArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float> >& partnerScoreArray;    // 0x18
};

BSContainer::ForEachResult lambda_be87cff8af2b271e3c28f2b28210baab::operator()(Actor* apMember) const
{
    CombatController* pCombatController = apMember->pCombatController;  // Q14: taken before the distance, kept for the bytes (the PDB lists no such local); 492 B with it (exact), 492 B without it, 23 bytes differ
    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(&arActor, apMember);
    if (pCombatController && fDistanceSquared < fmaxDistanceSquared)
    {
        BSAutoLock<BSSpinLock> guard(pCombatController->Lock);
        if (CombatTacticalUtilities::CheckPartner(arActor, *apMember, aFlags))
        {
            float fScore = fmaxDistanceSquared / fDistanceSquared;
            fScore *= CombatCoverActorUtilities::IsActorUsingCover(*apMember) ? DAT_143725688 : 1.0f;
            float fWeight = 1.0f;
            if (apMember->FUN_140daf800())
                fWeight = DAT_1437256a0;
            SortedInsert(partnerScoreArray, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>(apMember->GetActorHandle(), fWeight * fScore), TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>());
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1409b6a50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
