// src/f4staging/f4blk_1407e0000_d_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <type_traits>

// @f4 0x1407ed0b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407ed0b0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: reasoned name for the empty name fallback.
extern "C" const char DAT_142c4bb83[];

namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& checksum, unsigned int value, unsigned int seed);
}

// src: PC_PDB_2019, string policy and Set declaration.
class DynamicMemoryManagementPol;

template <class Char, int Capacity, class Policy>
class BSStringT {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}

    void Initialize(const Char* text)
    {
        data = nullptr;
        length = 0;
        capacity = 0;
        Set(text, 0);
    }

    bool Set(const Char* text, size_t length);

    Char* data;
    unsigned short length;
    unsigned short capacity;
};

class BGSStoryEventMember;
class BGSStoryEvent;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x1407edef0
    unsigned int Add(T&& item)
    {
        unsigned int index;
        T* entry;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = this->AddUninitialized(allocator, this->capacity, sizeof(T));
            entry = &static_cast<T*>(this->data)[index];
        }
        new (entry) T(item);
        return index;
    }
};

// src: PC_PDB_2019, registered event type and copy constructor.
// Member names describe the event ID, member definitions, display name, and dispatch mode.
class BGSRegisteredStoryEvent {
public:
    BGSRegisteredStoryEvent(unsigned int id, BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* members,
                            const char* name, bool immediate)
        : eventID(id), memberArray(members), eventName(), immediate(immediate)
    {
        eventName.Set(name, 0);
    }

    unsigned int eventID;
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* memberArray;
    BSStringT<char, -1, DynamicMemoryManagementPol> eventName;
    bool immediate;
};

// src: PC_PDB_2019, scatter table names from the SetAt and Rehash declarations.
// Field names describe the capacity, free entries, sentinel and allocated table.
struct BSTScatterTableDefaultKVStorage;
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_policy;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::allocator_type Allocator;

    void Rehash();

    size_t allocationSize;
    Allocator allocator;

public:
    void SetAt(unsigned int hash, const typename Traits::key_type& key, const typename Traits::mapped_type& value)
    {
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        while (!Kernel::SetAt(allocator.entries, hash, key, value, previousValue))
            Rehash();
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                              8> > Table;
};

template <class Key, class Value, template <class, class> class Policy>
class BSTHashMap {
    size_t initialCapacity;
    typename Policy<Key, Value>::Table table;

public:
    void SetAt(unsigned int hash, const Key& key, const Value& value)
    {
        table.SetAt(hash, key, value);
    }
};

class BGSStoryEventManager {
public:
    unsigned int RegisterEvent(const char* apName, const char* apUniqueID,
                               BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* apMemberArray, bool abImmediate);

private:
    // src: PC_PDB_2019, BGSStoryEventManager layout.
    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RegisteredEventIDMap;
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

// src: PC_PDB_2019 0x1407ed0b0
unsigned int BGSStoryEventManager::RegisterEvent(const char* apName, const char* apUniqueID,
                                                 BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* apMemberArray,
                                                 bool abImmediate)
{
    const unsigned int eventID = (static_cast<int>(apUniqueID[3]) << 24)
                      + (static_cast<int>(apUniqueID[2]) << 16)
                      + (static_cast<int>(apUniqueID[1]) << 8)
                      + static_cast<int>(apUniqueID[0]);

    const unsigned int uiID = eventID;
    typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> AllocatorFunctor;
    BGSRegisteredStoryEvent event(uiID, apMemberArray, apName, abImmediate);
    std::aligned_storage<sizeof(AllocatorFunctor), __alignof(AllocatorFunctor)>::type functorStorage;
    AllocatorFunctor* allocator = new (&functorStorage) AllocatorFunctor(&RegisteredEventArray);
    const unsigned int index = RegisteredEventArray.AddUninitialized(*allocator, RegisteredEventArray.capacity,
                                                                      sizeof(BGSRegisteredStoryEvent));
    // Q14: Keep the temporary name buffer available for the copy and cleanup.
    char* nameBuffer = event.eventName.data;
    BGSRegisteredStoryEvent* entry = &static_cast<BGSRegisteredStoryEvent*>(RegisteredEventArray.data)[index];
    allocator->AllocatorFunctor::~AllocatorFunctor();

    if (entry) {
        entry->eventID = event.eventID;
        const char* name = nameBuffer ? nameBuffer : DAT_142c4bb83;
        entry->memberArray = event.memberArray;
        entry->eventName.Initialize(name);
        entry->immediate = event.immediate;
    }
    const unsigned int uiindex = index;
    if (nameBuffer)
        MemoryManager::Instance().Deallocate(nameBuffer, false);
    const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(eventID);
    RegisteredEventIDMap.SetAt(hash, uiID, uiindex);
    return index;
}
}   // namespace f4m_1407ed0b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
