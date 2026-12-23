// src/f4staging/f4blk_140230000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14023f150
namespace f4m_14023f150 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// shared end-of-chain marker of the scatter tables
extern char DAT_1436dc3a0[];

struct BSTScatterTableDefaultKVStorage {
};

struct BSTSetKeyValuePolicy {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    void SetValue(const V& value) { second = value; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        second = value;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

// a set entry holds only the key
template <class K>
struct BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    void SetValue(const K&) {}
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const K&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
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
    BSTScatterTableHeapAllocator() {}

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

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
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
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                --lastFree;
                lastFree &= size - 1;
                Entry* entry = &table[lastFree];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14022a800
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
                current->SetValue(value);
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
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

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(DAT_1436dc3a0)) { this->entries = 0; }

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

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray {
public:
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

class BSTArrayHeapAllocator;

namespace PowerUtils {

// one edge of the power grid: the node it leads to and the connection that carries it
struct GridConnection {
    GridConnection(unsigned int aNode, unsigned int aConnection) : uiNode(aNode), uiConnection(aConnection) {}
    bool operator==(const GridConnection& other) const { return uiNode == other.uiNode && uiConnection == other.uiConnection; }

    unsigned int uiNode;
    unsigned int uiConnection;
};

struct GridSaveLoadData;

class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> AdjacencySet;

private:
    void AddEdgeToNode(unsigned int aFromNode, unsigned int aToNode, unsigned int aConnection);

public:
    BSTHashMap<unsigned int, AdjacencySet*, BSTDefaultScatterTable> AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    unsigned int LoadElement;
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}

// edges are hashed by their eight bytes
template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection> {
    static bool Equal(const PowerUtils::GridConnection& left, const PowerUtils::GridConnection& right) { return left == right; }
    static unsigned int Hash(const PowerUtils::GridConnection& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
        return hash;
    }
};

// src: PC_PDB_2019 0x14023f150
// Adds an edge from one node to another, creating the node's edge set on first use.
void PowerUtils::PowerGrid::AddEdgeToNode(unsigned int aFromNode, unsigned int aToNode, unsigned int aConnection)
{
    AdjacencySet* padjacencySet = 0;
    if (!AdjacencyMap.GetAt(aFromNode, padjacencySet)) {
        padjacencySet = new AdjacencySet;
        AdjacencyMap.SetAt(aFromNode, padjacencySet);
    }
    if (padjacencySet)
        padjacencySet->Insert(GridConnection(aToNode, aConnection));
}
}   // namespace f4m_14023f150
