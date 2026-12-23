// src/f4staging/f4blk_140060000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1400670b0
namespace f4m_1400670b0 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectCELL;

// Stores only the key; a set entry has no separate value.  src: PC_PDB_2019
struct BSTSetKeyValuePolicy {
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// A set entry keeps the key only.  src: PC_PDB_2019
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy> {
    Key key;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> TableEntry;
typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x1400670b0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace f4m_1400670b0

// @f4 0x1400671f0
namespace f4m_1400671f0 {
struct ScatterEntry_1400671f0 {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry_1400671f0* next;
};

struct ScatterTable_1400671f0;
extern ScatterEntry_1400671f0* FUN_140066ae0(ScatterTable_1400671f0* table, ScatterEntry_1400671f0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1400671f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400671f0* sentinel;

    bool SetAt(ScatterEntry_1400671f0* entries, uint32_t hash, ScatterEntry_1400671f0* srcEntry);
};

// src: PC_PDB_2019 0x1400671f0
bool ScatterTable_1400671f0::SetAt(ScatterEntry_1400671f0* entries, uint32_t hash, ScatterEntry_1400671f0* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400671f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_1400671f0), srcEntry, sizeof(ScatterEntry_1400671f0));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400671f0* freeEntry = FUN_140066ae0(this, entries);
            uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
            ScatterEntry_1400671f0* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_1400671f0), srcEntry, sizeof(ScatterEntry_1400671f0));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_1400671f0), entry, sizeof(ScatterEntry_1400671f0));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_1400671f0), srcEntry, sizeof(ScatterEntry_1400671f0));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1400671f0

// @f4 0x140067340
namespace f4m_140067340 {
struct ScatterEntry_140067340 {
    uint64_t key;
    ScatterEntry_140067340* next;
};

struct ScatterTable_140067340;

extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140067340 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140067340* sentinel;

    __forceinline ScatterEntry_140067340* GetNewEntry(ScatterEntry_140067340* entries) {
        ScatterEntry_140067340* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_140067340* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_140067340* entries, uint32_t hash, ScatterEntry_140067340* srcEntry);
};

// src: PC_PDB_2019 0x140067340
bool ScatterTable_140067340::SetAt(ScatterEntry_140067340* entries, uint32_t hash, ScatterEntry_140067340* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140067340* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_140067340), srcEntry, sizeof(ScatterEntry_140067340));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140067340* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
            ScatterEntry_140067340* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_140067340), srcEntry, sizeof(ScatterEntry_140067340));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_140067340), entry, sizeof(ScatterEntry_140067340));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_140067340), srcEntry, sizeof(ScatterEntry_140067340));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140067340

// @f4 0x1400674e0
namespace f4m_1400674e0 {
struct TESObjectREFR;

// B-tree node: entry elements at 0x00, child links at 0x30, used count at 0x68.
struct Node {
    TESObjectREFR* Entries[6];
    Node* pNodes[7];
    unsigned int uiUsedEntries;
};

// Batched set of entries accumulated during insertion.
struct EntryAccum {
    TESObjectREFR* EntryElem;
    Node* pNode;
};

struct NoOpFunctor {};

// Tracks whether the previous-value functor was actually invoked.
struct PreviousValueInvokedDetect {
    NoOpFunctor* rHandler;
    unsigned int uiUniqueKey;
};

struct BSTBTreePolicy {
    char pad0[8];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

extern "C" bool FUN_140063740(BSTBTreePolicy*, Node*, unsigned int*, EntryAccum*,
                              TESObjectREFR* const&, TESObjectREFR* const&,
                              PreviousValueInvokedDetect*, bool);
extern "C" Node* FUN_141b138a0(BSTBTreePolicy*, unsigned int);

// src: PC_PDB_2019 0x1400674e0
bool FUN_1400674e0(BSTBTreePolicy* thisPtr, TESObjectREFR* const& arKey,
                   TESObjectREFR* const& arValue)
{
    Node* pAvailNodes;
    if (thisPtr->pRoot == nullptr)
    {
        pAvailNodes = thisPtr->pAvailNodes;
        if (pAvailNodes != nullptr)
        {
            thisPtr->pAvailNodes = pAvailNodes->pNodes[0];
        }
        else
        {
            pAvailNodes = FUN_141b138a0(thisPtr, 0x80);
            thisPtr->uiAllocatedSize += 6;
        }
        pAvailNodes->uiUsedEntries = 0;
        thisPtr->pRoot = pAvailNodes;
        pAvailNodes->pNodes[0] = nullptr;
    }
    Node* pRoot = thisPtr->pRoot;

    EntryAccum arAccum;
    PreviousValueInvokedDetect arPreviousValue;
    NoOpFunctor functor;
    unsigned int aruiHeightModified;

    arPreviousValue.rHandler = &functor;
    arAccum.pNode = nullptr;
    aruiHeightModified = 0;
    arPreviousValue.uiUniqueKey = 1;

    bool inserted = FUN_140063740(thisPtr, pRoot, &aruiHeightModified, &arAccum,
                                  arKey, arValue, &arPreviousValue, false);
    if (aruiHeightModified != 0)
    {
        Node* v10 = thisPtr->pAvailNodes;
        if (v10 != nullptr)
        {
            thisPtr->pAvailNodes = v10->pNodes[0];
        }
        else
        {
            v10 = FUN_141b138a0(thisPtr, 0x80);
            thisPtr->uiAllocatedSize += 6;
        }
        v10->uiUsedEntries = 1;
        v10->pNodes[0] = pRoot;
        v10->Entries[0] = arAccum.EntryElem;
        v10->pNodes[1] = arAccum.pNode;
        thisPtr->pRoot = v10;
    }
    thisPtr->uiActiveEntry += arPreviousValue.uiUniqueKey;
    return inserted;
}
}   // namespace f4m_1400674e0

// @f4 0x140067600
namespace f4m_140067600 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_140063ce0(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void FUN_140066fa0();  // grows the table
    void FUN_140067600(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_140067600(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_140063ce0(entries, hash, key, value, flag))
        FUN_140066fa0();
}
}   // namespace f4m_140067600

// @f4 0x140067690
namespace f4m_140067690 {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

namespace BSCRC32 { void GenerateCRC(unsigned int& aResult, unsigned __int64 aData, unsigned int aSeed); }

template <class T> struct BSTScatterTableDefaultHashPolicy {
	unsigned int operator()(const T& aKey) const {
		unsigned int hash;
		BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);
		return hash;
	}
};
template <class K, class V, class P> struct BSTScatterTableEntry { V value; BSTScatterTableEntry* next; };
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class P, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
public:
	typedef BSTScatterTableEntry<K, V, P> Entry;
	struct NoOpPreviousValueFunctor {};
	template <class F> bool SetAt(Entry* apEntries, unsigned int aHash, const K& aKey, const V& aValue, F& aFunctor);
	uint64_t unk00;
	uint32_t unk08;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t uiLastFree;
	Entry* pSentinel;
	Entry* pEntries;
};

template <class Traits> class BSTScatterTableBase;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, P, H, A, N> > : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
	typedef BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > Kernel;
	void Rehash();
protected:
	bool SetAtImpl(const K& aKey, const V& aValue);
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
	BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >, 8> CellTraits;

// src: PC_PDB_2019 0x140067690
template <>
bool BSTScatterTableBase<CellTraits>::SetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL* const& aValue)
{
	Kernel::NoOpPreviousValueFunctor functor;
	unsigned int hash = BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>()(aKey);
	bool result;
	while (!(result = this->SetAt(this->pEntries, hash, aKey, aValue, functor))) {
		Rehash();
	}
	return result;
}
}   // namespace f4m_140067690

// @f4 0x140067850
namespace f4m_140067850 {
// src: PC_PDB_2019 0x140067850

class TESObjectREFR;

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T m_key;
    };
};

struct BSTObjectArenaScrapAlloc
{
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry m_entries[7];
        Node* m_children[8];
    };

private:
    static void ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
void BSTBTreePolicy<Key, Value, Entry, Allocator, MaxEntries, Flags>::ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode->m_entries + auiStart + 1, count * sizeof(Entry),
              apNode->m_entries + auiStart, count * sizeof(Entry));
    memmove_s(apNode->m_children + auiStart + 1, count * sizeof(Node*),
              apNode->m_children + auiStart, count * sizeof(Node*));
}

template class BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>;
}   // namespace f4m_140067850

// @f4 0x1400678f0
namespace f4m_1400678f0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x1400678f0 (void hkArrayBase<struct hknpCollisionResult>::_clearAndDeallocate(class hkMemoryAllocator &))

struct hknpCollisionResult
{
    uint8_t unknown000[0x60];
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hknpCollisionResult>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1400678f0

// @f4 0x140067af0
namespace f4m_140067af0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addHit@hknpFlippedGetClosestPointsQueryCollector@@UEAAXAEBUhknpCollisionResult@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/Havok/HeightFieldCaster.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType;
struct hknpCollisionResult;
class hknpFlippedGetClosestPointsQueryCollector;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;   // slot 2: real name, read from hknpClosestHitCollector's vtable in the exe (PDB names the overrides)
	virtual void addHit(hknpCollisionResult const & hit) = 0;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
	virtual void addHit(hknpCollisionResult const & flippedHit);
	hknpCollisionQueryCollector* m_childCollector;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionQueryType
{
	enum Enum {};
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionResult
{
	struct BodyInfo;
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<unsigned int> m_shapeKey;
		hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
		hkPadSpu<unsigned __int64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	hknpCollisionResult::BodyInfo m_queryBodyInfo;
	hknpCollisionResult::BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<unsigned int> m_hitResult;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
void hknpFlippedGetClosestPointsQueryCollector::addHit(hknpCollisionResult const & flippedHit)
{
	hkSimdFloat32 f = hkSimdFloat32::fromFloat(flippedHit.m_fraction);
	hknpCollisionResult hit = flippedHit;
	hit.m_position.setAddMul(flippedHit.m_position, flippedHit.m_normal, f);
	hit.m_normal.setNeg<3>(flippedHit.m_normal);
	hit.m_queryBodyInfo = flippedHit.m_hitBodyInfo;
	hit.m_hitBodyInfo = flippedHit.m_queryBodyInfo;
	m_childCollector->addHit(hit);
	m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
}   // namespace f4m_140067af0

// @f4 0x140067da0
namespace f4m_140067da0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140067da0)

struct hkMemoryAllocator_140067da0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_140067da0 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_140067da0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_140067da0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_140067da0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_140067da0<Elem_140067da0>;
}   // namespace f4m_140067da0

// @f4 0x140067ee0
namespace f4m_140067ee0 {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody_14005b500 {
    char pad[0x90];
};

struct hknpBodyId_14005b500 {
    int32_t value;
};

struct hknpThreadSafetyCheck_14005b500 {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void FUN_1414b2500(hknpThreadSafetyCheck_14005b500* check) throw();
// releaseReadAccess
void FUN_1414b2640(hknpThreadSafetyCheck_14005b500* check) throw();
}

struct ReadAccessGuard_14005b500 {
    hknpThreadSafetyCheck_14005b500& check;

    ReadAccessGuard_14005b500(hknpThreadSafetyCheck_14005b500& c) : check(c)
    {
        FUN_1414b2500(&check);
    }

    ~ReadAccessGuard_14005b500()
    {
        FUN_1414b2640(&check);
    }

private:
    ReadAccessGuard_14005b500& operator=(const ReadAccessGuard_14005b500&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody_14005b500* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck_14005b500 safetyCheck;

    const hknpBody_14005b500& FUN_140067ee0(hknpBodyId_14005b500 bodyId) const;
};

const hknpBody_14005b500& hknpWorld_14005b500::FUN_140067ee0(hknpBodyId_14005b500 bodyId) const
{
    ReadAccessGuard_14005b500 guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace f4m_140067ee0
