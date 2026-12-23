// src/f4staging/f4blk_141b20000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <cstring>
#include <new>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x141b21020
namespace f4m_141b21020 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kError_None = 0
    };

    class StreamBuffer
    {
    public:
        uint64_t uiBufferSize;
        uint8_t* pBufferStart;
        uint8_t* pCurrent;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void StorageSlot1();
    virtual void StorageSlot2();
    virtual void StorageSlot3();
    virtual void StorageSlot4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiSize, const uint8_t* const apData);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiBytesNeeded);

public:
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abWriteNull);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aVal)
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kError_None;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kError_None)
            {
                BSStorageDefs::StreamBuffer* pBuf = upStreamBuffer;
                std::memcpy(pBuf->pCurrent, &aVal, sizeof(T));
                pBuf->pCurrent += sizeof(T);
            }
        }
        else
        {
            eError = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&aVal));
        }
        return eError;
    }

    uint32_t uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

class BSInputEnableLayer
{
public:
    uint32_t uiLayerID;
    uint32_t uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    struct ConstIterator
    {
        const T* pCur;
        ConstIterator(const T* apCur) : pCur(apCur) {}
        bool operator!=(const ConstIterator& arOther) const { return pCur != arOther.pCur; }
        ConstIterator& operator++() { ++pCur; return *this; }
        const T& operator*() const { return *pCur; }
    };

    ConstIterator begin() const
    {
        return ConstIterator(this->size == 0 ? 0 : static_cast<const T*>(this->data));
    }

    ConstIterator end() const
    {
        return ConstIterator(this->size == 0 ? 0 : static_cast<const T*>(this->data) + this->size);
    }

    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }

    template <class FunctorT>
    void ForEach(FunctorT aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator endIt = end();
        for (; it != endIt; ++it)
        {
            aFunctor(*it);
        }
    }
};

struct CountUsedLayersFunctor
{
    uint32_t& ruiNumUsedLayers;
    uint32_t& ruiMaxLayerID;

    CountUsedLayersFunctor(uint32_t& aruiNum, uint32_t& aruiMax)
        : ruiNumUsedLayers(aruiNum)
        , ruiMaxLayerID(aruiMax)
    {
    }

    void operator()(const BSTSmartPointer<BSInputEnableLayer>& arWrapper) const
    {
        if (arWrapper.pObject->uiRefCount > 1)
        {
            ruiMaxLayerID = arWrapper.pObject->uiLayerID;
            ++ruiNumUsedLayers;
        }
    }
};

struct ScopedInputEnableMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedInputEnableMemContext(uint32_t auiContext)
        : uiPrevContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~ScopedInputEnableMemContext()
    {
        DAT_146a8c9c0 = uiPrevContext;
    }
};

class BSInputEnableManager
{
public:
    struct EnableLayer
    {
        bool Save(BSStorage& arkSaveBuffer) const;

        uint32_t uiUserEventFlags;
        uint32_t uiOtherEventFlags;
    };

    bool SaveGame(BSStorage& arkSaveBuffer) const;

    uint8_t aEventSourcesData[0x110];
    mutable BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint32_t uiForceEnableInputUserEventsFlags;
    uint32_t uiForceOtherInputEventsFlags;
    mutable BSSpinLock kLayerLock;
    BSTArray<EnableLayer, BSTArrayHeapAllocator> kLayers;
    BSTArray<BSTSmartPointer<BSInputEnableLayer>, BSTArrayHeapAllocator> kLayerWrappers;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kDebugNames;
    bool IsCurrentlyInSaveLoad;
};

static const uint32_t kMemContext_InputEnable = 0x56;
static const uint16_t kInputEnableSaveVersion = 1;

// src: PC_PDB_2019 0x141b21020
bool BSInputEnableManager::SaveGame(BSStorage& arkSaveBuffer) const
{
    ScopedInputEnableMemContext kMemContext(kMemContext_InputEnable);

    bool bSuccess = (arkSaveBuffer.Write<uint16_t>(kInputEnableSaveVersion) == BSStorageDefs::kError_None);
    if (bSuccess)
    {
        BSAutoLock<BSSpinLock> kLock(kLayerLock);

        uint32_t uimaxLayerID = 0;
        uint32_t uinumUsedLayers = 0;
        kLayerWrappers.ForEach(CountUsedLayersFunctor(uinumUsedLayers, uimaxLayerID));

        bSuccess = (arkSaveBuffer.Write<uint32_t>(uimaxLayerID) == BSStorageDefs::kError_None) &&
                   (arkSaveBuffer.Write<uint32_t>(uinumUsedLayers) == BSStorageDefs::kError_None);

        for (uint32_t i = 0; bSuccess && i < kLayers.size; ++i)
        {
            if (kLayerWrappers[i].pObject->uiRefCount > 1)
            {
                bool bLayerOk = (arkSaveBuffer.Write<uint32_t>(i) == BSStorageDefs::kError_None) &&
                                kLayers[i].Save(arkSaveBuffer);
                if (i < kDebugNames.size)
                {
                    bSuccess = bLayerOk &&
                               (arkSaveBuffer.WriteString(kDebugNames[i].QString(), true) == BSStorageDefs::kError_None);
                }
                else
                {
                    bSuccess = bLayerOk &&
                               (arkSaveBuffer.WriteString(BSFixedString::QEmptyString().QString(), true) == BSStorageDefs::kError_None);
                }
            }
        }
    }

    return bSuccess;
}
}   // namespace f4m_141b21020

// @f4 0x141b217d0
namespace f4m_141b217d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

// Counts the turns of a wait loop: yields the time slice for the first 10000 turns, then sleeps 1 ms per turn
struct BSSpinCount {
    BSSpinCount() : uiCount(0) {}
    void Yield()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSSpinLock::Lock as this function has it inline for the cache lock
static __forceinline void LockSpinLock(BSSpinLock& arLock)
{
    uint32_t uiThread = GetCurrentThreadId();
    if (arLock.owningThread == uiThread) {
        _InterlockedIncrement((long*)&arLock.lockCount);
    } else {
        BSSpinCount spin;
        while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0)
            spin.Yield();
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class BSInputEnableLayer {
public:
    uint32_t uiLayerID;
    uint32_t uiRefCount;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();

class BSInputEnableManager {
public:
    class EnableLayer {
    public:
        void Apply(uint32_t& arUserFlags, uint32_t& arOtherFlags) const
        {
            arUserFlags &= uiInputUserEventsFlags;
            arOtherFlags &= uiOtherInputEventsFlags;
        }

        void Reset()
        {
            uiInputUserEventsFlags = 0xFFFFFFFF;
            uiOtherInputEventsFlags = 0xFFFFFFFF;
        }

        uint32_t uiInputUserEventsFlags;
        uint32_t uiOtherInputEventsFlags;
    };

    void Revert();

    // Rebuilds the cached flags from the layers that are in use
    __forceinline void UpdateCachedFlags()
    {
        LockSpinLock(kCacheLock);
        uiForceEnableInputUserEventsFlags = 0;
        uiForceOtherInputEventsFlags = 0;
        uiCachedInputUserEventsFlags = 0xFFFFFFFF;
        uiCachedOtherInputEventsFlags = 0xFFFFFFFF;
        for (uint32_t i = 0; i < kLayers.QSize(); ++i) {
            if (kLayerWrappers[i]->uiRefCount > 1) {
                kLayers[i].Apply(uiCachedInputUserEventsFlags, uiCachedOtherInputEventsFlags);
            }
        }
        kCacheLock.Unlock();
    }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    void* unk100;
    void* unk108;
    BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint32_t uiForceEnableInputUserEventsFlags;
    uint32_t uiForceOtherInputEventsFlags;
    BSSpinLock kLayerLock;
    BSTArray<EnableLayer> kLayers;
    BSTArray<BSTSmartPointer<BSInputEnableLayer> > kLayerWrappers;
    BSTArray<BSFixedString> kDebugNames;
    bool IsCurrentlyInSaveLoad;
};

// src: PC_PDB_2019 0x141b217d0
void BSInputEnableManager::Revert()
{
    MemoryContextScope scope(0x56);
    BSAutoLock<BSSpinLock> lock(kLayerLock);
    if (kLayers.QSize() > 100) {
        kLayers.SetSize(100);
        kLayerWrappers.SetSize(100);
        if (kDebugNames.QSize() > 0)
            kDebugNames.SetSize(100);
    }
    for (uint32_t i = 0; i < kLayers.QSize(); ++i) {
        kLayers[i].Reset();
        if (i < kDebugNames.QSize()) {
            // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names
            // for it or its guard yet
            if (!(DAT_1458d4178 & 1)) {
                DAT_1458d4178 |= 1;
                new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
                atexit(FUN_142b57d10);
            }
            kDebugNames[i] = DAT_1458d4170;
        }
    }
    UpdateCachedFlags();
}
}   // namespace f4m_141b217d0

// @f4 0x141b21a30
namespace f4m_141b21a30 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    const char* pData;
};

// Holds a lock for the lifetime of the object.

class ScrapHeap;

struct BSTObjectArenaScrapAlloc {
    void Deallocate(void* apPage) const;

    ScrapHeap* pHeap;
};

// A paged arena of objects, filled at the back and emptied at the front.
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T aItems[N];
        Page* pNext;
    };

    void ReleaseFrontPage() {
        Page* pNext = pHead->pNext;
        if (pHead == pTail) {
            pReserved = nullptr;
            pFront = nullptr;
            ppTailLink = &pHead;
            pTail = nullptr;
        } else {
            pFront = pNext->aItems;
        }
        this->Deallocate(pHead);
        pHead = pNext;
    }

    void PopFront() {
        pFront->~T();
        Page* pPage = pHead;
        ++pFront;
        T* pEnd = pPage->aItems + N;
        if (pFront >= pEnd) {
            Page* pNext = pPage->pNext;
            if (pPage == pTail) {
                pReserved = nullptr;
                pFront = nullptr;
                ppTailLink = &pHead;
                pTail = nullptr;
            } else {
                pFront = pNext->aItems;
            }
            this->Deallocate(pPage);
            pHead = pNext;
        }
        --uiSize;
    }

    void Clear() {
        while (uiSize) {
            PopFront();
        }
        while (pHead) {
            ReleaseFrontPage();
        }
        ppTailLink = &pHead;
        pTail = nullptr;
        pReserved = nullptr;
        pFront = nullptr;
        while (pFreePages) {
            Page* pPage = pFreePages;
            Page* pNext = pPage->pNext;
            this->Deallocate(pPage);
            pFreePages = pNext;
        }
    }

    void Add(const T& arItem) {
        void* pMemory = Reserve();
        if (pMemory) {
            new (pMemory) T(arItem);
        }
    }

    Page* pHead;
    Page** ppTailLink;
    Page* pTail;
    Page* pFreePages;
    T* pReserved;
    T* pFront;
    uint32_t uiSize;

private:
    void* Reserve();
};

class BSInputEnableLayerOwner {
public:
    uint32_t uiUnknown0;
    uint32_t uiRefCount;
};

class BSInputEnableManager {
public:
    // One input layer's disabled events.
    struct EnableLayer {
        uint32_t uiUserEventFlags;
        uint32_t uiOtherEventFlags;
    };

    struct ActiveDisableLayerInfo {
        ActiveDisableLayerInfo(uint32_t auiLayer, const BSFixedString& arName, uint32_t auiUserEventFlags,
                               uint32_t auiOtherEventFlags)
            : uiLayerIndex(auiLayer),
              strName(arName),
              uiUserEventFlags(auiUserEventFlags),
              uiOtherEventFlags(auiOtherEventFlags) {}

        uint32_t uiLayerIndex;
        BSFixedString strName;
        uint32_t uiUserEventFlags;
        uint32_t uiOtherEventFlags;
    };

    void GetAllActiveDisables(BSTObjectArena<ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>& arDisables,
                              uint32_t& auiUserEventFlags, uint32_t& auiOtherEventFlags) const;

    uint8_t aUnknown[0x110];
    mutable BSSpinLock kEventLock;
    uint64_t uiUnknown118;
    uint32_t uiCurrentUserEventFlags;
    uint32_t uiCurrentOtherEventFlags;
    mutable BSSpinLock kLayerLock;
    BSTArray<EnableLayer> kLayers;
    BSTArray<BSInputEnableLayerOwner*> kLayerOwners;
    BSTArray<BSFixedString> kLayerNames;
};

// Lists every layer that still has an owner, with the event flags it disables, and returns the combined flags.
// src: PC_PDB_2019 0x141b21a30
void BSInputEnableManager::GetAllActiveDisables(
    BSTObjectArena<ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>& arDisables, uint32_t& auiUserEventFlags,
    uint32_t& auiOtherEventFlags) const {
    while (arDisables.uiSize) {
        arDisables.PopFront();
    }
    while (arDisables.pHead) {
        arDisables.ReleaseFrontPage();
    }
    arDisables.ppTailLink = &arDisables.pHead;
    arDisables.pTail = nullptr;
    arDisables.pReserved = nullptr;
    arDisables.pFront = nullptr;
    if (arDisables.pFreePages) {
        do {
            BSTObjectArena<ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>::Page* pNext =
                arDisables.pFreePages->pNext;
            arDisables.Deallocate(arDisables.pFreePages);
            arDisables.pFreePages = pNext;
        } while (arDisables.pFreePages);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kEventLock);
        auiUserEventFlags = uiCurrentUserEventFlags;
        auiOtherEventFlags = uiCurrentOtherEventFlags;
    }
    BSAutoLock<BSSpinLock> kLock(kLayerLock);
    for (uint32_t i = 0; i < kLayers.GetSize(); ++i) {
        if (kLayerOwners[i]->uiRefCount > 1) {
            BSFixedString strName;
            if (kLayerNames.GetSize() > i) {
                strName = kLayerNames[i];
            }
            const EnableLayer& kLayer = kLayers[i];
            ActiveDisableLayerInfo kInfo(i, strName, kLayer.uiUserEventFlags, kLayer.uiOtherEventFlags);
            arDisables.Add(kInfo);
        }
    }
}
}   // namespace f4m_141b21a30

// @f4 0x141b21d70
namespace f4m_141b21d70 {
// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class InputEnableLayerDestroyedEvent {
public:
    uint32_t uiLayer;
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class BSInputEnableManager;

// <lambda_6bafdd8240735051c835d825c7a7dc06>: the callback LayerFreed passes to NotifyLayerChanged; it captures the
// blayerFreed flag, the layer index and the manager by reference.
struct LayerFreedFunctor {
    bool& rbLayerFreed;
    unsigned int& ruiLayer;
    BSInputEnableManager* pManager;
};

class BSInputEnableManager {
public:
    // BSInputEnableManager::NotifyLayerChanged<<lambda_6bafdd8240735051c835d825c7a7dc06> >
    void FUN_141b235b0(const LayerFreedFunctor& arFunctor, bool abUnknown);

private:
    void LayerFreed(unsigned int auiLayer);

    void* pSingletonUnknown00;
    BSTEventSource<UserEventEnabledEvent> UserEventEnabledSource;
    BSTEventSource<OtherEventEnabledEvent> OtherEventEnabledSource;
    BSTEventSource<InputEnableLayerDestroyedEvent> LayerDestroyedSource;
};

// src: PC_PDB_2019 0x141b21d70
void BSInputEnableManager::LayerFreed(unsigned int auiLayer) {
    ScopedMemoryContext context(0x56);
    bool blayerFreed = false;
    LayerFreedFunctor functor = { blayerFreed, auiLayer, this };
    FUN_141b235b0(functor, false);
    if (blayerFreed) {
        InputEnableLayerDestroyedEvent event;
        event.uiLayer = auiLayer;
        LayerDestroyedSource.Notify(event);
    }
}
}   // namespace f4m_141b21d70
