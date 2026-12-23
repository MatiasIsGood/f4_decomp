// src/f4staging/f4blk_141340000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413410e0
namespace f4m_1413410e0 {
// Destroys the scatter table that maps latent pathing requests to their script callbacks: releases every used
// entry, returns the entry block to the engine heap and empties the table.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f6b0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    uint32_t DecRef()
    {
        return _InterlockedDecrement(&refCount);
    }

    long refCount;
};

namespace BSScript {

// src: PC_PDB_2019 (class name)
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

}  // namespace BSScript

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pointer;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    T* pointer;
};

namespace GameScript {
namespace Internal {

// Resumes the script stack that is waiting for a pathing request.  src: PC_PDB_2019 (class name)
class LatentPathingCallback {
public:
    uint32_t stackID;                                 // src: reasoned name
    BSTSmartPointer<BSScript::IVirtualMachine> vm;    // src: reasoned name
};

}  // namespace Internal
}  // namespace GameScript

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019 (class name)
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* entries) { MemoryManager::Instance().Deallocate(entries, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Allocator AllocatorType;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    // src: PC_PDB_2019 (symbol name)
    static void NoOpFunctor(const KeyType& key, const ValueType& value);

    uint32_t unk00;
    uint32_t capacity;          // src: reasoned name
    uint32_t free;              // src: reasoned name
    uint32_t lastFree;          // src: reasoned name
    const EntryType* sentinel;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType EntryType;

protected:
    ~BSTScatterTableBase();

public:
    typename Traits::AllocatorType allocator;  // src: reasoned name
    EntryType* entries;                         // src: reasoned name
};

typedef BSTScatterTableTraits<uint32_t, GameScript::Internal::LatentPathingCallback, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<
                                  uint32_t, GameScript::Internal::LatentPathingCallback,
                                  BSTScatterTableDefaultKVStorage> >,
                              8>
    LatentPathingCallbackTableTraits;

// src: PC_PDB_2019 0x1413410e0
template <>
BSTScatterTableBase<LatentPathingCallbackTableTraits>::~BSTScatterTableBase()
{
    if (entries) {
        EntryType* entry = entries;
        uint32_t count = this->capacity;
        while (count) {
            --count;
            if (entry->next) {
                NoOpFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~EntryType();
            }
            ++entry;
        }
        allocator.Deallocate(entries);
        this->capacity = 0;
        entries = 0;
    } else {
        this->capacity = 0;
    }
    this->free = this->capacity;
    this->lastFree = this->capacity;
}
}   // namespace f4m_1413410e0
