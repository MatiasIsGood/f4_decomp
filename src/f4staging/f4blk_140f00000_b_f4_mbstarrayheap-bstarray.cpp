// src/f4staging/f4blk_140f00000_b_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140f0b9b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f0b9b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140f0b9b0 (function name, parameters and locals)
// src: PDB 1.10.155 (classes, bases, members, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectREFR;
class Actor;
class TESPackage;
class TESBoundObject;
class HandleManager;
struct PositionPlayerEvent;

// src: PDB 1.10.155 (class, the base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr and the conversion)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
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
    NiPointer& operator=(const NiPointer& arPtr);

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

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

// src: PDB 1.10.155 (class template, the member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, the base, the constructors and the assignments)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) { this->iBits = aiVal; }

    const BSPointerHandle& operator=(unsigned int aiVal)
    {
        this->iBits = aiVal;
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;         // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters, both overloads); the bodies as the game's
// own copies have them: the entry gives the object, kept only while the entry is in use, of the handle's age, and
// still names that entry; the non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <class Manager>
class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >
    : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (struct, the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignments, the dereference
// and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(aRhs.pPtr);
            pPtr = aRhs.pPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, the virtual destructor, GetDeleted, the members; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    bool GetDeleted() const { return (iFormFlags >> 21) & 1; }

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;         // 10
    unsigned int iFormID;            // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;         // 1a
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (class, the lock members and LockForRead / UnlockRead; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread; // 00
    unsigned int uiLock;         // 04
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class ExtraFollower;

// src: PDB 1.10.155 (class, the base, the members; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraFollower* GetFollowerExtra();

    uint8_t unknown004[0x4];
    uint8_t unknown008[0x18];
    BSReadWriteLock ExtraRWLock; // 20
};

// src: PDB 1.10.155 (struct, the member; the size, 0x30)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference; // 20
    uint8_t unknown028[0x8];
};

class BGSInventoryList;
struct LOADED_REF_DATA;
class TESObjectCELL;

// src: PDB 1.10.155 (class, the bases, the members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell; // b8
    OBJ_REFR data;              // c0
    LOADED_REF_DATA* pLoadedData;    // f0
    BGSInventoryList* pInventoryList; // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 100
    unsigned short usRefScale;  // 108
    unsigned char eModelState;  // 10a
    bool bPredestroyed;         // 10b
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (class, the base, the members; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPackageTarget();
    TESPackage* GetCurrentPackage() const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, the base, the constructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end, operator[], AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (class, the nested FollowerInfo with its members, the array; the size, 0x30)
class ExtraFollower
{
public:
    struct FollowerInfo
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor; // 00
        float fIntendedFollowDistance;                                // 04
    };

    uint8_t unknown000[0x18];
    BSTArray<FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray; // 18
};

// src: PDB 1.10.155 (enumeration)
enum PTYPE
{
    PTYPE_NONE = -1,
    PTYPE_EXPLORE = 0,
    PTYPE_FOLLOW = 1,
    PTYPE_ESCORT = 2,
    PTYPE_EAT = 3,
    PTYPE_SLEEP = 4,
    PTYPE_WANDER = 5,
    PTYPE_TRAVEL = 6,
    PTYPE_ACCOMPANY = 7,
    PTYPE_COUNT = 0x2d
};

// src: PDB 1.10.155 (struct, the members; the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;              // 00
    char cPackType;                       // 04
    char cInterruptOverrideType;          // 05
    unsigned char ucMaxSpeed;             // 06
    unsigned short iFOBehaviorFlags;      // 08
    unsigned short iPackageSpecificFlags; // 0a
};

// src: PDB 1.10.155 (class, the base, the members; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData; // 20
    uint8_t unknown02c[0x9c];
};

// src: PDB 1.10.155 (class, the members; the size, 0x218)
class ProcessLists
{
public:
    uint8_t unknown000[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray; // 40
    uint8_t unknown058[0x1c0];

    void BuildFollowerListRecursive(Actor* apActor, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& aReturnArray);
};

// src: PC_PDB_2019 0x140f0b9b0
void ProcessLists::BuildFollowerListRecursive(Actor* apActor, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& aReturnArray)
{
    if (apActor)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(apActor->spExtraList->ExtraRWLock);
        ExtraFollower* pFollowerExtra = apActor->spExtraList->GetFollowerExtra();
        if (pFollowerExtra)
        {
            for (auto& followerInfo : pFollowerExtra->ActorFollowerArray)
            {
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor = followerInfo.hActor;
                int iFoundIndex = -1;
                for (unsigned int uiIndex = 0; uiIndex < aReturnArray.size && iFoundIndex == -1; ++uiIndex)
                {
                    if (aReturnArray[uiIndex] == hactor) iFoundIndex = uiIndex;
                }
                if (iFoundIndex == -1)
                {
                    aReturnArray.Add(hactor);
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
                    BuildFollowerListRecursive(spactor.getPtr(), aReturnArray);
                }
            }
        }
    }

    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
        if (spactor)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarg(spactor->GetCurrentPackageTarget());
            if (spactor->GetCurrentPackage() && (spactor->GetCurrentPackage()->PackData.cPackType == PTYPE_ESCORT || spactor->GetCurrentPackage()->PackData.cPackType == PTYPE_ACCOMPANY) && sptarg.getPtr() == apActor)
            {
                int iFoundIndex = -1;
                for (unsigned int uiIndex = 0; uiIndex < aReturnArray.size && iFoundIndex == -1; ++uiIndex)
                {
                    if (aReturnArray[uiIndex] == hactor) iFoundIndex = uiIndex;
                }
                if (iFoundIndex == -1)
                {
                    aReturnArray.Add(hactor);
                    BuildFollowerListRecursive(spactor.getPtr(), aReturnArray);
                }
            }
        }
    }
}
}   // namespace f4m_140f0b9b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
