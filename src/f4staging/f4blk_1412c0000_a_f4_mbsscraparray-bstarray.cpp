// src/f4staging/f4blk_1412c0000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1412cab20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412cab20 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& asOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

extern char DAT_14380af40[];
extern "C" TESForm* FUN_140152c90(unsigned int auiFormID);

template <class T0, class T1>
struct BSTDefaultScatterTable;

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
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }
    void Clear(bool abFree);
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
    void Clear()
    {
        T* items = static_cast<T*>(QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
    __forceinline T* begin()
    {
        T* p = static_cast<T*>(data);
        if (!size)
            p = 0;
        return p;
    }
    __forceinline T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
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

namespace BSScript {
class IVMSaveLoadInterface;
class Object;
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

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;   // Q14: aligned so each read temporary gets its own stack slot, as in the game
    if (aStorage.Read(sizeof(T), &value) == 0) {
        arValue = value;
        return true;
    }
    return false;
}

namespace GameScript {
bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& auiFormID);
}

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
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static bool Equal(const BSFixedString& left, const BSFixedString& right) { return left.pData == right.pData; }
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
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

    static void NoOpFunctor(const Key& key, const Value& value);

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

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

// @f4-second-body 0x1412ced10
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

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(DAT_14380af40)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(Kernel::NoOpFunctor, true); }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    bool empty() const { return this->size - this->freeCount == 0; }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool empty() const { return table.empty(); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace GameScript {
namespace Internal {

class LatentAnimationCallback;
class AnimationEventCallback;

class CallbackList : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    CallbackList(unsigned int auiSenderFormID) : uiSenderFormID(auiSenderFormID) {}
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);
    bool IsEmpty() const { return kLatentCallbacks.size == 0 && kEventCallbacks.empty(); }

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLatentCallbacks;
    BSTHashMap<BSScript::Object*, BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventCallbacks;
};

inline void GetEventSourcePointers(unsigned int auiFormID, BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>& arSources)
{
    arSources.Clear();
    TESForm* pform = FUN_140152c90(auiFormID);
    if (pform && pform->IsReference()) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        static_cast<TESObjectREFR*>(pform)->GetAnimationGraphManagerImpl(spmanager);
        if (spmanager.pPtr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> functor(arSources);
            spmanager->ForEachAnimationGraph(functor);
        }
    }
}

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arGraphUnloaded, bool& arDataValid);

    unsigned int uiFormID;
    BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kCallbackList;
};

}
}

// src: PC_PDB_2019 0x1412cab20
bool GameScript::Internal::AnimationCallbacks::Load(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arGraphUnloaded, bool& arDataValid)
{
    bool bRead = ReadFormIDFromSave(aStorage, uiFormID);
    arGraphUnloaded = false;
    unsigned int uiCount = 0;
    bool bResult = bRead && ReadValue(aStorage, uiCount);

    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount> spcallbackList;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (!bResult)
            break;
        spcallbackList = new CallbackList(uiFormID);
        bResult = spcallbackList->Load(aSaveLoadInterface, aStorage, arDataValid);
        if (bResult && !spcallbackList->IsEmpty())
            kCallbackList.SetAt(spcallbackList->sEventName, spcallbackList);
    }

    if (bResult) {
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> sources;
        GetEventSourcePointers(uiFormID, sources);
        bool hasSources = false;
        bool& rhasSources = hasSources;   // Q14: the flag is set through a reference
        BSTEventSource<BSAnimationGraphEvent>** it = sources.begin();
        BSTEventSource<BSAnimationGraphEvent>** itEnd = sources.end();
        BSTEventSource<BSAnimationGraphEvent>**& iter = it;   // Q14: the walk goes through a reference
        for (; iter != itEnd; ++iter) {
            if (*iter) {
                rhasSources = true;
                (*iter)->RegisterSink(this);
            }
        }
        if (!hasSources)
            arGraphUnloaded = true;
    }
    return bResult;
}
}   // namespace f4m_1412cab20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
