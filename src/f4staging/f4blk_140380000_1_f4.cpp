// src/f4staging/f4blk_140380000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140381630
namespace f4m_140381630 {
// src: PC_PDB_2019 0x140381630

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_1436d13e4;

struct BSTSetKeyValuePolicy {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, BSTScatterTableEntry* nextEntry)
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
    BSTScatterTableKernel() {}
    BSTScatterTableKernel(char* marker) : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<typename Traits::Entry*>(marker)) {}

    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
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
    __forceinline bool SetAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
__forceinline bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, sentinel);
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

    BSTScatterTableBase(char* marker) : Kernel(marker) { this->entries = 0; }

    __forceinline void Insert(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, functor))
            Rehash();
    }

protected:
    ~BSTScatterTableBase();

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits> {
public:
    BSTScatterTable(char* marker) : BSTScatterTableBase<Traits>(marker) {}
};

template <class K>
class BSTSet {
public:
    typedef BSTScatterTable<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > Table;

    BSTSet() : table(&DAT_1436d13e4) {}

    unsigned int size() const { return table.size - table.freeCount; }
    __forceinline void insert(const K& key) { table.Insert(key); }

    uint64_t unk00;
    Table table;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class K, class V>
struct BSTHashMapEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    BSTHashMapEntry* GetNext() const { return next; }

    K first;
    V second;
    BSTHashMapEntry* next;
};

template <class K, class V>
struct BSTHashMapTraitsLocal {
    typedef K Key;
    typedef V Value;
    typedef BSTHashMapEntry<K, V> Entry;
    typedef BSTScatterTableDefaultHashPolicy<K> Hasher;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTHashMapTraitsLocal<K, V> Traits;

    bool GetAt(const K& key, V& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Traits::Entry* entry = kernel.Find(entries, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    uint64_t unk00;
    BSTScatterTableKernel<Traits> kernel;
    uint64_t unk18;
    typename Traits::Entry* entries;
};

class TESForm {
public:
    uint64_t unk00;
    uint64_t unk08;
    unsigned int unk10;
    unsigned int iFormID;

    unsigned int GetFormID() const { return iFormID; }
};

class BGSKeyword : public TESForm {
};

class BGSLocation;

template <class T>
class BSScrapArray;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSTArray;

typedef BSTArray<BSTTuple<unsigned int, unsigned int> > KeywordArray;

class BGSLocation : public TESForm {
public:
    static void CollectLinkedLocations(const BGSLocation& arLoc, const BGSKeyword& arKey, BSScrapArray<BGSLocation*>& arOutArray);
};

struct LinkVisitor {
    BSTSet<unsigned int>* pSet;
};

struct CollectContext {
    const BGSLocation* pLoc;
    BSScrapArray<BGSLocation*>* pOutArray;
};

struct CollectVisitor {
    CollectContext* pContext;
};

void FUN_140384d40(KeywordArray* apArray, LinkVisitor& arVisitor);
void FUN_1403851a0(BSTSet<unsigned int>::Table* apTable, CollectVisitor& arVisitor);

extern BSTHashMap<unsigned int, KeywordArray*> DAT_1436e8ce0;

void BGSLocation::CollectLinkedLocations(const BGSLocation& arLoc, const BGSKeyword& arKey, BSScrapArray<BGSLocation*>& arOutArray)
{
    KeywordArray* pLinks;
    if (DAT_1436e8ce0.GetAt(arKey.GetFormID(), pLinks) && pLinks) {
        BSTSet<unsigned int> chainGang;
        chainGang.insert(arLoc.GetFormID());
        {
            // Q14: the size is read before the visitor is built
            unsigned int uiSize = chainGang.size();
            LinkVisitor kLink = {&chainGang};
            unsigned int uiCount;
            do {
                uiCount = uiSize;
                FUN_140384d40(pLinks, kLink);
                uiSize = chainGang.size();
            } while (uiSize > uiCount);
        }
        {
            CollectContext kContext = {&arLoc, &arOutArray};
            CollectVisitor kCollect = {&kContext};
            FUN_1403851a0(&chainGang.table, kCollect);
        }
    }
}
}   // namespace f4m_140381630
