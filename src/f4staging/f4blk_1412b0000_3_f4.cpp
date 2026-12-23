// src/f4staging/f4blk_1412b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x1412b3220
namespace f4m_1412b3220 {
class TESObjectREFR;

extern unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned DAT_1438cce04;
extern unsigned char DAT_145adc4b8[];

extern void FUN_141b109b0(void* apLock);
extern void FUN_141b10c00(void* apLock);
extern void FUN_14000a8a0(unsigned* apHandle, TESObjectREFR* apSpeaker);
extern void FUN_1412b4030(void* apArray, TESObjectREFR** apSpeaker, bool aRemoveAll);
extern void FUN_1412b4740(void* apSource);
extern void FUN_140e3a170(void* apProcess);

class TESObjectREFR
{
public:
	char padding00[0x1a];       // 00
	unsigned char formType;     // 1a
	char padding1B[0xd];        // 1b
	unsigned refCount;          // 28
	char padding2C[0x2d4];      // 2c
	void* pObjectReference;     // 300
};

struct SubtitleInfo;
struct HUDSubtitleDisplayEvent;

class SubtitleManager
{
public:
	char singleton[8];                 // 00
	char subtitlePriorityArray[0x18];  // 08
	unsigned hCurrentSpeaker;          // 20
	char padding24[4];                 // 24
	char subtitleDisplayData[0x28];    // 28

	void HideSubtitle(TESObjectREFR* apSpeaker);
};

// Saves the thread-local allocation context and restores it on scope exit.
struct ContextScope
{
	int saved;
	explicit ContextScope(unsigned aContext) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = (int)aContext; }
	~ContextScope() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x1412b3220
void SubtitleManager::HideSubtitle(TESObjectREFR* apSpeaker)
{
	ContextScope context(0x42);

	FUN_141b109b0(DAT_145adc4b8);

	unsigned hhideCaller;
	if (apSpeaker == nullptr || (apSpeaker->refCount & 0x3ff) != 0)
		FUN_14000a8a0(&hhideCaller, apSpeaker);
	else
		hhideCaller = DAT_1438cce04;

	TESObjectREFR* apSpeakera = reinterpret_cast<TESObjectREFR*>(&hhideCaller);
	FUN_1412b4030(subtitlePriorityArray, &apSpeakera, false);

	if (hCurrentSpeaker == hhideCaller)
	{
		FUN_1412b4740(subtitleDisplayData);

		TESObjectREFR* speaker = (apSpeaker->formType == 0x41) ? apSpeaker : nullptr;
		if (speaker != nullptr && apSpeaker->pObjectReference != nullptr)
			FUN_140e3a170(apSpeaker->pObjectReference);

		hCurrentSpeaker = DAT_1438cce04;
	}

	FUN_141b10c00(DAT_145adc4b8);
}
}   // namespace f4m_1412b3220

// @f4 0x1412b3310
namespace f4m_1412b3310 {
// src: PC_PDB_2019 0x1412b3310
// void SubtitleManager::KillSubtitles() (Game/Interface/SubtitleManager.cpp): in the subtitle memory context and under
// the subtitle lock, clears the displayed subtitle, drops every queued subtitle and forgets the current speaker.

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock DAT_145adc4b8;   // the subtitle lock
extern uint32_t DAT_1438cce04;          // the null pointer-handle value

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
struct ObjectRefHandle
{
    uint32_t uiHandle;   // 00
};

// src: PC_PDB_2019 (SubtitleInfo)
struct SubtitleInfo
{
    ObjectRefHandle hSpeaker;    // 00
    BSFixedStringCS Subtitle;    // 08
    float fTargetDistance;       // 10
    bool bForceDisplay;          // 14
    char unk15[0x20 - 0x15];
};

// src: PC_PDB_2019 (BSTValueEventSource<HUDSubtitleDisplayEvent>, reduced)
class HUDSubtitleDisplayEvent;
template <class Event>
class BSTValueEventSource
{
public:
    void ClearValueIfHasValue();

    void* pSinks;   // 00 (the event source's sink array comes first)
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data) {
            unsigned int count = this->size;
            T* items = (T*)this->data;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019
class SubtitleManager
{
public:
    void KillSubtitles();

    void* pSingletonPad;                                                 // 00
    BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitlePriorityArray; // 08
    ObjectRefHandle hCurrentSpeaker;                                     // 20
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;    // 28
};

void SubtitleManager::KillSubtitles()
{
    MemoryContextScope scope(0x42);
    BSAutoWriteLock locker(&DAT_145adc4b8);
    SubtitleDisplayData.ClearValueIfHasValue();
    SubtitlePriorityArray.Clear();
    hCurrentSpeaker.uiHandle = DAT_1438cce04;
}
}   // namespace f4m_1412b3310

// @f4 0x1412b3750
namespace f4m_1412b3750 {
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
extern BSReadWriteLock DAT_145adc4b8;

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
    float GetDistanceSquared(const BGSWorldLocation&) const;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};
extern TESObjectREFR* DAT_145aa4388;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:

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
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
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

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class BSFixedStringCS { BSStringPool::Entry* pData; };
struct SubtitleInfo {
    BSPointerHandle<TESObjectREFR> hSpeaker; // name inferred
    BSFixedStringCS text; // name inferred
    uint64_t uiUnknown10; // meaning unknown
    int priority; // name inferred
    float distanceSquared; // name inferred
};

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pEntry = rhs.pEntry;
        return *this;
    }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* pEntry;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return !size ? 0 : GetData(); }
    iterator end() const { return !size ? 0 : GetData() + size; }
    void Remove(unsigned int, unsigned int);
    iterator RemoveAt(iterator pos) {
        unsigned int index = static_cast<unsigned int>(pos.pEntry - GetData());
        Remove(index, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + index);
    }
};
template<class E> class BSTValueRequestEvent;
template<class E> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class HUDSubtitleDisplayEvent;
template<class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    void ClearValueIfHasValue();
};
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
protected:
    void ApplyDistanceCheck();
    BSTArray<SubtitleInfo> SubtitlePriorityArray;
    BSPointerHandle<TESObjectREFR> hCurrentSpeaker;
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;
};

// src: PC_PDB_2019 0x1412b3750
void SubtitleManager::ApplyDistanceCheck()
{
    DAT_145adc4b8.LockForWrite();
    for (BSTArrayIterator<SubtitleInfo> iter = SubtitlePriorityArray.begin();
         iter.pEntry != SubtitlePriorityArray.end().pEntry; ) {
        NiPointer<TESObjectREFR> spspeaker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(iter.pEntry->hSpeaker, spspeaker);
        TESObjectREFR* speaker = spspeaker.m_pObject;
        bool removeSpeaker = false;
        if (speaker) {
            bool disabled = (speaker->iFormFlags >> 11) & 1;
            bool deleted = (speaker->iFormFlags >> 5) & 1;
            removeSpeaker = disabled || deleted;
        }
        if (!removeSpeaker) {
            if (speaker)
                iter.pEntry->distanceSquared = speaker->GetWorldLocation().GetDistanceSquared(DAT_145aa4388->GetWorldLocation());
            else
                iter.pEntry->distanceSquared = FLT_MAX;
            ++iter;
        } else {
            if (iter.pEntry->hSpeaker.uiHandle == hCurrentSpeaker.uiHandle) {
                SubtitleDisplayData.ClearValueIfHasValue();
                hCurrentSpeaker = DAT_1438cce04;
            }
            iter = SubtitlePriorityArray.RemoveAt(iter);
        }
    }
    DAT_145adc4b8.UnlockWrite();
}
}   // namespace f4m_1412b3750
