// src/f4staging/f4blk_140810000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x140811bc0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140811bc0 {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class Actor;

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : HandleT(arOther) {}
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
            {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BSHandleEntry
{
    uint32_t uiInfo;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class HandleManagerT = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFFu;
            uint32_t uiAge = uiHandle & 0x3E00000u;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arOut = static_cast<T*>(rEntry.pObject);
            uint32_t uiInfo = rEntry.uiInfo;
            if ((uiInfo & 0x4000000u) == 0 || (uiInfo & 0x3E00000u) != uiAge ||
                (arOut->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.uiHandle = 0;
                arOut = static_cast<T*>(0);
            }
        }
        else
        {
            arOut = static_cast<T*>(0);
        }
        return arOut != 0;
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObj)
    {
        if (apObj)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
        }
    }
};

template <class T, class RefCountT = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        RefCountT::Acquire(arOther.pObject);
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(T* apCur = 0) : pCur(apCur) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCur(arOther.pCur) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCur != arOther.pCur; }

    T* pCur;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCur = 0) : BSTArrayConstIterator<T>(apCur) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *this->pCur; }
    T* operator->() const { return this->pCur; }
    BSTArrayIterator& operator++() { ++this->pCur; return *this; }
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        if (this->size == 0)
        {
            return BSTArrayIterator<T>(0);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data));
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        if (this->size == 0)
        {
            return BSTArrayIterator<T>(0);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        if (this->size == 0)
        {
            return BSTArrayIterator<T>(0);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    template <class Predicate>
    void ConditionalRemove(const Predicate& arPredicate, bool abFast = false)
    {
        BSContainer::ForEachResult eContinue = BSContainer::kContinue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eContinue == BSContainer::kContinue)
        {
            bool bRemove = false;
            eContinue = arPredicate(*it, bRemove);
            if (bRemove)
            {
                if (abFast)
                {
                    it = RemoveFast(it);
                }
                else
                {
                    it = RemoveAt(it);
                }
            }
            else
            {
                ++it;
            }
        }
    }

    uint32_t AddUninitializedItem()
    {
        BSTArrayAllocatorFunctor<AllocatorT> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    uint32_t Add(const T& arVal)
    {
        uint32_t uiIndex = AddUninitializedItem();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pDst = static_cast<T*>(this->data) + uiIndex;
            if (pDst)
            {
                new (pDst) T(arVal);
            }
        }
        return uiIndex;
    }
};

class BGSSynchronizedAnimationInstance
{
public:
    bool ContainsCharacterRefr(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        bool abCheck);
    void RevertActorForSyncAnim(Actor& arActor);
    bool IsActorFlaggedforEarlyExit(Actor& arActor);

    uint64_t uiVTablePtr;
    uint32_t uiRefCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint32_t uiActiveCount;
};

template <class EventT>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
struct BSTSingletonSDMOpStaticBuffer;

template <class T, class OpT>
struct BSTSingletonSDM
{
    uint64_t unk00;
};

class BGSSynchronizedAnimationManager
    : public BSTEventSink<AnimationDataSetupEvent>
    , public BSTEventSink<AnimationDataCleanupEvent>
    , public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveScenesContainingReference(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;
    int32_t AtomicSyncLock;
    BSSpinLock InternalsLock;
};

extern BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DAT_145a588b8;

struct ScopedSyncAnimMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedSyncAnimMemContext(uint32_t auiContext) : uiPrevContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~ScopedSyncAnimMemContext()
    {
        DAT_146a8c9c0 = uiPrevContext;
    }
};

class RemoveAnimationPredicate
{
public:
    RemoveAnimationPredicate(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhRef,
        Actor*& arpActor)
        : rhRef(arhRef)
        , rpActor(arpActor)
    {
    }

    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>& arInstance,
        bool& abRemove) const
    {
        abRemove = false;
        if (arInstance && arInstance->ContainsCharacterRefr(rhRef, false))
        {
            if (arInstance->uiActiveCount != 0)
            {
                --arInstance->uiActiveCount;
            }
            if (rpActor)
            {
                arInstance->RevertActorForSyncAnim(*rpActor);
            }
            if (!rpActor || !arInstance->IsActorFlaggedforEarlyExit(*rpActor))
            {
                DAT_145a588b8.Add(arInstance);
                abRemove = true;
            }
        }
        return BSContainer::kContinue;
    }

private:
    RemoveAnimationPredicate& operator=(const RemoveAnimationPredicate&);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhRef;
    Actor*& rpActor;
};

// src: PC_PDB_2019 0x140811bc0
void BGSSynchronizedAnimationManager::RemoveScenesContainingReference(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    ScopedSyncAnimMemContext kMemContext(0x73);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(SynchAnimALock);
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, sprefr);
    if (sprefr)
    {
        Actor* pactor = (sprefr->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sprefr)) : 0;
        RemoveAnimationPredicate kPred(ahRef, pactor);
        CurrentSynchAnimA.ConditionalRemove(kPred, false);
    }
}
}   // namespace f4m_140811bc0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140811fe0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140811fe0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the invalid handle

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(DAT_1438cce04) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
	{
		if (arOther.pObject)
			_InterlockedIncrement((long*)&arOther.pObject->uiRefCount);
	}
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	T* QData() { return static_cast<T*>(this->data); }
	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }

	unsigned int AddUninitializedItem()
	{
		unsigned int uiCapacity = this->capacity;
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, uiCapacity, sizeof(T));
	}
	unsigned int Add(const T& arItem)
	{
		unsigned int uiIndex = AddUninitializedItem();
		if (uiIndex != (unsigned int)-1)
			new (QData() + uiIndex) T(arItem);
		return uiIndex;
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Only the intrusive reference count (+0x08) is known.
class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);

	void* pVTable_140811fe0;   // 00
	unsigned int uiRefCount;   // 08
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool GetScenesForReference(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >& arCurSceneA) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811fe0
bool BGSSynchronizedAnimationManager::GetScenesForReference(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >& arCurSceneA) const
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, false)) {
			arCurSceneA.Add(*pIter);
			bFound = true;
		}
	}
	return bFound;
}
}   // namespace f4m_140811fe0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
