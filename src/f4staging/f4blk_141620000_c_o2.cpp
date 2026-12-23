// src/f4staging/f4blk_141620000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14162c010
namespace f4m_14162c010 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void FUN_141b41e60(FixedString* string);

struct ScrapHeap;

void FUN_141b14580(ScrapHeap* heap, void* memory);

// Hash-map bucket keyed by string: key, value and the chain link (null marks a free bucket).
struct HashEntry
{
    FixedString key;
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

typedef void (*EntryDestroyer)(HashEntry* entry, void* value);

// String-keyed hash map whose buckets come from a scrap heap.
struct StringHashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeCursor;  // 0x0c
    void* sentinel;       // 0x10
    ScrapHeap* heap;      // 0x18
    HashEntry* entries;   // 0x20

    void FUN_14162c010(EntryDestroyer destroy, bool freeMemory);
};

// Destroys every used bucket and its key, optionally releases the bucket array, and resets the free list.
void StringHashMap::FUN_14162c010(EntryDestroyer destroy, bool freeMemory)
{
    HashEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                destroy(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
        }
        if (freeMemory)
        {
            FUN_141b14580(heap, entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeCursor = capacity;
}
}   // namespace f4m_14162c010

// @f4 0x14162c3b0
namespace f4m_14162c3b0 {
extern void FUN_141b41ca0(BSFixedString*);
extern void FUN_141b41d70(BSFixedString*, const BSFixedString&);
extern void FUN_141b41e60(BSFixedString*);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }
extern void FUN_141644300(void *);

template<class Key, class Value>
class BSTScrapHashMap {
public:
  void *vptr;
  struct Entry {
    Key key;
    Value value;
    Entry *next;
    void Construct(const Key &newKey, const Value &newValue, Entry *following) {
      FUN_141b41d70(&key, newKey);
      value = newValue;
      next = following;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void insert(const Key &key, const Value &value) {
    unsigned secondHash;
    BSCRC32::GenerateCRC(secondHash, reinterpret_cast<uintptr_t>(key.pData), 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          entry->Construct(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32::GenerateCRC(homeHash, reinterpret_cast<uintptr_t>(entry->key.pData), 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            slot->Construct(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->Construct(key, value, sentinel);
          }
          break;
        }
      }
      FUN_141644300(&metadata);
    }
  }
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const Key &key, const Value &value) {
    do {
      if (entry->key.pData == key.pData) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline bool find(const Key &key, Value &out) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(key.pData), 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};

class IAnimationStreamRead {
public:
  virtual ~IAnimationStreamRead();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void Read(bool &);
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void ReadString(BSFixedString &);
};



namespace {
// src: PC_PDB_2019 0x14162c3b0
template<class T>
void ReadNodeData(IAnimationStreamRead &arReadFrom, BSTScrapHashMap<BSFixedString, T> &arDataMap,
                  unsigned auiNumItems) {
  BSFixedString readDataName;
  FUN_141b41ca0(&readDataName);
  for (unsigned i = 0; i < auiNumItems; ++i) {
    T readData;
    arReadFrom.ReadString(readDataName);
    arReadFrom.Read(readData);
    T oldValue;
    arDataMap.find(readDataName, oldValue);
    arDataMap.insert(readDataName, readData);
  }
  FUN_141b41e60(&readDataName);
}
template void ReadNodeData<bool>(IAnimationStreamRead&, BSTScrapHashMap<BSFixedString, bool>&, unsigned);
}
}   // namespace f4m_14162c3b0

// @f4 0x14162c600
namespace f4m_14162c600 {
struct Item {
    uint32_t id;
    uint32_t pad;
    uint64_t key;
    uint32_t variant;
    uint32_t pad2;
};

struct ItemList {
    uint32_t flags;
    uint32_t pad;
    union {
        Item* heap;
        Item inlineItems[1];
    };
    uint32_t count;
};

void FUN_1416443d0(ItemList* list, uint32_t index, uint32_t count);

bool FUN_14162c600(ItemList* list, const Item* wanted)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < list->count && found == 0xFFFFFFFF; ++i) {
        Item* items = (list->flags & 0x80000000) ? list->inlineItems : list->heap;
        if (items[i].id == wanted->id && items[i].variant == wanted->variant && items[i].key == wanted->key)
            found = i;
    }
    if (found != 0xFFFFFFFF)
        FUN_1416443d0(list, found, 1);
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_14162c600

// @f4 0x14162c690
namespace f4m_14162c690 {
struct PairEntry_14162c690 {
    uint64_t first;     
    uint64_t second;    
};

struct PairArray_14162c690 {
    uint64_t unk00;                 
    PairEntry_14162c690* items;     
    uint64_t unk10;                 
    uint32_t size;                  
};

void FUN_141644450(PairArray_14162c690* array, uint32_t index, uint32_t count);

bool FUN_14162c690(PairArray_14162c690* array, const PairEntry_14162c690* value)
{
    uint32_t size = array->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        PairEntry_14162c690* entry = &array->items[i];
        if (entry->first == value->first && entry->second == value->second)
            index = i;
        ++i;
    }

    if (index != UINT32_MAX)
        FUN_141644450(array, index, 1);

    return index != UINT32_MAX;
}
}   // namespace f4m_14162c690

// @f4 0x14162c710
namespace f4m_14162c710 {
struct PairEntry_14162c710 {
    uint64_t first;     
    uint64_t second;    
};

struct PairArray_14162c710 {
    uint64_t unk00;                 
    PairEntry_14162c710* items;     
    uint64_t unk10;                 
    uint32_t size;                  
};

void FUN_141644450(PairArray_14162c710* array, uint32_t index, uint32_t count);

bool FUN_14162c710(PairArray_14162c710* array, const PairEntry_14162c710* value)
{
    uint32_t size = array->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        PairEntry_14162c710* entry = &array->items[i];
        if (entry->first == value->first && entry->second == value->second)
            index = i;
        ++i;
    }

    if (index != UINT32_MAX)
        FUN_141644450(array, index, 1);

    return index != UINT32_MAX;
}
}   // namespace f4m_14162c710

// @f4 0x14162c790
namespace f4m_14162c790 {
struct ScatterEntry_14162c790 {
    uint16_t key;
    uint16_t value;
    ScatterEntry_14162c790* next;

    void Set(const uint16_t& newKey, const uint16_t& newValue, ScatterEntry_14162c790* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14162c790;
extern ScatterEntry_14162c790* FUN_141641730(ScatterTable_14162c790* table, ScatterEntry_14162c790* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_14162c790 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14162c790* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool FUN_14162c790(ScatterEntry_14162c790* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable_14162c790::FUN_14162c790(ScatterEntry_14162c790* entries, uint32_t hash, const uint16_t* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14162c790* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14162c790* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14162c790* freeEntry = FUN_141641730(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14162c790* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14162c790), entry, sizeof(ScatterEntry_14162c790));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162c790

// @f4 0x14162c920
namespace f4m_14162c920 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> >, 8>
    StringShortMapTraits_t;
typedef BSTScatterTableKernel<StringShortMapTraits_t> StringShortMapKernel_t;

// src: PC_PDB_2019 0x14162c920
template bool StringShortMapKernel_t::SetAt<StringShortMapKernel_t::NoOpPreviousValueFunctor>(
    StringShortMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringShortMapKernel_t::Key& aKey, const StringShortMapKernel_t::Value& aValue,
    StringShortMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162c920

// @f4 0x14162ca90
namespace f4m_14162ca90 {
struct FixedStr_14162ca90 {
    void* pData;
};

extern "C" {
void FUN_141b41d70(FixedStr_14162ca90* dst, const FixedStr_14162ca90* src);
}

struct ScatterEntry_14162ca90;
extern "C" void FUN_14163ff40(ScatterEntry_14162ca90* dst, ScatterEntry_14162ca90* next, const FixedStr_14162ca90* key, const uint32_t* value);

struct ScatterEntry_14162ca90 {
    FixedStr_14162ca90 key;
    uint32_t value;
    ScatterEntry_14162ca90* next;

    ScatterEntry_14162ca90(ScatterEntry_14162ca90* nextEntry, const FixedStr_14162ca90& newKey, const uint32_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14162ca90;
extern ScatterEntry_14162ca90* FUN_1416417e0(ScatterTable_14162ca90* table, ScatterEntry_14162ca90* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14162ca90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14162ca90* sentinel;
    bool FUN_14162ca90(ScatterEntry_14162ca90* entries, uint32_t hash, const FixedStr_14162ca90* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14162ca90
bool ScatterTable_14162ca90::FUN_14162ca90(ScatterEntry_14162ca90* entries, uint32_t hash, const FixedStr_14162ca90* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14162ca90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14162ca90(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14162ca90* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14162ca90* freeEntry = FUN_1416417e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14162ca90* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14163ff40(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14162ca90), entry, sizeof(ScatterEntry_14162ca90));
                        home->next = freeEntry;
                        FUN_14163ff40(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162ca90

// @f4 0x14162cc00
namespace f4m_14162cc00 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry2cc00
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry2cc00* m_next;     // 10

	ScatterEntry2cc00(const BSFixedString& a_key, void* const& a_value, ScatterEntry2cc00* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_14163ff80(ScatterEntry2cc00* a_entry, ScatterEntry2cc00* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable2cc00
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry2cc00* m_eolPtr;   // 10

	ScatterEntry2cc00* FUN_141641840(ScatterEntry2cc00* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry2cc00* Find(ScatterEntry2cc00* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry2cc00* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_14162cc00(ScatterEntry2cc00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable2cc00::FUN_14162cc00(ScatterEntry2cc00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry2cc00* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry2cc00(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry2cc00* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry2cc00* freeEntry = FUN_141641840(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry2cc00* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_14163ff80(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry2cc00* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry2cc00), entry, sizeof(ScatterEntry2cc00));
						prev->m_next = freeEntry;
						FUN_14163ff80(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14162cc00

// @f4 0x14162cd70
namespace f4m_14162cd70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
void* __fastcall FUN_141b41d70(void* dst, const void* src);
void* __fastcall FUN_141b41ed0(void* dst, const void* src);
void* __fastcall FUN_1416418a0(void* table, void* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall FUN_14163ffd0(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr_1402d7950 {
    const char* data;
    __forceinline FixedStr_1402d7950(const FixedStr_1402d7950& o) { FUN_141b41d70(this, &o); }
    __forceinline FixedStr_1402d7950& operator=(const FixedStr_1402d7950& o) { FUN_141b41ed0(this, &o); return *this; }
};

struct ValEntry_1402d7950 {
    FixedStr_1402d7950 name;
    uint32_t f08;
    __forceinline ValEntry_1402d7950(const ValEntry_1402d7950& o) : name(o.name), f08(o.f08) {}
    __forceinline ValEntry_1402d7950& operator=(const ValEntry_1402d7950& o) {
        name = o.name;
        f08 = o.f08;
        return *this;
    }
};

struct ScatterEntry_1402d7950 {
    FixedStr_1402d7950 key;
    ValEntry_1402d7950 val;
    ScatterEntry_1402d7950* next;
    __forceinline ScatterEntry_1402d7950(const FixedStr_1402d7950& k, const ValEntry_1402d7950& v, ScatterEntry_1402d7950* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable_1402d7950 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1402d7950* sentinel;

    // Inserts or updates a fixed-string key/value entry in the scatter table.
    // src: PC_PDB_2019 0x14162cd70
    bool SetAt_14162cd70(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val);
};

bool ScatterTable_1402d7950::SetAt_14162cd70(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402d7950* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_1402d7950(key, val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402d7950* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                cur->val = val;
                result = true;
            } else {
                ScatterEntry_1402d7950* spare = reinterpret_cast<ScatterEntry_1402d7950*>(FUN_1416418a0(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry_1402d7950* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FUN_14163ffd0(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry_1402d7950* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_1402d7950), slot, sizeof(ScatterEntry_1402d7950));
                        prev->next = spare;
                        FUN_14163ffd0(slot, sentinel, &key, &val);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162cd70

// @f4 0x14162cee0
namespace f4m_14162cee0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData, 0x88 bytes of saved modifier state, copied as a plain struct)
struct SavedDirectAtModifierData
{
    float afData[34];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416315c0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    DirectAtMapTraits_t;
typedef BSTScatterTableKernel<DirectAtMapTraits_t> DirectAtMapKernel_t;

// src: PC_PDB_2019 0x14162cee0
template bool DirectAtMapKernel_t::SetAt<DirectAtMapKernel_t::NoOpPreviousValueFunctor>(
    DirectAtMapKernel_t::Entry* apTable, unsigned int auiHashValue, const DirectAtMapKernel_t::Key& aKey, const DirectAtMapKernel_t::Value& aValue,
    DirectAtMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162cee0
