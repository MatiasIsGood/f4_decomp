// src/f4staging/f4blk_1412c0000_b_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x1412cb710
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412cb710 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern char DAT_14380af44[];
extern "C" TESForm* FUN_140152c90(unsigned int auiFormID);

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    void Clear()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        iterator(const iterator& o) : item(o.item) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    __forceinline T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    __forceinline T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (object != pPtr) {
            T* previous = pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    void reset()
    {
        T* previous = pPtr;
        if (previous) {
            pPtr = 0;
            Manager::Release(previous);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }

    long uiRefCount;
};

template <class E>
class BSTEventSource;

template <class E>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const E& aEvent, BSTEventSource<E>* apSource) = 0;
};

template <class E>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* apSink);
};

struct BSAnimationGraphEvent;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}

namespace AnimationSystemUtils {
template <class E>
struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<E>*>& arSources) : rSources(arSources), bDone(false) {}

    BSScrapArray<BSTEventSource<E>*>& rSources;
    bool bDone;
};
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    template <class F>
    void ForEachAnimationGraph(F& arFunctor);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& aEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abUnk);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const;

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ce960
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

// @f4-second-body 0x1412ce290
template <class Traits>
template <class T>
bool BSTScatterTableKernel<Traits>::GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
{
    const Entry* entry = GetAt(table, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->second;
    return found;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(DAT_14380af44)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    unsigned int size() const { return table.size - table.freeCount; }
    bool empty() const { return size() == 0; }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace BSScript {
class IVMSaveLoadInterface;
}
class BSStorage;

namespace GameScript {
namespace Internal {

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    AnimationCallbacks() : uiFormID(0) {}
    virtual ~AnimationCallbacks();
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arGraphUnloaded, bool& arDataValid);
    virtual int ProcessEvent(const BSAnimationGraphEvent& aEvent, BSTEventSource<BSAnimationGraphEvent>* apSource);
    void ReceivedEvent(const BSFixedString& aEvent);
    unsigned int GetFormID() const { return uiFormID; }
    bool IsComplete() const { return unk10.table.size == unk10.table.freeCount; }

    unsigned int uiFormID;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> unk10;
};

}

}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

extern BSFixedString DAT_1458d5030;

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    uint64_t unk00;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), unk20(_mm_setzero_si128()), pCurrHeadPos(0), uiSize(0) {}
    ~BSTObjectArena();

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == pCurr->data + sizeof(pCurr->data)) {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            pCurr = pPage;
            pCurrAddPos = pPage->data;
            pCurrHeadPos = pCurrHeadPos ? pCurrHeadPos : pPage->data;
        }
        ++uiSize;
        char* pRet = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pRet;
    }

    void Add(const T& arValue)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    union {
        __m128i unk20;   // Q14: pAvail and pCurrAddPos, zeroed in one SSE store
        struct {
            Page* pAvail;
            char* pCurrAddPos;
        };
    };
    char* pCurrHeadPos;
    unsigned int uiSize;
};

namespace GameScript {

class AnimCallbackMgr {
private:
    bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arpCallbackObj);
    void ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arspCallbacks, const BSFixedString& aEventName);

    uint32_t unk00;
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;
public:
  bool LoadGame(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arDataValid);
};


}

// @f4-second-body 0x1412cbd10
inline void GameScript::AnimCallbackMgr::ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& aspSender, const BSFixedString& aEvent)
{
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    aspSender->ReceivedEvent(aEvent);
    if (aspSender->IsComplete()) {
        AutoMemContext context(0x12);
        unsigned int handle = aspSender->uiFormID;
        kWaitingObjects.RemoveAt(handle);
    }
}

// src: PC_PDB_2019 0x1412cb710
bool GameScript::AnimCallbackMgr::LoadGame(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arDataValid)
{
    AutoMemContext context(0x12);
    BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> unloadedCallbacks;
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    __declspec(align(8)) unsigned int uiRead;
    int iError = aStorage.Read(4, &uiRead);
    unsigned int uiCount = iError == 0 ? uiRead : 0;
    bool bResult = iError == 0;
    BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> spnewCallbacks;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (!bResult)
            break;
        bool graphUnloaded = false;
        spnewCallbacks = new Internal::AnimationCallbacks();
        bResult = spnewCallbacks->Load(aSaveLoadInterface, aStorage, graphUnloaded, arDataValid);
        if (bResult && !spnewCallbacks->unk10.empty()) {
            if (graphUnloaded) {
                ProcessAnimationEvent(spnewCallbacks, DAT_1458d5030);
                unloadedCallbacks.Add(spnewCallbacks);
            } else {
                kWaitingObjects.SetAt(spnewCallbacks->GetFormID(), spnewCallbacks);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1412cb710
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412cbe00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412cbe00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern char DAT_14380af44[];
extern "C" TESForm* FUN_140152c90(unsigned int auiFormID);

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    void Clear()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        iterator(const iterator& o) : item(o.item) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    __forceinline T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    __forceinline T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (object != previous) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    void reset()
    {
        T* previous = pPtr;
        if (previous) {
            pPtr = 0;
            Manager::Release(previous);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class E>
class BSTEventSource;

template <class E>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const E& aEvent, BSTEventSource<E>* apSource) = 0;
};

template <class E>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* apSink);
};

struct BSAnimationGraphEvent;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}

namespace AnimationSystemUtils {
template <class E>
struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<E>*>& arSources) : rSources(arSources), bDone(false) {}

    BSScrapArray<BSTEventSource<E>*>& rSources;
    bool bDone;
};
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    template <class F>
    void ForEachAnimationGraph(F& arFunctor);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& aEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abUnk);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const;

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ce960
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

// @f4-second-body 0x1412ce290
template <class Traits>
template <class T>
bool BSTScatterTableKernel<Traits>::GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
{
    const Entry* entry = GetAt(table, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->second;
    return found;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(DAT_14380af44)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace GameScript {
namespace Internal {

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    AnimationCallbacks(unsigned int auiFormID, BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>& arSources) : uiFormID(auiFormID)
    {
        for (BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator it = arSources.begin(), itEnd = arSources.end(); it != itEnd; ++it) {
            if (*it)
                (*it)->RegisterSink(this);
        }
    }
    virtual ~AnimationCallbacks();
    virtual int ProcessEvent(const BSAnimationGraphEvent& aEvent, BSTEventSource<BSAnimationGraphEvent>* apSource);

    unsigned int uiFormID;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> unk10;
};

}

class AnimCallbackMgr {
private:
    bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arpCallbackObj);

    uint32_t unk00;
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;
};

// src: PC_PDB_2019 0x1412cbe00
bool AnimCallbackMgr::GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arpCallbackObj)
{
    arpCallbackObj.reset();
    if (!kWaitingObjects.GetAt(auiFormID, arpCallbackObj) || !arpCallbackObj.pPtr) {
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> sourcesA;
        sourcesA.Clear();
        TESForm* pform = FUN_140152c90(auiFormID);
        if (pform && pform->IsReference()) {
            BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
            static_cast<TESObjectREFR*>(pform)->GetAnimationGraphManagerImpl(spmanager);
            if (spmanager.pPtr) {
                AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> functor(sourcesA);
                spmanager->ForEachAnimationGraph(functor);
            }
        }
        bool bfound = false;
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator it = sourcesA.begin();
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator itEnd = sourcesA.end();
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator& cur = it;   // Q14: the walk goes through a reference
        for (; cur != itEnd; ++cur) {
            if (*cur) {
                bfound = true;
                break;
            }
        }
        if (bfound) {
            AutoMemContext context(0x12);
            arpCallbackObj = new Internal::AnimationCallbacks(auiFormID, sourcesA);
            kWaitingObjects.SetAt(auiFormID, arpCallbackObj);
        } else {
            arpCallbackObj.reset();
        }
    }
    return arpCallbackObj.pPtr != 0;
}

}
}   // namespace f4m_1412cbe00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
