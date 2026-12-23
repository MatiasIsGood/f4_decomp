// src/f4staging/f4blk_141b70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x141b7e0d0
namespace f4m_141b7e0d0 {
struct ScatterTableEntry141b7e0d0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141b7e0d0* next;
};

struct ScatterTable141b7e0d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141b7e0d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141b7e0d0(ScatterTable141b7e0d0* table, ScatterTableEntry141b7e0d0* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141b7e0d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141b7e0d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141b7e0d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141b7e0d0

// @f4 0x141b7e1e0
namespace f4m_141b7e1e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b7e1e0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b7e1e0

// @f4 0x141b7e230
namespace f4m_141b7e230 {
struct Entry;

struct EntryArray
{
    Entry** entries;
    size_t capacity;
    uint32_t count;
};

uint32_t FUN_141b7e230(const EntryArray& array, Entry* const& entry)
{
    const uint32_t count = array.count;
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = 0; index < count && found == missing; ++index)
    {
        if (array.entries[index] == entry)
            found = index;
    }
    return found;
}
}   // namespace f4m_141b7e230

// @f4 0x141b7e280
namespace f4m_141b7e280 {
void FUN_141b7e2a0(void* apA, void* apB, void* apC, void* apOut);

void FUN_141b7e280(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_141b7e2a0(apA, apB, apC, acBuffer);
}
}   // namespace f4m_141b7e280

// @f4 0x141b7e2a0
namespace f4m_141b7e2a0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) { if (iFound != -1) return iFound;
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        const T& current = arArray[iMid]; if (!arFunctor(current, arValue)) {
            if (arFunctor(arValue, current)) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141b7e2a0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class BSFixedString {
public:
    const char* QString() const;
    bool operator>(const BSFixedString& other) const { const char* lhs = QString(); const char* rhs = other.QString(); return lhs > rhs; }
private:
    const char* data;
};
typedef BSFixedString SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template<> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
 const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const CompareKeys& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_141b7e2a0

// @f4 0x141b7e380
namespace f4m_141b7e380 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_141b7e380(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141b7e380

// @f4 0x141b7e3f0
namespace f4m_141b7e3f0 {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::NameFoundEvent>*, BSTEventSink<BSResource::NameFoundEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_NameFoundEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_NameFoundEvent* a, const BSTEventSinkBSResource_NameFoundEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_NameFoundEventPtrArray& array, BSTEventSinkBSResource_NameFoundEvent*& key, BSTEventSinkBSResource_NameFoundEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_NameFoundEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b7e3f0

// @f4 0x141b7e450
namespace f4m_141b7e450 {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_NameFoundEventPtrArray& array, BSTEventSinkBSResource_NameFoundEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_NameFoundEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b7e450

// @f4 0x141b7e4b0
namespace f4m_141b7e4b0 {
int FUN_141b7e2a0(void* a, void* b, void* c, bool* found);

// src: reasoned; true when FUN_141b7e2a0 reports found with a valid index. Name unknown.
bool FUN_141b7e4b0(void* a, void* b, void* c)
{
    bool found = false;
    int index = FUN_141b7e2a0(a, b, c, &found);
    return (found ? index : -1) != -1;
}
}   // namespace f4m_141b7e4b0

// @f4 0x141b7e4e0
namespace f4m_141b7e4e0 {
namespace BSStringPool {
    struct Entry;
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    const char* QString() const;

    bool operator>(const BSFixedString& arRHS) const {
        const char* pLHS = QString();
        return pLHS > arRHS.QString();
    }

    BSStringPool::Entry* pData;  // 00
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// Binary search of a sorted array: the index of the value, or where it would go.
template <class T, class Allocator>
__forceinline unsigned int BinarySearchSortedArray(const BSTArray<T, Allocator>& arArray, const T& arValue, bool& abFound)
{
    unsigned int uiIndex = (unsigned int)-1;
    abFound = false;
    if (arArray.GetSize() == 0) {
        uiIndex = 0;
    } else {
        int iLow = 0;
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiIndex == (unsigned int)-1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[iMid];
            if (!(arValue > rMid)) {
                if (rMid > arValue) {
                    iHigh = iMid - 1;
                } else {
                    uiIndex = iMid;
                    abFound = true;
                }
            } else {
                iLow = iMid + 1;
            }
        }
        if (uiIndex == (unsigned int)-1)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x141b7e4e0
template <>
bool IsInSortedArray<BSFixedString, BSTArrayHeapAllocator>(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray,
                                                          const BSFixedString& arValue)
{
    bool bFound;
    unsigned int uiIndex = BinarySearchSortedArray(arArray, arValue, bFound);
    return (bFound ? uiIndex : (unsigned int)-1) != (unsigned int)-1;
}
}   // namespace f4m_141b7e4e0

// @f4 0x141b7e5d0
namespace f4m_141b7e5d0 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_141b7e5d0(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xc18);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xc18) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_141b7e5d0

// @f4 0x141b7e670
namespace f4m_141b7e670 {
struct ScatterEntry_141b7e670 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_141b7e670* next;
};

struct ScatterTable_141b7e670;
extern ScatterEntry_141b7e670* FUN_141b822d0(ScatterTable_141b7e670* table, ScatterEntry_141b7e670* entries);

struct ScatterTable_141b7e670 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b7e670* sentinel;

    static void SetEntry(ScatterEntry_141b7e670* entry, const uint32_t* key, const uint64_t* value, ScatterEntry_141b7e670* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry_141b7e670* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable_141b7e670::InsertEntry(ScatterEntry_141b7e670* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141b7e670* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, key, value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141b7e670* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141b7e670* freeEntry = FUN_141b822d0(this, entries);
                if (freeEntry) {
                    ScatterEntry_141b7e670* home = &entries[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, key, value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry_141b7e670* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141b7e670), entry, sizeof(ScatterEntry_141b7e670));
                        prev->next = freeEntry;
                        SetEntry(entry, key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141b7e670

// @f4 0x141b7e7e0
namespace f4m_141b7e7e0 {
// Scatter-table entry: 32-bit key, 64-bit value, chain link (null when the slot is free).
struct ScatterEntry
{
    uint32_t key;
    uint32_t unk04;
    uint64_t value;
    ScatterEntry* next;
};

// Scatter table whose entries live in a fixed inline buffer.
struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry* sentinel;
    ScatterEntry storage[128];
    ScatterEntry* entries;

    bool FUN_141b7e670(ScatterEntry* table, uint32_t hash, const uint32_t& key, const uint64_t& value, void* hint);
    void FUN_141b835b0(ScatterEntry* table, uint32_t hash, ScatterEntry* entry);

    ScatterEntry* Allocate() { return storage; }

    // Doubles the capacity (128 when empty), clears the new slots and re-inserts the old entries.
    void Grow()
    {
        uint32_t oldCapacity = capacity;
        ScatterEntry* oldEntries = entries;
        uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 0x80;
        ScatterEntry* newEntries = Allocate();
        entries = newEntries;
        capacity = newCapacity;
        freeCount = newCapacity;
        freeOffset = newCapacity;
        if (newEntries && newCapacity)
        {
            ScatterEntry* entry = newEntries;
            for (uint32_t count = newCapacity; count != 0; --count)
            {
                entry->next = 0;
                ++entry;
            }
        }
        if (oldEntries && oldCapacity)
        {
            ScatterEntry* entry = oldEntries;
            uint32_t remaining = oldCapacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                    FUN_141b835b0(entries, entry->key, entry);
                ++entry;
            }
        }
    }

    void FUN_141b7e7e0(const uint32_t& key, const uint64_t& value, void* hint);
};

// Inserts key/value, growing the table and retrying until the insert succeeds.
void FixedScatterTable::FUN_141b7e7e0(const uint32_t& key, const uint64_t& value, void* hint)
{
    uint32_t hash = key;
    while (!FUN_141b7e670(entries, hash, key, value, hint))
        Grow();
}
}   // namespace f4m_141b7e7e0

// @f4 0x141b7e900
namespace f4m_141b7e900 {
int FUN_141b7e2a0(void* a, void* b, void* c, bool* found);

// src: reasoned; FUN_141b7e2a0's index when it reports found, else -1. Name unknown.
int FUN_141b7e900(void* a, void* b, void* c)
{
    bool found = false;
    int index = FUN_141b7e2a0(a, b, c, &found);
    return found ? index : -1;
}
}   // namespace f4m_141b7e900

// @f4 0x141b7e930
namespace f4m_141b7e930 {
// src: PC_PDB_2019 0x141b7e930

class BSFixedString
{
public:
    const char* QString() const;

    void* pData;    // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

// Index of arValue in the sorted array arArray, or -1 when it is absent.
template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = (unsigned int)-1;
    bool found = false;
    int low = 0;
    int high = (int)arArray.size;

    if (high == 0)
        index = low;
    else
    {
        --high;
        while (low <= high && index == (unsigned int)-1)
        {
            int mid = low + ((high - low) >> 1);
            const T& entry = arArray[mid];
            const char* pValue = arValue.QString();
            if (pValue <= entry.QString())
            {
                const char* pEntry = entry.QString();
                if (pEntry > arValue.QString())
                    high = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            }
            else
                low = mid + 1;
        }
        if (index == (unsigned int)-1)
            index = low;
    }
    return found ? index : (unsigned int)-1;
}

template unsigned int SortedFind<BSFixedString, BSTArrayHeapAllocator>(
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue);
}   // namespace f4m_141b7e930

// @f4 0x141b7ea20
namespace f4m_141b7ea20 {
extern "C" int32_t FUN_141b7e2a0(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void FUN_141b82630(void* self, uint32_t index, void* value);

extern "C" int32_t FUN_141b7ea20(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FUN_141b7e2a0(self, param_rdx, param_r8, &local);
    if (index != -1) {
        FUN_141b82630(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_141b7ea20

// @f4 0x141b7ea70
namespace f4m_141b7ea70 {
class BSFixedString;
extern char const* FUN_141b41fe0(BSFixedString const* self);
extern bool FUN_141b82630(void* self, unsigned int aiIndex, BSFixedString const& aValue);

class BSFixedString {
    const char* data;
public:
    bool operator>(const BSFixedString& other) const {
        const char* left = FUN_141b41fe0(this);
        return left > FUN_141b41fe0(&other);
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141b7ea70
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    int index = -1;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == -1) {
            unsigned middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == -1)
            index = low;
    }
    if (index != -1)
        FUN_141b82630(&arArray, index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSFixedString, BSTArrayHeapAllocator>&, const BSFixedString&);
}   // namespace f4m_141b7ea70

// @f4 0x141b7eb40
namespace f4m_141b7eb40 {
extern unsigned char DAT_142c5bb68[];
extern unsigned char DAT_142c5bb78[];
extern unsigned char DAT_142e13828[];
extern unsigned char DAT_142e13840[];
extern unsigned char DAT_142e138c8[];
extern unsigned char DAT_142e138e8[];
extern unsigned char DAT_14384767d[];
extern unsigned char DAT_145c07ec0[];
void FUN_141b6f0e0(__int64, __int64);
void FUN_141b715e0(__int64);
__int64 FUN_141b71700(__int64);
unsigned char FUN_141b71e30(__int64, __int64, __int64);

int FUN_141b7eb40(__int64 a0, __int64 a1, unsigned char a2, __int64 a3)
{
    struct { __int64 q[9]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1031;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1056;
    __int64 v1070;
    unsigned char v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1084;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe + (__int64)8);
    v1010 = (__int64)((__int64)(a3));
    v1011 = (unsigned int)((unsigned char)(a2));
    FUN_141b6f0e0((__int64)(v1009), (__int64)(v1008));
    v1025 = (unsigned int)((int)1);
    if ((unsigned char)(v1011) == (unsigned char)0) {
        v1026 = (__int64)((__int64)&lframe);
        v1031 = (__int64)FUN_141b71700((__int64)(v1026));
        v1040 = (__int64)((__int64)&lframe + (__int64)8);
        v1041 = (__int64)(v1006);
        v1042 = (__int64)(*(__int64*)((char*)(v1031)));
        v1047 = (unsigned char)FUN_141b71e30((__int64)(v1042), (__int64)(v1040), (__int64)(v1041));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1025 = (unsigned char)(v1047 == (unsigned char)0);
        FUN_141b715e0((__int64)(v1056));
        if (v1025 == (unsigned int)0) goto L141b7ec67;
    }
    if ((unsigned char)(*(unsigned char*)DAT_14384767d) == (unsigned char)0) {
        if ((unsigned char)(v1011) == (unsigned char)0) goto L141b7ec67;
    }
    v1070 = (__int64)((__int64)DAT_142e138c8);
    v1071 = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1070);
    v1072 = (__int64)((__int64)(*(__int64*)DAT_145c07ec0));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1072);
    v1073 = (__int64)((__int64)DAT_142e13840);
    *(unsigned char*)((char*)((__int64)&lframe) + 48) = (unsigned char)((unsigned char)(v1071));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1073);
    v1074 = (__int64)((__int64)&lframe + (__int64)8);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1074);
    if (v1007 != (__int64)0) {
        v1075 = (__int64)((__int64)&lframe + (__int64)24);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (__int64)((__int64)&lframe + (__int64)40);
        v1078 = (__int64)(v1006);
        v1079 = (__int64)(v1007);
        v1084 = (int)((int (*)(__int64, __int64, __int64, __int64, unsigned char, __int64))((__int64)(*(__int64*)DAT_142e138e8)))((__int64)(v1077), (__int64)(v1079), (__int64)(v1078), (__int64)(v1076), (unsigned char)((unsigned char)(v1011)), (__int64)(v1075));
        v1071 = (unsigned int)(*(unsigned char*)((char*)((__int64)&lframe) + 48));
        v1025 = (unsigned int)(v1084);
    } else {
        v1025 = (unsigned int)((int)2);
    }
    v1093 = (__int64)((__int64)DAT_142e13828);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1093);
    v1094 = (__int64)((__int64)DAT_142c5bb68);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1094);
    if ((unsigned char)(v1071) != (unsigned char)0) {
        v1095 = (__int64)((__int64)&lframe + (__int64)40);
        ((void (*)(__int64))((__int64)(*(__int64*)DAT_142c5bb78)))((__int64)(v1095));
    }
    L141b7ec67:;
    v1109 = (__int64)((__int64)&v_l8);
    v1110 = (unsigned int)(v1025);
    (*(__int64*)((char*)(v1109) + 16));
    (*(__int64*)((char*)(v1109) + 24));
    (*(__int64*)((char*)(v1109) + 32));
    (*(__int64*)((char*)(v1109) + 40));
    v_w_rsp = (__int64)(v1109);
    return (int)((int)(v1110));
}
}   // namespace f4m_141b7eb40

// @f4 0x141b7ec90
namespace f4m_141b7ec90 {
extern unsigned char DAT_142c5bb68[];
extern unsigned char DAT_142c5bb78[];
extern unsigned char DAT_142e13828[];
extern unsigned char DAT_142e13840[];
extern unsigned char DAT_142e138c8[];
extern unsigned char DAT_142e138e0[];
extern unsigned char DAT_14384767d[];
extern unsigned char DAT_145c07ec0[];
void FUN_141b6f0e0(__int64, __int64);
void FUN_141b715e0(__int64);
__int64 FUN_141b71700(__int64);
unsigned char FUN_141b71d90(__int64, __int64, __int64);

int FUN_141b7ec90(__int64 a0, __int64 a1, unsigned char a2, __int64 a3)
{
    struct { __int64 q[9]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1031;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1056;
    __int64 v1070;
    unsigned char v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1084;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe + (__int64)8);
    v1010 = (__int64)((__int64)(a3));
    v1011 = (unsigned int)((unsigned char)(a2));
    FUN_141b6f0e0((__int64)(v1009), (__int64)(v1008));
    v1025 = (unsigned int)((int)1);
    if ((unsigned char)(v1011) == (unsigned char)0) {
        v1026 = (__int64)((__int64)&lframe);
        v1031 = (__int64)FUN_141b71700((__int64)(v1026));
        v1040 = (__int64)((__int64)&lframe + (__int64)8);
        v1041 = (__int64)(v1006);
        v1042 = (__int64)(*(__int64*)((char*)(v1031)));
        v1047 = (unsigned char)FUN_141b71d90((__int64)(v1042), (__int64)(v1040), (__int64)(v1041));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1025 = (unsigned char)(v1047 == (unsigned char)0);
        FUN_141b715e0((__int64)(v1056));
        if (v1025 == (unsigned int)0) goto L141b7edb7;
    }
    if ((unsigned char)(*(unsigned char*)DAT_14384767d) == (unsigned char)0) {
        if ((unsigned char)(v1011) == (unsigned char)0) goto L141b7edb7;
    }
    v1070 = (__int64)((__int64)DAT_142e138c8);
    v1071 = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1070);
    v1072 = (__int64)((__int64)(*(__int64*)DAT_145c07ec0));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1072);
    v1073 = (__int64)((__int64)DAT_142e13840);
    *(unsigned char*)((char*)((__int64)&lframe) + 48) = (unsigned char)((unsigned char)(v1071));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1073);
    v1074 = (__int64)((__int64)&lframe + (__int64)8);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1074);
    if (v1007 != (__int64)0) {
        v1075 = (__int64)((__int64)&lframe + (__int64)24);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (__int64)((__int64)&lframe + (__int64)40);
        v1078 = (__int64)(v1006);
        v1079 = (__int64)(v1007);
        v1084 = (int)((int (*)(__int64, __int64, __int64, __int64, unsigned char, __int64))((__int64)(*(__int64*)DAT_142e138e0)))((__int64)(v1077), (__int64)(v1079), (__int64)(v1078), (__int64)(v1076), (unsigned char)((unsigned char)(v1011)), (__int64)(v1075));
        v1071 = (unsigned int)(*(unsigned char*)((char*)((__int64)&lframe) + 48));
        v1025 = (unsigned int)(v1084);
    } else {
        v1025 = (unsigned int)((int)2);
    }
    v1093 = (__int64)((__int64)DAT_142e13828);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1093);
    v1094 = (__int64)((__int64)DAT_142c5bb68);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1094);
    if ((unsigned char)(v1071) != (unsigned char)0) {
        v1095 = (__int64)((__int64)&lframe + (__int64)40);
        ((void (*)(__int64))((__int64)(*(__int64*)DAT_142c5bb78)))((__int64)(v1095));
    }
    L141b7edb7:;
    v1109 = (__int64)((__int64)&v_l8);
    v1110 = (unsigned int)(v1025);
    (*(__int64*)((char*)(v1109) + 16));
    (*(__int64*)((char*)(v1109) + 24));
    (*(__int64*)((char*)(v1109) + 32));
    (*(__int64*)((char*)(v1109) + 40));
    v_w_rsp = (__int64)(v1109);
    return (int)((int)(v1110));
}
}   // namespace f4m_141b7ec90

// @f4 0x141b7ede0
namespace f4m_141b7ede0 {
struct TableOwner;

void** FUN_141b71700(TableOwner** outOwner);
bool FUN_141b71e30(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int FUN_141b7ede0(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = FUN_141b71700(&table);
    int found = !FUN_141b71e30(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace f4m_141b7ede0

// @f4 0x141b7ee30
namespace f4m_141b7ee30 {
struct TableOwner;

void** FUN_141b71700(TableOwner** outOwner);
bool FUN_141b71d90(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int FUN_141b7ee30(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = FUN_141b71700(&table);
    int found = !FUN_141b71d90(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace f4m_141b7ee30

// @f4 0x141b7ef40
namespace f4m_141b7ef40 {
// src: PC_PDB_2019 0x141b7ef40
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<TCreateStreamFunctor<BSTSmartPointer<AsyncStream>>>
// (BSResource/BSResource.cpp): tries the path under every global search path, then as given.

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    void* pData;   // 00 BSStringPool::Entry*
};

class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
};

namespace BSResource
{
    // src: modding community
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class AsyncStream;
    class LocationTraverser;

    // src: PC_PDB_2019 (Location; slot order from its vtable)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream();
        virtual ErrorCode DoCreateAsyncStream(const char* apName, BSTSmartPointer<AsyncStream>& aStream,
            Location*& apLocation, bool abWritable, LocationTraverser* apTraverser);
    };

    // src: PC_PDB_2019 (BSResource::DoCreateAsyncStream)
    inline ErrorCode DoCreateAsyncStream(Location* apLoc, const char* apName, BSTSmartPointer<AsyncStream>& aStream,
        Location*& apLocation, bool abWritable, LocationTraverser* apTraverser)
    {
        if (apName)
            return apLoc->DoCreateAsyncStream(apName, aStream, apLocation, abWritable, apTraverser);
        return kInvalidPath;
    }

    namespace
    {
        // src: PC_PDB_2019
        template <class T>
        struct TCreateStreamFunctor
        {
            ErrorCode operator()(Location* apLocation, const char* apName)
            {
                return DoCreateAsyncStream(apLocation, apName, *pStream, *ppLocation, bWritable, pTraverser);
            }

            T* pStream;                       // 00
            Location** ppLocation;            // 08
            LocationTraverser* pTraverser;    // 10
            bool bWritable;                   // 18
        };

        // src: PC_PDB_2019
        class GlobalPaths
        {
        public:
            template <class Functor>
            ErrorCode Traverse(const char* apPath, Functor& arFunctor);

            void* pUnused00[3];                                        // 00
            BSTArray<BSFixedString, BSTArrayHeapAllocator> Paths;      // 18
            Location* pLocation;                                       // 30
        };

        template <class Functor>
        ErrorCode GlobalPaths::Traverse(const char* apPath, Functor& arFunctor)
        {
            ErrorCode eResult = kNotExist;
            for (uint32_t i = 0; i < Paths.size && eResult != kNone; i++)
            {
                char cbuffer[260];
                strcpy_s(cbuffer, sizeof(cbuffer), Paths.GetData()[i].QString());
                strcat_s(cbuffer, apPath);
                eResult = arFunctor(pLocation, cbuffer);
            }
            if (eResult != kNone)
                eResult = arFunctor(pLocation, apPath);
            return eResult;
        }

        template ErrorCode GlobalPaths::Traverse<TCreateStreamFunctor<BSTSmartPointer<AsyncStream> > >(
            const char*, TCreateStreamFunctor<BSTSmartPointer<AsyncStream> >&);
    }
}
}   // namespace f4m_141b7ef40
