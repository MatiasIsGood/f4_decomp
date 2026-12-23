// src/f4staging/f4blk_1406a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1406a5410
namespace f4m_1406a5410 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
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

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            held->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019
class BGSAttackData : public NiRefObject {
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x1406a5410
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(BSFixedString const&, NiPointer<BGSAttackData> const&), bool freeEntries);
}   // namespace f4m_1406a5410

// @f4 0x1406a58f0
namespace f4m_1406a58f0 {
// MemoryManager::UpdateInitState (protected static).
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 08
};

class BGSAttackData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* m_pObject;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry {
    Key key;                        // 00
    T value;                        // 08
    BSTScatterTableEntry* pNext;    // 10
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
};

template <class Key, class T, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef T ValueType;
    typedef BSTScatterTableEntry<Key, T, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);

    uint32_t unk00;          // 00
    uint32_t uiSize;         // 04
    uint32_t uiFreeCount;    // 08
    uint32_t uiFreeOffset;   // 0C
    void* eolValue;          // 10
    uint64_t unk18;          // 18
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
protected:
    ~BSTScatterTableBase();

    static void FreeMemory(void* memory)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

    typename Traits::EntryType* pTable;  // 20
};

typedef BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> AttackDataEntry;
typedef BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<AttackDataEntry>, 8> AttackDataTraits;

// src: PC_PDB_2019 0x1406a58f0
template <>
BSTScatterTableBase<AttackDataTraits>::~BSTScatterTableBase()
{
    if (pTable) {
        AttackDataEntry* entry = pTable;
        uint32_t remaining = uiSize;
        while (remaining) {
            --remaining;
            if (entry->pNext) {
                NoOpFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~BSTScatterTableEntry();
            }
            ++entry;
        }
        FreeMemory(pTable);
        uiSize = 0;
        uiFreeCount = 0;
        pTable = 0;
    } else {
        uiSize = 0;
        uiFreeCount = 0;
    }
    uiFreeOffset = 0;
}
}   // namespace f4m_1406a58f0
