// src/f4staging/f4blk_141b70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x141b7b0a0
namespace f4m_141b7b0a0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141b7b0a0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141b7b0a0

// @f4 0x141b7b250
namespace f4m_141b7b250 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_141b7b250(BSTEventSink* sink);
};

void BSTEventSource::FUN_141b7b250(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141b7b250

// @f4 0x141b7b400
namespace f4m_141b7b400 {
void FUN_141b7b400(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141b7b400

// @f4 0x141b7b460
namespace f4m_141b7b460 {
void FUN_141b7b460(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b7b460

// @f4 0x141b7b4c0
namespace f4m_141b7b4c0 {
void FUN_141b7b4c0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b7b4c0

// @f4 0x141b7b520
namespace f4m_141b7b520 {
void FUN_141b7b520(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b7b520

// @f4 0x141b7b580
namespace f4m_141b7b580 {
void FUN_141b7b580(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b7b580

// @f4 0x141b7b5e0
namespace f4m_141b7b5e0 {
struct Block_141b7b5e0 {
    uint64_t raw[0x500 / 8];
    Block_141b7b5e0* next;
};

struct BlockQueue_141b7b5e0 {
    uint64_t unk00;
    Block_141b7b5e0* head;
    Block_141b7b5e0** tailPtr;
    Block_141b7b5e0* tail;
    Block_141b7b5e0* freeList;
    uint64_t unk28;
    Block_141b7b5e0* cur;

    void FUN_141b138c0(Block_141b7b5e0* blk);
    void FUN_141b7b5e0(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_141b7b5e0::FUN_141b7b5e0(bool freeBlock) {
    Block_141b7b5e0* blk = head;
    Block_141b7b5e0* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        FUN_141b138c0(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_141b7b5e0

// @f4 0x141b7b660
namespace f4m_141b7b660 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x500];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_141b7b660(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x500) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x508);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x28;
    return slot;
}
}   // namespace f4m_141b7b660

// @f4 0x141b7b740
namespace f4m_141b7b740 {
namespace BSResource {
struct FileID {
    unsigned uiFile;
    unsigned uiExt;
};

struct ID : FileID {
    unsigned uiDir;
};

namespace Archive2 {
class Index {
public:
    struct NameIDAccess;
};
}
}

template<class Container, class Access>
struct BSTSmallIndexScatterTableTraits {
    typedef Container ContainerType;
};

class BSTSmallIndexScatterTableUtil {
public:
    static unsigned* NewTable(unsigned capacity);
    static void DeleteTable(unsigned* table);
};

template<class Traits>
class BSTSmallIndexScatterTable {
    Traits traits;
    unsigned* table;
    unsigned capacity;
    unsigned mask;
    unsigned freeCount;
    unsigned freeIndex;

    void Resize(const typename Traits::ContainerType& arContainer);
};

typedef BSTSmallIndexScatterTableTraits<BSResource::ID*, BSResource::Archive2::Index::NameIDAccess> NameTraits;

// src: PC_PDB_2019 0x141b7b740
template<>
void BSTSmallIndexScatterTable<NameTraits>::Resize(BSResource::ID* const& arContainer)
{
    const unsigned oldCapacity = capacity;
    const unsigned doubled = oldCapacity * 2;
    const unsigned newCapacity = doubled > 2 ? doubled : 2;
    unsigned* oldTable = table;
    table = BSTSmallIndexScatterTableUtil::NewTable(newCapacity);
    capacity = freeCount = newCapacity;
    freeIndex = mask = newCapacity - 1;

    for (unsigned i = 0; i < oldCapacity; ++i) {
        const unsigned index = oldTable[i] >> 16;
        if (index == 0xffff)
            continue;

        const unsigned home = arContainer[index].uiFile & mask;
        if (table[home] == ~0u) {
            table[home] = (index << 16) | 0xffff;
            --freeCount;
            continue;
        }
        if (!freeCount)
            continue;
        do {
            freeIndex = (freeIndex - 1) & mask;
        } while (table[freeIndex] != ~0u);
        const unsigned vacant = freeIndex;
        const unsigned occupant = table[home];
        unsigned parent = arContainer[occupant >> 16].uiFile & mask;
        if (parent == home) {
            table[vacant] = (index << 16) | (occupant & 0xffff);
            table[home] = (table[home] & 0xffff0000) | vacant;
        } else {
            for (;;) {
                const unsigned next = table[parent] & 0xffff;
                if (next == home)
                    break;
                parent = next;
            }
            table[vacant] = occupant;
            table[parent] = (table[parent] & 0xffff0000) | vacant;
            table[home] = (index << 16) | 0xffff;
        }
        --freeCount;
    }
    BSTSmallIndexScatterTableUtil::DeleteTable(oldTable);
}
}   // namespace f4m_141b7b740

// @f4 0x141b7b8d0
namespace f4m_141b7b8d0 {
struct EntryKey {
    __forceinline uint64_t Id() const {
        return (static_cast<uint64_t>(high) << 32) | low;
    }

    uint32_t low;
    uint32_t high;
    uint32_t type;
};

__forceinline bool KeyGreater(const EntryKey& left, const EntryKey& right) {
    return (left.Id() > right.Id()) & (left.type == right.type) | (left.type > right.type);
}

__forceinline bool KeyEqual(const EntryKey& left, const EntryKey& right) {
    return (left.Id() == right.Id()) & (left.type == right.type);
}

struct KeyedEntry {
    EntryKey key;
    uint8_t unk0c[0x1c];
};

struct KeyedTable {
    bool FUN_141b7b8d0(const EntryKey& key, uint32_t* index);

    KeyedEntry entries[0x66];
    uint8_t unkff0[0xc];
    uint32_t count;
};

// Binary-searches the table; stores the insertion index and returns whether key exists.
bool KeyedTable::FUN_141b7b8d0(const EntryKey& key, uint32_t* index) {
    uint32_t total = count & 0x7fffffff;
    uint32_t low = 0;
    uint32_t high = total;
    while (low < high) {
        uint32_t middle = (high + low) >> 1;
        if (!KeyGreater(key, entries[middle].key)) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    *index = high;
    return high < total && KeyEqual(entries[high].key, key);
}
}   // namespace f4m_141b7b8d0

// @f4 0x141b7b9f0
namespace f4m_141b7b9f0 {
struct Triple
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    Triple unknown000[204];
    void* unknown990[1];
};

void FUN_141b7b9f0(Object* object, const Triple* source, void* value, uint32_t index)
{
    Triple* destination = &object->unknown000[index];
    if (destination != nullptr)
    {
        destination->unknown000 = source->unknown000;
        destination->unknown004 = source->unknown004;
        destination->unknown008 = source->unknown008;
    }
    object->unknown990[index + 1] = value;
}
}   // namespace f4m_141b7b9f0

// @f4 0x141b7ba90
namespace f4m_141b7ba90 {
struct ResourceID_141b7ba90
{
    uint32_t id;
    uint32_t type;
    uint32_t flags;
};

struct InteriorNode_141b7ba90
{
    ResourceID_141b7ba90 KeyA[204];
    uint8_t pad0990[8];
    uint64_t uiPageIndexA[205];
};

extern "C" void* DAT_142c18040;

// src: PC_PDB_2019 0x141b7ba90
void FUN_141b7ba90(InteriorNode_141b7ba90* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count)
    {
        unsigned int keyBytes = count * sizeof(ResourceID_141b7ba90);
        unsigned int indexBytes = count * sizeof(uint64_t);
        ((errno_t (*)(void*, size_t, const void*, size_t))DAT_142c18040)(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        ((errno_t (*)(void*, size_t, const void*, size_t))DAT_142c18040)(apNode->uiPageIndexA + auiStart + 1, indexBytes, apNode->uiPageIndexA + auiStart, indexBytes);
    }
}
}   // namespace f4m_141b7ba90

// @f4 0x141b7bb50
#pragma push_macro("memmove_s")
namespace f4m_141b7bb50 {
extern int (__cdecl *DAT_142c18040)(void*, size_t, const void*, size_t);
#define memmove_s DAT_142c18040

struct Element_141b7bb50
{
    char data[0x28];
};

Element_141b7bb50* FUN_141b74590(Element_141b7bb50* self, const Element_141b7bb50* source) throw();

struct SmallArray_141b7bb50
{
    Element_141b7bb50 items[0x66];
    uint32_t pad[3];
    uint32_t countAndFlag;      // 0xffc

    bool FUN_141b7bb50(const Element_141b7bb50* element, uint32_t index);
};

bool SmallArray_141b7bb50::FUN_141b7bb50(const Element_141b7bb50* element, uint32_t index)
{
    uint32_t count = countAndFlag & 0x7fffffff;
    if (count < 0x66)
    {
        uint32_t move = count - index;
        if (move != 0)
        {
            uint32_t bytes = move * sizeof(Element_141b7bb50);
            memmove_s(&items[(uint64_t)index + 1], bytes, &items[index], bytes);
        }
        Element_141b7bb50* slot = &items[index];
        if (slot)
            FUN_141b74590(slot, element);
        uint32_t newCount = count + 1;
        countAndFlag = newCount | 0x80000000;
        return true;
    }
    return false;
}
}   // namespace f4m_141b7bb50
#pragma pop_macro("memmove_s")

// @f4 0x141b7bbe0
namespace f4m_141b7bbe0 {
struct PathPoint {
    float x;
    float y;
    float z;
};

struct PathBuffer {
    bool FUN_141b7bbe0(const PathPoint* point, void* data, uint32_t index);

    PathPoint points[0xcc];
    void* data[0xcd];
    uint32_t unkff8;
    uint32_t count;
};

void FUN_141b7ba90(PathBuffer* buffer, uint32_t index, uint32_t count);

// Inserts a point (and its data) at index when there is room.
bool PathBuffer::FUN_141b7bbe0(const PathPoint* point, void* pointData, uint32_t index) {
    uint32_t current = count;
    bool hasRoom = current < 0xcc;
    if (hasRoom) {
        FUN_141b7ba90(this, index, current);
        new (&points[index]) PathPoint(*point);
        data[index + 1] = pointData;
        count = current + 1;
    }
    return hasRoom;
}
}   // namespace f4m_141b7bbe0

// @f4 0x141b7bc80
namespace f4m_141b7bc80 {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::FileID, 8 bytes; field names reasoned: the file and extension name hashes)
    struct FileID
    {
        // Q14: member-wise copy (the game copies an ID as three 4-byte moves)
        FileID(const FileID& arID) : uiFile(arID.uiFile), uiExt(arID.uiExt) {}

        unsigned int uiFile;   // 00
        unsigned int uiExt;    // 04
    };

    // src: PC_PDB_2019 (BSResource::ID : FileID, 12 bytes, uiDir at 8)
    struct ID : public FileID
    {
        // Q14: member-wise copy (the game copies an ID as three 4-byte moves)
        ID(const ID& arID) : FileID(arID), uiDir(arID.uiDir) {}

        unsigned int uiDir;    // 08
    };
}

namespace BSBTreeFile
{
    template <class Key, unsigned int PageSize>
    struct PageBasics
    {
        // src: reasoned (204 keys and 205 page indices fill the PDB's 4088-byte InteriorNode of a 4096-byte page)
        enum
        {
            kMaxKeys = (PageSize - 2 * sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64))
        };

        // src: PC_PDB_2019 (BSBTreeFile::PageBasics<BSResource::ID,4096>::InteriorNode, 4088 bytes)
        struct InteriorNode
        {
            Key KeyA[kMaxKeys];                                // 000
            unsigned __int64 uiPageIndexA[kMaxKeys + 1];       // 990
        };

        // src: reasoned (the entry count is the last word of each page, after the node)
        static unsigned int& Count(InteriorNode* apNode)
        {
            return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(apNode) + PageSize - sizeof(unsigned int));
        }

        // The keys are moved as raw memory.
        static void CopyKey(Key& arDest, const Key& arSource) { memcpy_s(&arDest, sizeof(Key), &arSource, sizeof(Key)); }

        static void MoveLeft(InteriorNode* apNode, unsigned int auiDest, unsigned int auiSource, unsigned int auiCount);
        static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDest, InteriorNode* __restrict apSource,
                               unsigned int auiSource, unsigned int auiCount);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode, const Key& arKey,
                                    unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent,
                                    unsigned int auiParentPos);
    };

    // Moves keys from the full node apNode into its left sibling apLeft (through the separator in apParent) to make
    // room for arKey and its page index at auiPos. Fails when the left sibling is full too.
    // src: PC_PDB_2019 0x141b7bc80
    template <class Key, unsigned int PageSize>
    bool PageBasics<Key, PageSize>::TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                                    const Key& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos,
                                                    InteriorNode* __restrict apParent, unsigned int auiParentPos)
    {
        bool bRoom = Count(apLeft) < kMaxKeys;
        if (bRoom)
        {
            unsigned int uiLeftCount = Count(apLeft);
            unsigned int uiMid = (uiLeftCount + kMaxKeys) / 2;
            unsigned int uiShift = kMaxKeys - uiMid;
            unsigned int uiMoved = uiShift - 1;
            Key* pSeparator = (apParent->KeyA + auiParentPos) - 1;
            CopyKey(apLeft->KeyA[uiLeftCount], *pSeparator);
            unsigned int uiDest = uiLeftCount + 1;
            apLeft->uiPageIndexA[uiDest] = apNode->uiPageIndexA[0];
            if (uiMoved < auiPos)
            {
                MoveToNode(apLeft, uiDest, apNode, 0, uiMoved);
                CopyKey(*pSeparator, apNode->KeyA[uiMoved]);
                apNode->uiPageIndexA[0] = apNode->uiPageIndexA[uiMoved + 1];
                // Q14: the new key's slot is written as auiPos - uiShift at each use (a named local gives other registers)
                MoveLeft(apNode, 0, uiShift, auiPos - uiShift);
                new (apNode->KeyA + (auiPos - uiShift)) Key(arKey);
                apNode->uiPageIndexA[auiPos - uiShift + 1] = auiPageIndex;
                MoveLeft(apNode, auiPos - uiShift + 1, auiPos, kMaxKeys - auiPos);
                Count(apNode) = uiMid + 1;
                Count(apLeft) = uiLeftCount + uiShift;
            }
            else if (uiMoved == auiPos)
            {
                new (pSeparator) Key(arKey);
                apNode->uiPageIndexA[0] = auiPageIndex;
                MoveToNode(apLeft, uiDest, apNode, 0, uiMoved);
                MoveLeft(apNode, 0, uiMoved, kMaxKeys - uiMoved);
                Count(apNode) = uiMid + 1;
                Count(apLeft) = uiLeftCount + uiShift;
            }
            else
            {
                CopyKey(*pSeparator, apNode->KeyA[uiMoved]);
                apNode->uiPageIndexA[0] = apNode->uiPageIndexA[uiMoved + 1];
                MoveToNode(apLeft, uiDest, apNode, 0, auiPos);
                uiDest += auiPos;
                new (apLeft->KeyA + uiDest) Key(arKey);
                apLeft->uiPageIndexA[uiDest + 1] = auiPageIndex;
                MoveToNode(apLeft, uiDest + 1, apNode, auiPos, uiMoved - auiPos);
                MoveLeft(apNode, 0, uiShift, uiMid);
                Count(apNode) = uiMid;
                Count(apLeft) = uiLeftCount + uiShift + 1;
            }
        }
        return bRoom;
    }

    template bool PageBasics<BSResource::ID, 4096>::TryOverflowLeft(InteriorNode* __restrict, InteriorNode* __restrict,
                                                                    const BSResource::ID&, unsigned __int64, unsigned int,
                                                                    InteriorNode* __restrict, unsigned int);
}
}   // namespace f4m_141b7bc80

// @f4 0x141b7bf60
namespace f4m_141b7bf60 {
struct TreeKey {
  unsigned file;
  unsigned extension;
  unsigned directory;
  TreeKey(const TreeKey &key)
      : file(key.file), extension(key.extension), directory(key.directory) {}
  void copyFrom(const TreeKey &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveTreePage {
  TreeKey keys[204];
  ArchiveTreePage *children[205];
  unsigned char reserved[4];
  unsigned count;
};
typedef ArchiveTreePage TreePage;

extern void FUN_141b79580(TreePage *, unsigned dest, const TreePage *,
                          unsigned first, unsigned count);
extern void FUN_141b794b0(TreePage *, unsigned first, unsigned dest,
                          unsigned count);
extern void FUN_141b7ba90(TreePage *, unsigned first, unsigned last);

extern "C" void *DAT_142c18048;

bool FUN_141b7bf60(TreePage * __restrict right, TreePage *page, const TreeKey &key,
                   TreePage *child, unsigned index, TreePage *parent,
                   unsigned parentChild) {
  const unsigned capacity = 204;
  unsigned oldCount = right->count;
  bool room = oldCount < capacity;
  if (room) {
    unsigned middle = (oldCount + capacity) / 2;
    unsigned transfer = capacity - middle;
    unsigned retained = middle + 1;
    FUN_141b794b0(right, 0, transfer, oldCount);
    right->children[transfer] = right->children[0];
    (right->keys + transfer)[-1].copyFrom(parent->keys[parentChild]);
    if (index < retained) {
      FUN_141b79580(right, 0, page, retained, transfer - 1);
      right->children[0] = page->children[retained];
      (parent->keys + parentChild)->copyFrom(page->keys[middle]);
      FUN_141b7ba90(page, index, middle);
      new (page->keys + index) TreeKey(key);
      page->children[index + 1] = child;
    } else if (retained == index) {
      new (parent->keys + parentChild) TreeKey(key);
      FUN_141b79580(right, 0, page, retained, transfer - 1);
      right->children[0] = child;
    } else {
      unsigned slot = index - retained - 1;
      (parent->keys + parentChild)->copyFrom(page->keys[retained]);
      right->children[0] = page->children[retained + 1];
      FUN_141b79580(right, 0, page, retained + 1, slot);
      new (right->keys + slot) TreeKey(key);
      right->children[slot + 1] = child;
      FUN_141b79580(right, slot + 1, page, index, capacity - index);
    }
    page->count = retained;
    right->count = oldCount + transfer;
  }
  return room;
}
}   // namespace f4m_141b7bf60
