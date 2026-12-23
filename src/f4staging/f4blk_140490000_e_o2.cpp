// src/f4staging/f4blk_140490000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"

// @f4 0x14049e030
namespace f4m_14049e030 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14049cfb0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14049e030(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14049cfb0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14049e030

// @f4 0x14049e180
namespace f4m_14049e180 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14049d010(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14049e180(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14049d010(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14049e180

// @f4 0x14049e2d0
namespace f4m_14049e2d0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14049d070(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14049e2d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14049d070(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14049e2d0

// @f4 0x14049e420
namespace f4m_14049e420 {
struct Entry{Entry* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Entry*,void*,void*);virtual void slot4();virtual Entry* Allocate();unsigned capacity;Entry** buckets;unsigned count;void FUN_14049e420(void*,void*);};
void Map::FUN_14049e420(void* key,void* value){unsigned index=Hash(key);Entry* item=buckets[index];while(item){if(Equal(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Set(item,key,value);item->next=buckets[index];buckets[index]=item;++count;}
}   // namespace f4m_14049e420

// @f4 0x14049e500
namespace f4m_14049e500 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14049e500
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140499e50(HashMap_14049e500* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14049d920(HashMap_14049e500* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14049e500(HashMap_14049e500* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140499e50(map, map->entries, hash, key, value, &existed))
    {
        FUN_14049d920(map);
    }
}
}   // namespace f4m_14049e500

// @f4 0x14049e590
namespace f4m_14049e590 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14049e590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140499fc0(HashMap_14049e590* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14049da30(HashMap_14049e590* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14049e590(HashMap_14049e590* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140499fc0(map, map->entries, hash, key, value, &existed))
    {
        FUN_14049da30(map);
    }
}
}   // namespace f4m_14049e590

// @f4 0x14049e620
namespace f4m_14049e620 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14049e620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14049a130(HashMap_14049e620* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14049db40(HashMap_14049e620* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14049e620(HashMap_14049e620* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14049a130(map, map->entries, hash, key, value, &existed))
    {
        FUN_14049db40(map);
    }
}
}   // namespace f4m_14049e620

// @f4 0x14049e6d0
namespace f4m_14049e6d0 {
struct Element_14049e6d0
{
	Element_14049e6d0() : ptr(0), value(0) {}

	void* ptr;              // 0x00
	uint32_t value;         // 0x08
	uint32_t pad0c;
};

class ElementArray_14049e6d0
{
public:
	bool FUN_14049e6d0(uint32_t newSize);

	void ConstructItems(uint32_t index, uint32_t count)
	{
		Element_14049e6d0* item = data + index;
		if (count)
		{
			uint64_t i = count;
			do
			{
				new (item) Element_14049e6d0();
				++item;
			} while (--i);
		}
	}

	void* pad00;
	Element_14049e6d0* data;    // 0x08
	uint32_t capacity;          // 0x10
	uint32_t pad14;
	uint32_t size;              // 0x18
};

bool FUN_141b112d0(void* allocator, uint32_t count, uint32_t itemSize) throw();
bool FUN_141b11360(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) throw();

bool ElementArray_14049e6d0::FUN_14049e6d0(uint32_t newSize)
{
	bool ok = true;
	if (newSize == 0)
	{
		if (data)
			size = newSize;
	}
	else
	{
		uint32_t cur = size;
		if (newSize == cur)
		{
			ok = true;
		}
		else if (newSize > capacity)
		{
			if (capacity == 0)
				ok = FUN_141b112d0(this, newSize, sizeof(Element_14049e6d0));
			else
				ok = FUN_141b11360(this, newSize, cur, 0, 0, sizeof(Element_14049e6d0));
			if (ok)
				ConstructItems(size, newSize - size);
		}
		else if (newSize >= cur)
		{
			ConstructItems(cur, newSize - cur);
		}
	}
	if (ok)
		size = newSize;
	return ok;
}
}   // namespace f4m_14049e6d0

// @f4 0x14049e880
namespace f4m_14049e880 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void FUN_14049e880(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::FUN_14049e880(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace f4m_14049e880

// @f4 0x14049e890
namespace f4m_14049e890 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator begin() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e890
template <>
CellMap::table_type::ConstIterator CellMap::begin() const
{
    return table_type::begin();
}
}   // namespace f4m_14049e890

// @f4 0x14049e8d0
namespace f4m_14049e8d0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator FUN_14049e8d0() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e8d0 (signature; the named copy is bound separately)
template <>
CellMap::table_type::ConstIterator CellMap::FUN_14049e8d0() const
{
    return table_type::begin();
}
}   // namespace f4m_14049e8d0

// @f4 0x14049e910
namespace f4m_14049e910 {
void** FUN_14049e910(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_14049e910

// @f4 0x14049e940
namespace f4m_14049e940 {
void** FUN_14049e940(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_14049e940

// @f4 0x14049e970
namespace f4m_14049e970 {
struct TESFileArray;
struct TemplateItem;
struct BGSTransform;
struct BGSSoundDescriptorForm;
struct TESRegion;
struct BGSReverbParameters;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct TemplateItemAllocation {
    TemplateItem** data;
    uint32_t capacity;
};

struct TemplateItems {
    const void* dispatch;
    TemplateItemAllocation storage;
    uint32_t size;
};

struct PreviewTransform {
    const void* dispatch;
    BGSTransform* transform;
};

struct TESBoundObject : FormHeader {
    int16_t boundMin[3];
    int16_t boundMax[3];
    TemplateItems objectTemplate;
    PreviewTransform previewTransform;
    const void* soundTagDispatch;
};

struct BGSAcousticSpace : TESBoundObject {
    BGSSoundDescriptorForm* loopingSound;
    TESRegion* soundRegion;
    BGSReverbParameters* reverbType;
    uint16_t weatherAttenMillibels;
    bool isInterior;
};

extern const void* const DAT_142c8af98[];
TESBoundObject* FUN_140324310(TESBoundObject* object);

// RTTI: BGSAcousticSpace.
extern "C" BGSAcousticSpace* FUN_14049e970(BGSAcousticSpace* space)
{
    const uint8_t acousticSpaceFormType = 0x13;
    FUN_140324310(space);
    space->dispatch = DAT_142c8af98;
    space->formType = acousticSpaceFormType;
    space->loopingSound = nullptr;
    space->soundRegion = nullptr;
    space->reverbType = nullptr;
    space->weatherAttenMillibels = 0;
    space->isInterior = false;
    return space;
}
}   // namespace f4m_14049e970

// @f4 0x14049e9e0
namespace f4m_14049e9e0 {
// Sets an acoustic space form's data to its defaults: no sounds, region or reverb, no weather attenuation, not
// interior.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESRegion;
class BGSReverbParameters;

// src: RTTI (BGSAcousticSpace)
class BGSAcousticSpace
{
public:
    void FUN_14049e9e0();

    unsigned char unknown000[0x68];
    BGSSoundDescriptorForm* loopingSound;
    TESRegion* soundRegion;
    BGSReverbParameters* reverbType;
    uint16_t weatherAttenMillibels;
    bool isInterior;
};

void BGSAcousticSpace::FUN_14049e9e0()
{
    loopingSound = 0;
    soundRegion = 0;
    reverbType = 0;
    weatherAttenMillibels = 0;
    isInterior = false;
}
}   // namespace f4m_14049e9e0

// @f4 0x14049ea10
namespace f4m_14049ea10 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_RDAT = 0x54414452,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_WNAM = 0x4D414E57,
    CHUNK_XTRI = 0x49525458,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSSoundDescriptorForm;
class TESRegion;
class BGSReverbParameters;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class BGSAcousticSpace : public TESBoundObject
{
public:
    bool Load(TESFile* file);

    BGSSoundDescriptorForm* m_loopingSound;     // 68
    TESRegion* m_soundRegion;                   // 70
    BGSReverbParameters* m_reverbParameters;    // 78
    uint16_t m_weatherAttenuation;              // 80
    bool m_isInterior;                          // 82
};

// src: RTTI (BGSAcousticSpace vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAcousticSpace::Load(TESFile* file)
{
    uint32_t formID = 0;
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_SNAM:
            formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_loopingSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        case CHUNK_RDAT:
            formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_soundRegion = (TESRegion*)(uintptr_t)formID;
            break;
        case CHUNK_BNAM:
            formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_reverbParameters = (BGSReverbParameters*)(uintptr_t)formID;
            break;
        case CHUNK_WNAM:
            file->FUN_1401317f0(&m_weatherAttenuation, 2);
            break;
        case CHUNK_XTRI: {
            uint8_t isInterior = 0;
            file->FUN_1401317f0(&isInterior, 1);
            m_isInterior = isInterior != 0;
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_14049ea10

// @f4 0x14049ecf0
namespace f4m_14049ecf0 {
// src: RTTI
class TESFile;

// src: RTTI - the engine's form base.
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& index, TESFile* file);
};

// src: RTTI
class TESRegion : public TESForm
{
public:
    virtual ~TESRegion();
};

// src: RTTI
class BGSReverbParameters : public TESForm
{
public:
    virtual ~BGSReverbParameters();
};

union FormSlot_14049ecf0
{
    uint32_t formID;
    TESForm* form;
};

void* FUN_14082f6b0(uint32_t formID);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_140153d70(TESForm* form, bool value);

// src: RTTI
class BGSAcousticSpace : public TESForm
{
public:
    void FUN_14049ecf0();

    uint64_t unk08;
    uint32_t flags10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    FormSlot_14049ecf0 unk68;
    FormSlot_14049ecf0 region;
    FormSlot_14049ecf0 reverb;
};

void BGSAcousticSpace::FUN_14049ecf0()
{
    if ((uint8_t)(flags10 >> 3) & 1)
        return;

    uint32_t formID = unk68.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        unk68.form = (TESForm*)FUN_14082f6b0(formID);
    }

    formID = region.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        region.form = dynamic_cast<TESRegion*>(FUN_140152c90(formID));
    }

    formID = reverb.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        reverb.form = dynamic_cast<BGSReverbParameters*>(FUN_140152c90(formID));
    }

    FUN_140153d70(this, true);
}
}   // namespace f4m_14049ecf0

// @f4 0x14049edf0
namespace f4m_14049edf0 {
class FUN_14049edf0_Object
{
public:
    virtual void Unk000();
    virtual void DeleteThis(); // 0x08
    volatile long refCount;    // 0x08
};

// Reasoned: clears the held pointer and drops its reference.
void FUN_14049edf0(void* unused1, void* unused2, FUN_14049edf0_Object** held)
{
    FUN_14049edf0_Object* object = *held;
    if (object)
    {
        *held = NULL;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_14049edf0

// @f4 0x14049ee20
namespace f4m_14049ee20 {
class BGSAcousticSpace;
void FUN_140323630(BGSAcousticSpace* space);

class BGSAcousticSpace {
public:
    virtual void FUN_14049ee20();
};

void BGSAcousticSpace::FUN_14049ee20()
{
    FUN_140323630(this);
}
}   // namespace f4m_14049ee20

// @f4 0x14049ee30
namespace f4m_14049ee30 {
void FUN_14049ee90(void* b, void* c, void* a);

void FUN_14049ee30(void* a, void* b, void* c)
{
    FUN_14049ee90(b, c, a);
}
}   // namespace f4m_14049ee30

// @f4 0x14049ee50
namespace f4m_14049ee50 {
void FUN_14049ee90();

void FUN_14049ee50(void)
{
    FUN_14049ee90();
    return;
}
}   // namespace f4m_14049ee50

// @f4 0x14049ee60
namespace f4m_14049ee60 {
extern "C" {
    extern void FUN_14049ef10(void* rcx, void* rdx, void* r8);
}

void FUN_14049ee60(void* rcx, void* rdx, void* r8) {
    void* target_rcx = rdx;
    void* target_rdx = r8;
    void* target_r8 = rcx;

    FUN_14049ef10(target_rcx, target_rdx, target_r8);
}
}   // namespace f4m_14049ee60

// @f4 0x14049ee80
namespace f4m_14049ee80 {
void FUN_14049ef10();

void FUN_14049ee80(void)
{
    FUN_14049ef10();
    return;
}
}   // namespace f4m_14049ee80

// @f4 0x14049ee90
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSReverbParameters_DEFINED")
namespace f4m_14049ee90 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSReverbParameters_DEFINED
#define F4_FORM_REFERENCE_BGSReverbParameters_DEFINED
class BGSReverbParameters : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14049ee90(FormReference<BGSReverbParameters>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSReverbParameters*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14049ee90
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSReverbParameters_DEFINED")

// @f4 0x14049ef10
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESRegion_DEFINED")
namespace f4m_14049ef10 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESRegion_DEFINED
#define F4_FORM_REFERENCE_TESRegion_DEFINED
class TESRegion : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14049ef10(FormReference<TESRegion>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESRegion*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14049ef10
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESRegion_DEFINED")

// @f4 0x14049ef90
namespace f4m_14049ef90 {
class TESForm;
class BGSAcousticSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAcousticSpace, 19>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(19, this);
}
}   // namespace f4m_14049ef90
