// src/f4staging/f4blk_140810000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140811490
namespace f4m_140811490 {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140811490
{
    explicit BSAutoWriteLock_140811490(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_140811490() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class RefCounted_140811490
{
public:
    virtual ~RefCounted_140811490();
    volatile long refCount;     // 0x08
};

struct Predicate_140811490
{
    Predicate_140811490() throw() {}
};

void FUN_140814920(void* apArray, const Predicate_140811490& apPredicate, int aiFlags);

extern BSTArrayHeapAllocator DAT_145a588b8;
extern uint32_t DAT_145a588c8;

struct BGSSynchronizedAnimationManager
{
    void ProcessesScenes();

    char pad00[0x18];
    char CurrentSynchAnimA[0x18];       // 0x18
    BSReadWriteLock SynchAnimALock;     // 0x30
};

// src: PC_PDB_2019 0x140811490
void BGSSynchronizedAnimationManager::ProcessesScenes()
{
    BSAutoWriteLock_140811490 guard(&SynchAnimALock);
    FUN_140814920(CurrentSynchAnimA, Predicate_140811490(), 0);
    RefCounted_140811490** it = (RefCounted_140811490**)DAT_145a588b8.data;
    if (it)
    {
        if (DAT_145a588c8)
        {
            uint64_t n = DAT_145a588c8;
            do
            {
                RefCounted_140811490* p = *it;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                    delete p;
                ++it;
                --n;
            } while (n);
        }
        DAT_145a588b8.Deallocate();
        DAT_145a588c8 = 0;
    }
}
}   // namespace f4m_140811490

// @f4 0x140811540
namespace f4m_140811540 {
class BSFixedString
{
public:
    ~BSFixedString();

private:
    const char* value;
};

struct SubgraphIdentifier
{
    uint64_t value;
};

struct BGSBehaviorRootData
{
    BSFixedString behavior;
    BSFixedString root;
    SubgraphIdentifier identifier;
    bool hasDependencies;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The common array header leaves the out-of-line base lifecycle and reserve undeclared.
extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);
extern "C" bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
    unsigned int count, unsigned int elementSize);

template <class T> class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase
{
public:
    BSScrapArray() { FUN_141b10d00(this); }

    ~BSScrapArray()
    {
        if (data) {
            if (size) {
                T* items = static_cast<T*>(data);
                size_t count = size;
                do {
                    items->~T();
                    ++items;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    bool InitialReserve(unsigned int count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        return FUN_141b10d50(this, allocator, count, sizeof(T));
    }

    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }
};

static_assert(sizeof(BGSBehaviorRootData) == 0x20, "Behavior root layout");
static_assert(sizeof(BSScrapArray<BGSBehaviorRootData>) == 0x20, "Scrap array layout");

class TESObjectREFR
{
public:
    bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& roots) const
    {
        return vtable->getBehaviorRootData(this, firstPerson, roots);
    }

private:
    struct PrimaryVTable
    {
        void (*otherMethods[0x4b8 / sizeof(void*)])();
        bool (*getBehaviorRootData)(const TESObjectREFR*, bool, BSScrapArray<BGSBehaviorRootData>&);
    };
    const PrimaryVTable* vtable;
};

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

enum MemoryContext { kSynchronizedAnimationContext = 0x73 };

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = previous;
    }

private:
    unsigned int previous;
};

bool IsSyncEvent(const SubgraphIdentifier& identifier, const BSFixedString& event);

class BGSSynchronizedAnimationManager
{
public:
    bool IsSynchronizedEvent(TESObjectREFR* reference, const BSFixedString& event);
};

// src: PC_PDB_2019 0x140811540
bool BGSSynchronizedAnimationManager::IsSynchronizedEvent(TESObjectREFR* reference, const BSFixedString& event)
{
    ScopedMemoryContext context(kSynchronizedAnimationContext);
    bool synchronized = false;
    if (reference) {
        BSScrapArray<BGSBehaviorRootData> roots;
        roots.InitialReserve(5);
        reference->GetBehaviorRootData(false, roots);
        for (unsigned int i = 0; i < roots.GetSize() && !synchronized; ++i) {
            const BGSBehaviorRootData* data = roots.GetData();
            const SubgraphIdentifier BGSBehaviorRootData::* member = &BGSBehaviorRootData::identifier;
            synchronized = IsSyncEvent(data[i].*member, event);
        }
    }
    return synchronized;
}
}   // namespace f4m_140811540

// @f4 0x140811690
namespace f4m_140811690 {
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
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void GetCharacters(BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;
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
	bool FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811690
bool BGSSynchronizedAnimationManager::FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, false)) {
			(*pIter)->GetCharacters(arCharacters);
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace f4m_140811690

// @f4 0x140811750
namespace f4m_140811750 {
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

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// src: PC_PDB_2019 (class IDebugText, 8 bytes: vtable only). Only the slot used here (+0x30) is known;
// the other slots are stand-ins.
class IDebugText
{
public:
	virtual ~IDebugText();
	virtual void Unk_08();
	virtual void Unk_10();
	virtual void Unk_18();
	virtual void Unk_20();
	virtual void Unk_28();
	virtual void PrintLine(int aiIndent, int aiLines, const char* apFormat, ...);   // 30 (printf-style)
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void PrintDebugText(IDebugText& arText) const;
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
	bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR> ahRef) const;
	void PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811750
void BGSSynchronizedAnimationManager::PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	if (!CurrentSynchAnimA.IsEmpty() && (ahRef == DAT_1438cce04 || IsReferenceInSynchronizedScene(ahRef))) {
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
		for (; pIter != pEnd; ++pIter) {
			if (ahRef == DAT_1438cce04 || (*pIter)->ContainsCharacterRefr(ahRef, false)) {
				(*pIter)->PrintDebugText(arText);
				arText.PrintLine(0, 1, "");
			}
		}
	} else {
		arText.PrintLine(0, 1, "No Synchronized Animations currently active!");
	}
}
}   // namespace f4m_140811750

// @f4 0x140811920
namespace f4m_140811920 {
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
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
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
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811920
bool BGSSynchronizedAnimationManager::PlayerSwitchedBehaviorGraphs(Actor& arPlayer)
{
	bool bResult = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arPlayer.GetHandle(), false)) {
			bResult = (*pIter)->PlayerSwitchedBehaviorGraphs(arPlayer);
			break;
		}
	}
	return bResult;
}
}   // namespace f4m_140811920

// @f4 0x1408119e0
namespace f4m_1408119e0 {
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
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

// One synchronized character of an instance (0x150 bytes): only its reference handle and early-exit flag are known.
struct SyncAnimCharacter_1408119e0
{
	char pad000[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
	char pad10C[0x38];
	bool bEarlyExit;                        // 0x144 (name guessed)
	char pad145[0xB];
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);

	char pad00[0x10];
	BSTArray<SyncAnimCharacter_1408119e0> CharactersA;   // 0x10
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
	void FlagActorForEarlyExit(Actor& arActor);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x1408119e0
void BGSSynchronizedAnimationManager::FlagActorForEarlyExit(Actor& arActor)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arActor.GetHandle(), false)) {
			BSTArray<SyncAnimCharacter_1408119e0>& rCharacters = (*pIter)->CharactersA;
			BSTArray<SyncAnimCharacter_1408119e0>::iterator pCharIter = rCharacters.begin();
			BSTArray<SyncAnimCharacter_1408119e0>::iterator pCharEnd = rCharacters.end();
			for (; pCharIter != pCharEnd; ++pCharIter) {
				if (arActor.GetHandle() == pCharIter->hRef) {
					pCharIter->bEarlyExit = true;
					break;
				}
			}
		}
	}
}
}   // namespace f4m_1408119e0

// @f4 0x140811e50
namespace f4m_140811e50 {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>)
template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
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
	bool DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811e50
bool BGSSynchronizedAnimationManager::DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef)
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, true)) {
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace f4m_140811e50

// @f4 0x140811f00
namespace f4m_140811f00 {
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

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// The object the instance's lead pointer refers to: only its reference handle (+0x108) is known.
struct SyncAnimLead_140811f00
{
	char pad00[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	const BSPointerHandle<TESObjectREFR>& GetLead() const
	{
		return pLead ? pLead->hRef : static_cast<const BSPointerHandle<TESObjectREFR>&>(DAT_1438cce04);
	}

	char pad00[0x48];
	SyncAnimLead_140811f00* pLead;   // 0x48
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
	BSPointerHandle<TESObjectREFR> GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811f00
BSPointerHandle<TESObjectREFR> BGSSynchronizedAnimationManager::GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSPointerHandle<TESObjectREFR> hLead;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if (*pIter && (*pIter)->ContainsCharacterRefr(ahRef, false)) {
			hLead = (*pIter)->GetLead();
			if (hLead != DAT_1438cce04) {
				break;
			}
		}
	}
	return hLead;
}
}   // namespace f4m_140811f00
