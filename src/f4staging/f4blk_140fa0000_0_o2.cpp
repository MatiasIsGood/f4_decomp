// src/f4staging/f4blk_140fa0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140fa0120
namespace f4m_140fa0120 {
struct Elem_140fa0120 {
    uint8_t unk00[0x58];
};

struct SmallArr_140fa0120 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        Elem_140fa0120* heap;
        Elem_140fa0120 local[20];
    };
    BSTArrayBase base;
};

extern void FUN_140f9ef50(Elem_140fa0120* elem);

void FUN_140fa0120(SmallArr_140fa0120* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        uint32_t isLocal = arr->capacity >> 31;
        Elem_140fa0120* d = isLocal ? arr->local : arr->heap;
        if (d) {
            Elem_140fa0120* p = isLocal ? arr->local : arr->heap;
            if (size) {
                size_t i = size;
                do {
                    FUN_140f9ef50(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem_140fa0120* d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        Elem_140fa0120* p = d + index;
        if (count) {
            size_t i = count;
            do {
                FUN_140f9ef50(p);
                ++p;
                --i;
            } while (i);
        }
        uint32_t moveCount = arr->base.size - index - count;
        Elem_140fa0120* d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        arr->base.MoveItems(d2, index, index + count, moveCount, sizeof(Elem_140fa0120));
        arr->base.size -= count;
    }
}
}   // namespace f4m_140fa0120

// @f4 0x140fa0370
namespace f4m_140fa0370 {
// One 0x58-byte element.
struct Entry_140fa0370
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

// Storage for up to 20 entries in place, or a heap block.
struct EntryAllocator_140fa0370
{
    uint32_t capacity;          // bit 31 set while the inline storage is used
    uint32_t unk04;
    union
    {
        Entry_140fa0370 inlineItems[20];
        Entry_140fa0370* heapItems;
    };

    // The entries' storage: the inline block or the heap block.
    Entry_140fa0370* GetItems()
    {
        if (capacity & 0x80000000)
            return inlineItems;
        return heapItems;
    }
};

// The array: its storage, then the shared array header with the size at 0x6e8.
struct EntryArray_140fa0370 : EntryAllocator_140fa0370, BSTArrayBase
{
};

void FUN_140f9ef50(Entry_140fa0370* entry);

// Removes count entries starting at index: releases each one, then moves the tail down over them.
void FUN_140fa0370(EntryArray_140fa0370* array, uint32_t index, uint32_t count)
{
    uint32_t tail = array->size - index - count;
    uint32_t moved = tail < count ? tail : count;
    Entry_140fa0370* item = array->GetItems() + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_140f9ef50(item);
        ++item;
    }
    uint32_t source = array->size - moved;
    array->MoveItems(array->GetItems(), index, source, moved, sizeof(Entry_140fa0370));
    array->size -= count;
}
}   // namespace f4m_140fa0370

// @f4 0x140fa0450
namespace f4m_140fa0450 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140fa0450(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140fa0450

// @f4 0x140fa0600
namespace f4m_140fa0600 {
struct TreeNode_140fa0600 {
    uint64_t keys[6];
    TreeNode_140fa0600* children[7];
    uint32_t keyCount;
};

struct TreeSplit_140fa0600 {
    uint64_t key;
    TreeNode_140fa0600* right;
    TreeSplit_140fa0600() : right(0) {}
};

struct TreePosition_140fa0600 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_140fa0600(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_140fa0600;
void* FUN_141b138a0(Tree_140fa0600* tree, uint32_t blockSize);
bool FUN_140f9d9d0(Tree_140fa0600* tree, TreeNode_140fa0600* node, uint32_t& splitNeeded,
                   TreeSplit_140fa0600& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_140fa0600& position, bool replace);

struct Tree_140fa0600 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_140fa0600* root;
    TreeNode_140fa0600* freeList;

    TreeNode_140fa0600* AllocNode() {
        TreeNode_140fa0600* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_140fa0600*)FUN_141b138a0(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool FUN_140fa0600(Tree_140fa0600* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_140fa0600* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_140fa0600* oldRoot = tree->root;
    TreeSplit_140fa0600 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_140fa0600 position(&found);
    bool inserted = FUN_140f9d9d0(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_140fa0600* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_140fa0600

// @f4 0x140fa0720
namespace f4m_140fa0720 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_140fa0720
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_140fa0720* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_140fa0720
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_140fa0720* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_140fa0720* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_140f9df90(ScatterEntry_140fa0720* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_140f9fff0();  // grows the table

	bool FUN_140fa0720(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_140fa0720::FUN_140fa0720(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_140f9df90(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_140f9fff0();
	return result == 1;
}
}   // namespace f4m_140fa0720

// @f4 0x140fa0820
namespace f4m_140fa0820 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_140fa0820(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_140fa0820

// @f4 0x140fa0890
namespace f4m_140fa0890 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<uint32_t>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::FUN_1414d7140(allocator, this, newCapacity, sizeof(uint32_t));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_140fa0890

// @f4 0x140fa08f0
namespace f4m_140fa08f0 {
// src: Havok (hkArrayBase<T>::_setSize for a 4-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element140fa08f0
{
    char data[0x4];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase140fa08f0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase140fa08f0<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase140fa08f0<Element140fa08f0>;
}   // namespace f4m_140fa08f0

// @f4 0x140fa0970
namespace f4m_140fa0970 {
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

template<typename ARRAY>
struct hkBitFieldStorage
{
    ARRAY m_words;
    int m_numBits;
};

template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x140fa0970
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

template void hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace f4m_140fa0970

// @f4 0x140fa0bf0
namespace f4m_140fa0bf0 {
// Reasoned: fills count 32-bit values.
void FUN_140fa0bf0(uint32_t* values, uint32_t value, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        *values++ = value;
}
}   // namespace f4m_140fa0bf0

// @f4 0x140fa0c10
namespace f4m_140fa0c10 {
struct Container_140fa0c10 {
    char pad00[0xc];
    uint32_t capacityAndFlags;   // 0x0c
};

extern char DAT_14382a4d0;
void FUN_1414d7140(uint32_t* result, void* info, Container_140fa0c10* self, int newCapacity, int mode);

uint32_t* FUN_140fa0c10(Container_140fa0c10* self, uint32_t* result, int wanted)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < wanted)
    {
        int grown = capacity * 2;
        if (wanted < grown)
            wanted = grown;
        FUN_1414d7140(result, &DAT_14382a4d0, self, wanted, 4);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_140fa0c10

// @f4 0x140fa0c70
namespace f4m_140fa0c70 {
typedef int32_t hkResult;

// Reserves room in a Havok array and reports success through result.
// src: reasoned name
extern "C" hkResult* FUN_1414d7140(hkResult* result, void* allocator, void* array, int numElem, int elemSize);

// The engine's default array allocator.  src: reasoned name
extern "C" uint8_t DAT_14382a4d0[];

// A bit set: a word array plus the bit count it currently represents.
// src: reasoned name
struct BitArray
{
    uint32_t* m_pWords;             // 0x00
    int32_t m_iSize;                // 0x08
    uint32_t m_uiCapacityAndFlags;  // 0x0c
    int32_t m_iBitCount;            // 0x10
};

// src: reasoned name — sets the bit count and grows the word array to fit.
void FUN_140fa0c70(BitArray* self, void* unused, int32_t bitCount)
{
    int32_t& count = self->m_iBitCount;
    count = bitCount;

    int32_t words = (bitCount + 31) >> 5;
    int32_t capacity = (int32_t)(self->m_uiCapacityAndFlags & 0x3fffffff);

    if (capacity < words)
    {
        int32_t grow = words;
        int32_t doubled = capacity + capacity;
        if (grow < doubled)
            grow = doubled;

        hkResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, self, grow, 4);
    }

    self->m_iSize = words;
}
}   // namespace f4m_140fa0c70

// @f4 0x140fa0ce0
namespace f4m_140fa0ce0 {
// src: Havok (hkBitField: hkArray<hkUint32> words plus the bit count): resizes to numBits bits, keeping one 32-bit
// word per 32 bits (hkArray::setSize through hkArrayUtil::_reserve with the container allocator when it must grow).
// The first argument is not used.

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct WordArray140fa0ce0
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            FUN_1414d7140(DAT_14382a4d0, this, newCapacity, sizeof(uint32_t));
        }
        m_size = n;
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitField140fa0ce0
{
public:
    void resize(int unused, int numBits);

    WordArray140fa0ce0 m_words;   // 00
    int m_numBits;                // 10
};

void hkBitField140fa0ce0::resize(int unused, int numBits)
{
    m_numBits = numBits;
    m_words.setSize((numBits + 31) >> 5);
}
}   // namespace f4m_140fa0ce0

// @f4 0x140fa0d50
namespace f4m_140fa0d50 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<uint32_t, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(uint32_t));
    }
    m_size = n;
}
}   // namespace f4m_140fa0d50

// @f4 0x140fa0f10
namespace f4m_140fa0f10 {
// src: Havok (hkBitField::setSizeAndFill shape: hkArray<hkUint32> words plus the bit count). Reserves one 32-bit
// word per 32 bits (hkArrayUtil::_reserve with the container allocator); on failure returns HK_FAILURE, otherwise
// resizes and fills the bits (FUN_140fa0db0) and returns HK_SUCCESS.

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    bool operator!=(int value) const { return m_enum != value; }

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct WordArray140fa0f10
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            return FUN_1414d7140(DAT_14382a4d0, this, newCapacity, sizeof(uint32_t));
        }
        return hkResult(0);
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitField140fa0f10
{
public:
    hkResult setSizeAndFill(int startBit, int numBits, int fillValue);
    void FUN_140fa0db0(int startBit, int numBits, int fillValue);

    WordArray140fa0f10 m_words;   // 00
    int m_numBits;                // 10
};

hkResult hkBitField140fa0f10::setSizeAndFill(int startBit, int numBits, int fillValue)
{
    hkResult result = m_words.reserve((numBits + 31) >> 5);
    if (result != 0)
        return hkResult(1);
    FUN_140fa0db0(startBit, numBits, fillValue);
    return hkResult(0);
}
}   // namespace f4m_140fa0f10
