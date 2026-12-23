// src/f4staging/f4blk_141600000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x14160b0a0
namespace f4m_14160b0a0 {
// BSTArrayBase constructor, destructor, and reserve operation.
extern void FUN_141b10d00(BSTArrayBase* array);
extern void FUN_141b10fc0(BSTArrayBase* array);
extern bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                         uint32_t capacity, uint32_t elementSize);

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;
};

class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void Update();
    virtual void Reset();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* pointer) {
        if (pointer && pointer->DecRefCount() == 0)
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCount::Release(pointer); }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    const T& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t initialCapacity) {
        FUN_141b10d00(this);
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        FUN_141b10d50(this, allocator, initialCapacity, sizeof(T));
    }

    ~BSTArray() {
        T* item = GetData();
        if (item) {
            DestructItems(item, size);
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return GetData()[index]; }
    BSTArrayIterator<T> begin() {
        T* first = GetData();
        if (size == 0) {
            first = nullptr;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() {
        if (size == 0) {
            return BSTArrayIterator<T>(nullptr);
        }
        return BSTArrayIterator<T>(GetData() + size);
    }
    void Remove(uint32_t index, uint32_t count);

private:
    static void DestructItems(T* item, uint32_t count) {
        if (count != 0) {
            size_t remaining = count;
            do {
                item->~T();
                ++item;
            } while (--remaining != 0);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t initialCapacity) : BSTArray<T, BSScrapArrayAllocator>(initialCapacity) {}
};

class BSAnimationGraphManager {
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* GetManager() const {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedManager & ~uintptr_t(1));
        }

        bool UsesSharedChannels() const { return (taggedManager & 1) != 0; }

    private:
        uintptr_t taggedManager;
    };

    typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

    template <class Allocator>
    bool RemoveDependentManagerHelper(const ManagerPtr& manager, const BSTArray<ChannelPtr, Allocator>& channels);

    template <class Allocator>
    void UnregisterChannels(const BSTArray<ChannelPtr, Allocator>& channels, BSScrapArray<ChannelPtr>& removedChannels);

    unsigned char beforeDependentManagers[0x58];
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> dependentManagers;
    unsigned char beforeChannelLock[0x58];
    BSSpinLock channelLock;
    BSSpinLock dependentManagersLock;

public:
    // src: PC_PDB_2019 0x14160b4e0
    template <class Allocator>
    void ResetChannelArray(BSTArray<ChannelPtr, Allocator>& channels) {
        for (auto it = channels.begin(), end = channels.end(); it != end; ++it) {
            (*it)->Reset();
        }
    }
};

// src: PC_PDB_2019 0x14160b0a0
template <>
bool BSAnimationGraphManager::RemoveDependentManagerHelper<BSScrapArrayAllocator>(
    const ManagerPtr& manager, const BSTArray<ChannelPtr, BSScrapArrayAllocator>& channels) {
    BSAutoLock<BSSpinLock> guard(dependentManagersLock);

    const uint32_t notFound = uint32_t(-1);
    typedef BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> ManagerArray;
    ManagerArray& managers = dependentManagers;
    uint32_t index = notFound;
    const uint32_t count = managers.GetSize();
    for (uint32_t i = 0; i < count && index == notFound; ++i) {
        if (manager.get() == managers[i].GetManager()) {
            index = i;
        }
    }

    bool removed = false;
    if (index != notFound) {
        const bool unregister = managers[index].UsesSharedChannels();
        managers.Remove(index, 1);
        if (unregister) {
            BSAutoLock<BSSpinLock> channelGuard(manager->channelLock);
            BSScrapArray<ChannelPtr> removedChannels(channels.GetSize());
            manager->UnregisterChannels(channels, removedChannels);
            ResetChannelArray(removedChannels);
        }
        removed = true;
    }
    return removed;
}
}   // namespace f4m_14160b0a0

// @f4 0x14160b2c0
namespace f4m_14160b2c0 {
// src: RTTI (BSAnimationGraphChannel, reference counted through BSIntrusiveRefCounted at +8)
class BSAnimationGraphChannel
{
public:
    virtual ~BSAnimationGraphChannel();
    virtual void Unk01();
    virtual void Unk02();

    volatile long uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes: pPtr)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0) {
            delete pObject;
        }
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    void Deallocate();

    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

void FUN_141b10d00(BSTArrayBase* apArray) throw();                     // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(BSTArrayBase* apArray) throw();                     // BSTArrayBase::~BSTArrayBase
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arFunctor,
                   uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve

// src: PC_PDB_2019 (BSScrapArray<T>: BSScrapArrayAllocator at +0, BSTArrayBase at +0x18)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    explicit BSScrapArray(uint32_t auiCount)
    {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        FUN_141b10d50(this, kFunctor, auiCount, sizeof(T));
    }

    ~BSScrapArray()
    {
        T* pItems = static_cast<T*>(pData);
        if (pItems) {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        T* pEntry;
    };

    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(pData)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(pData) + size); }
};

class BSAnimationGraphManager;

// src: PC_PDB_2019 (BSAnimationGraphManager::DependentManagerSmartPtr: the manager pointer, bit 0 = owned)
struct DependentManagerSmartPtr
{
    BSAnimationGraphManager* Get() const { return reinterpret_cast<BSAnimationGraphManager*>(uiData & ~static_cast<uintptr_t>(1)); }
    bool IsOwned() const { return (uiData & 1) != 0; }
    bool operator==(const BSTSmartPointer<BSAnimationGraphManager>& arManager) const { return arManager.pPtr == Get(); }

    uintptr_t uiData;
};

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
class DependentManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    DependentManagerSmartPtr& operator[](uint32_t auiIndex) const { return static_cast<DependentManagerSmartPtr*>(data)[auiIndex]; }

    uint32_t GetItemIndex(const BSTSmartPointer<BSAnimationGraphManager>& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (static_cast<DependentManagerSmartPtr*>(data)[i] == arItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    void FUN_14160d9b0(uint32_t auiIndex, uint32_t auiCount);   // Remove
};

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator>
class ChannelArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

typedef BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel> > ChannelScrapArray;

// src: PC_PDB_2019 (class layout of BSAnimationGraphManager, 0xE0 bytes)
class BSAnimationGraphManager
{
public:
    bool FUN_14160b2c0(const BSTSmartPointer<BSAnimationGraphManager>& aspGraphManager, const ChannelArray& arChannelsToUnlink);
    void FUN_14160b880(const ChannelArray& arChannels, ChannelScrapArray& arRestoredChannels);   // UnregisterChannels

    void* pEventSinkVtbl;
    uint32_t uiRefCount;
    uint8_t spBoundChannelA[0x18];
    uint8_t spBumpedChannelA[0x18];
    uint8_t spGraphA[0x18];
    DependentManagerArray spSubManagersA;
    uint8_t EventQueueA[0x18];
    uint8_t VariableCache[0x40];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x14160b2c0 (BSAnimationGraphManager::RemoveDependentManagerHelper<BSTArrayHeapAllocator>)
bool BSAnimationGraphManager::FUN_14160b2c0(const BSTSmartPointer<BSAnimationGraphManager>& aspGraphManager, const ChannelArray& arChannelsToUnlink)
{
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);

    uint32_t uiIndex = spSubManagersA.GetItemIndex(aspGraphManager);
    bool bResult = false;
    if (uiIndex != 0xFFFFFFFF) {
        bool bOwned = spSubManagersA[uiIndex].IsOwned();
        spSubManagersA.FUN_14160d9b0(uiIndex, 1);
        if (bOwned) {
            BSAutoLock<BSSpinLock> kUpdateLock(aspGraphManager->slUpdateLock);
            ChannelScrapArray restoredChannelA(arChannelsToUnlink.size);
            aspGraphManager->FUN_14160b880(arChannelsToUnlink, restoredChannelA);
            for (BSTSmartPointer<BSAnimationGraphChannel>& spChannel : restoredChannelA) {
                spChannel->Unk02();
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_14160b2c0

// @f4 0x14160b600
namespace f4m_14160b600 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A channel of an animation graph, reference counted at 0x08.  src: PC_PDB_2019 (BSAnimationGraphChannel layout)
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();

    uint32_t uiRefCount;
    const BSFixedString ChannelName;
    uint32_t iValue;
};

// A counted reference to a channel.  src: PC_PDB_2019 (BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>)
class Unknown14160b600ChannelPtr {
public:
    Unknown14160b600ChannelPtr(const Unknown14160b600ChannelPtr& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&aRhs.pPtr->uiRefCount));
        }
    }
    ~Unknown14160b600ChannelPtr()
    {
        BSAnimationGraphChannel* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    BSAnimationGraphChannel* operator->() const { return pPtr; }
    operator BSAnimationGraphChannel*() const { return pPtr; }

    BSAnimationGraphChannel* pPtr;
};

// `anonymous namespace'::ChannelFindFunctor: whether the channel has the name.  src: PC_PDB_2019 0x141609690
bool FUN_141609690(Unknown14160b600ChannelPtr aspChannel, const BSFixedString& arName);

// A BSTArrayAllocatorFunctor<...>, its vtable set by hand.
struct Unknown14160b600HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14160b600ScrapAllocator {
    void* pHeap;
    void* data;
    uint32_t capacity;
};

struct Unknown14160b600ScrapFunctor {
    const void* const* vtable;
    Unknown14160b600ScrapAllocator* allocator;
};

// A BSTArray of channel references on the heap allocator.
class Unknown14160b600HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14160b600ChannelPtr& operator[](uint32_t auiIndex) { return static_cast<Unknown14160b600ChannelPtr*>(data)[auiIndex]; }

    // src: f4decomp_symbols.json (BSTArray<BSTSmartPointer<BSAnimationGraphChannel,...>,BSTArrayHeapAllocator>::Remove)
    void FUN_14160d8c0(uint32_t auiIndex, uint32_t auiCount);

    void Add(const Unknown14160b600ChannelPtr& aItem)
    {
        Unknown14160b600HeapFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b600ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b600ChannelPtr* pSlot = static_cast<Unknown14160b600ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b600ChannelPtr(aItem);
            }
        }
    }

    uint32_t Find(bool (*aFunc)(Unknown14160b600ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    uint32_t ReverseFind(bool (*aFunc)(Unknown14160b600ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = size - 1; i != 0xffffffff && uiIndex == 0xffffffff; --i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

// A BSScrapArray of channel references.
class Unknown14160b600ScrapArray : public Unknown14160b600ScrapAllocator, public BSTArrayBase {
public:
    const Unknown14160b600ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown14160b600ChannelPtr*>(data)[auiIndex]; }

    void Add(const Unknown14160b600ChannelPtr& aItem)
    {
        Unknown14160b600ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b600ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b600ChannelPtr* pSlot = static_cast<Unknown14160b600ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b600ChannelPtr(aItem);
            }
        }
    }
};

// src: PC_PDB_2019 BSAnimationGraphManager (layout up to spBumpedChannelA)
class BSAnimationGraphManager {
public:
    virtual void Unk00();

    // Takes the given channels out of the bound channels and binds again the bumped channels of the same name.
    // src: PC_PDB_2019 0x14160b600 (UnregisterChannels<BSScrapArrayAllocator>)
    void FUN_14160b600(const Unknown14160b600ScrapArray& aspGraphChanA, Unknown14160b600ScrapArray& arRestoredChanA);

    uint32_t uiRefCount;
    Unknown14160b600HeapArray spBoundChannelA;
    Unknown14160b600HeapArray spBumpedChannelA;
};

void BSAnimationGraphManager::FUN_14160b600(const Unknown14160b600ScrapArray& aspGraphChanA, Unknown14160b600ScrapArray& arRestoredChanA)
{
    for (uint32_t i = 0; i < aspGraphChanA.size; ++i) {
        if (aspGraphChanA[i]) {
            uint32_t uiIndex = spBoundChannelA.Find(FUN_141609690, aspGraphChanA[i]->ChannelName);
            if (uiIndex != 0xffffffff) {
                spBoundChannelA.FUN_14160d8c0(uiIndex, 1);
                uint32_t uiBumped = spBumpedChannelA.ReverseFind(FUN_141609690, aspGraphChanA[i]->ChannelName);
                if (uiBumped != 0xffffffff) {
                    Unknown14160b600ChannelPtr spChannel(spBumpedChannelA[uiBumped]);
                    spBumpedChannelA.FUN_14160d8c0(uiBumped, 1);
                    spBoundChannelA.Add(spChannel);
                    arRestoredChanA.Add(spChannel);
                }
            }
        }
    }
}
}   // namespace f4m_14160b600

// @f4 0x14160b880
namespace f4m_14160b880 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A channel of an animation graph, reference counted at 0x08.  src: PC_PDB_2019 (BSAnimationGraphChannel layout)
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();

    uint32_t uiRefCount;
    const BSFixedString ChannelName;
    uint32_t iValue;
};

// A counted reference to a channel.  src: PC_PDB_2019 (BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>)
class Unknown14160b880ChannelPtr {
public:
    Unknown14160b880ChannelPtr(const Unknown14160b880ChannelPtr& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&aRhs.pPtr->uiRefCount));
        }
    }
    ~Unknown14160b880ChannelPtr()
    {
        BSAnimationGraphChannel* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    BSAnimationGraphChannel* operator->() const { return pPtr; }
    operator BSAnimationGraphChannel*() const { return pPtr; }

    BSAnimationGraphChannel* pPtr;
};

// `anonymous namespace'::ChannelFindFunctor: whether the channel has the name.  src: PC_PDB_2019 0x141609690
bool FUN_141609690(Unknown14160b880ChannelPtr aspChannel, const BSFixedString& arName);

// A BSTArrayAllocatorFunctor<...>, its vtable set by hand.
struct Unknown14160b880HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14160b880ScrapAllocator {
    void* pHeap;
    void* data;
    uint32_t capacity;
};

struct Unknown14160b880ScrapFunctor {
    const void* const* vtable;
    Unknown14160b880ScrapAllocator* allocator;
};

// A BSTArray of channel references on the heap allocator.
class Unknown14160b880HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14160b880ChannelPtr& operator[](uint32_t auiIndex) { return static_cast<Unknown14160b880ChannelPtr*>(data)[auiIndex]; }
    const Unknown14160b880ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown14160b880ChannelPtr*>(data)[auiIndex]; }

    // src: f4decomp_symbols.json (BSTArray<BSTSmartPointer<BSAnimationGraphChannel,...>,BSTArrayHeapAllocator>::Remove)
    void FUN_14160d8c0(uint32_t auiIndex, uint32_t auiCount);

    void Add(const Unknown14160b880ChannelPtr& aItem)
    {
        Unknown14160b880HeapFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b880ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b880ChannelPtr* pSlot = static_cast<Unknown14160b880ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b880ChannelPtr(aItem);
            }
        }
    }

    uint32_t Find(bool (*aFunc)(Unknown14160b880ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    uint32_t ReverseFind(bool (*aFunc)(Unknown14160b880ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = size - 1; i != 0xffffffff && uiIndex == 0xffffffff; --i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

// A BSScrapArray of channel references.
class Unknown14160b880ScrapArray : public Unknown14160b880ScrapAllocator, public BSTArrayBase {
public:
    const Unknown14160b880ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown14160b880ChannelPtr*>(data)[auiIndex]; }

    void Add(const Unknown14160b880ChannelPtr& aItem)
    {
        Unknown14160b880ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b880ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b880ChannelPtr* pSlot = static_cast<Unknown14160b880ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b880ChannelPtr(aItem);
            }
        }
    }
};

// src: PC_PDB_2019 BSAnimationGraphManager (layout up to spBumpedChannelA)
class BSAnimationGraphManager {
public:
    virtual void Unk00();

    // Takes the given channels out of the bound channels and binds again the bumped channels of the same name.
    // src: PC_PDB_2019 0x14160b880 (UnregisterChannels<BSTArrayHeapAllocator>)
    void FUN_14160b880(const Unknown14160b880HeapArray& aspGraphChanA, Unknown14160b880ScrapArray& arRestoredChanA);

    uint32_t uiRefCount;
    Unknown14160b880HeapArray spBoundChannelA;
    Unknown14160b880HeapArray spBumpedChannelA;
};

void BSAnimationGraphManager::FUN_14160b880(const Unknown14160b880HeapArray& aspGraphChanA, Unknown14160b880ScrapArray& arRestoredChanA)
{
    for (uint32_t i = 0; i < aspGraphChanA.size; ++i) {
        if (aspGraphChanA[i]) {
            uint32_t uiIndex = spBoundChannelA.Find(FUN_141609690, aspGraphChanA[i]->ChannelName);
            if (uiIndex != 0xffffffff) {
                spBoundChannelA.FUN_14160d8c0(uiIndex, 1);
                uint32_t uiBumped = spBumpedChannelA.ReverseFind(FUN_141609690, aspGraphChanA[i]->ChannelName);
                if (uiBumped != 0xffffffff) {
                    Unknown14160b880ChannelPtr spChannel(spBumpedChannelA[uiBumped]);
                    spBumpedChannelA.FUN_14160d8c0(uiBumped, 1);
                    spBoundChannelA.Add(spChannel);
                    arRestoredChanA.Add(spChannel);
                }
            }
        }
    }
}
}   // namespace f4m_14160b880

// @f4 0x14160bb00
namespace f4m_14160bb00 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct BSActiveGraphIfInactiveEvent {
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

class BShkbAnimationGraph {
public:
    uint64_t vtable;                                                    // 00
    uint64_t refCount;                                                  // 08
    BSTEventSource<BSActiveGraphIfInactiveEvent> ActiveGraphIfInactiveEventSource; // 10
};

// src: PC_PDB_2019 0x14160bb00
class BSAnimationGraphManager {
public:
    template <class Functor>
    void VisitActiveGraph(const Functor& arFunctorC) const;

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BShkbAnimationGraph* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    mutable BSSpinLock slUpdateLock;    // c8
    mutable BSSpinLock slDependentManagerLock; // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

// The lambda: tells the active graph that it is active again.
struct NotifyActiveGraphIfInactive {
    void operator()(BShkbAnimationGraph* apGraph) const
    {
        BSActiveGraphIfInactiveEvent event;
        apGraph->ActiveGraphIfInactiveEventSource.Notify(event);
    }
};

template <class Functor>
void BSAnimationGraphManager::VisitActiveGraph(const Functor& arFunctorC) const
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    if (uiActiveGraph < spGraphSize) {
        BShkbAnimationGraph* const* graphs = (spGraphCapacity & 0x80000000) ? &spGraphData : (BShkbAnimationGraph* const*)spGraphData;
        arFunctorC(graphs[uiActiveGraph]);
    }
}

template void BSAnimationGraphManager::VisitActiveGraph<NotifyActiveGraphIfInactive>(const NotifyActiveGraphIfInactive&) const;
}   // namespace f4m_14160bb00
