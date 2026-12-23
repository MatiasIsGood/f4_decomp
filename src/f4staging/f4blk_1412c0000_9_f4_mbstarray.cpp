// src/f4staging/f4blk_1412c0000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1412c9950
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412c9950 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& asOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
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

namespace BSScript {
class IVMSaveLoadInterface;

class Object {
public:
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    ~Object();
    void IncRef();
    unsigned int DecRef();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};
}

namespace BSStorageDefs {
enum ErrorCode {
    kNone
};
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    BSStorageDefs::ErrorCode ReadString(BSFixedString& asString, bool abUnk) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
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
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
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

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ceb20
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
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* slot = &static_cast<T*>(this->data)[index];
            if (slot)
                new (slot) T(item);
        }
    }
};

namespace GameScript {
namespace Internal {

class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    LatentAnimationCallback() : uiEventCount(0), uiStackID(0) {}
    bool Load(const BSStorage& aStorage);

    unsigned int uiEventCount;
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};

class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    AnimationEventCallback(unsigned int auiSenderFormID, const BSFixedString& asEventName)
        : uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arValidObject);

    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject;
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
};

class CallbackList : public BSIntrusiveRefCounted {
public:
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLatentCallbacks;
    BSTHashMap<BSScript::Object*, BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventCallbacks;
};

}
}

// src: PC_PDB_2019 0x1412c9950
bool GameScript::Internal::CallbackList::Load(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arDataValid)
{
    unsigned int uiCount = 0;
    bool bResult;
    if (aStorage.ReadString(sEventName, false) == 0)
        bResult = ReadValue(aStorage, uiCount);
    else
        bResult = false;

    BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> splatentCallback;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (!bResult)
            break;
        splatentCallback = new LatentAnimationCallback();
        bResult = splatentCallback->Load(aStorage);
        if (bResult)
            kLatentCallbacks.Add(splatentCallback);
    }

    bResult = bResult && ReadValue(aStorage, uiCount);

    BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount> speventCallback;
    for (unsigned int j = 0; j < uiCount; ++j) {
        if (!bResult)
            break;
        bool validObject = true;
        speventCallback = new AnimationEventCallback(uiSenderFormID, sEventName);
        bResult = speventCallback->Load(aSaveLoadInterface, aStorage, validObject);
        bool bValid = validObject;   // Q14: copy read once after the call, as in the game
        if (bResult && bValid) {
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject;
            spObject = speventCallback->spObject;
            BSScript::Object* pKey = spObject.pPtr;
            kEventCallbacks.SetAt(pKey, speventCallback);
        }
        arDataValid = arDataValid && bValid;
    }
    return bResult;
}
}   // namespace f4m_1412c9950
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
