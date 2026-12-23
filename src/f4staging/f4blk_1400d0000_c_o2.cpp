// src/f4staging/f4blk_1400d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <float.h>

// @f4 0x1400dc090
namespace f4m_1400dc090 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400dc090(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSRefAliasInstanceDataArray::FUN_1400dc090(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(BGSRefAliasInstanceData) */);
    size -= count;
}
}   // namespace f4m_1400dc090

// @f4 0x1400dc0f0
namespace f4m_1400dc0f0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1400dc0f0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1400dc0f0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1400dc0f0

// @f4 0x1400dc180
namespace f4m_1400dc180 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400dc180(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraGuardedRefData_GuardInfoArray::FUN_1400dc180(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
    size -= count;
}
}   // namespace f4m_1400dc180

// @f4 0x1400dc1e0
namespace f4m_1400dc1e0 {
class TESObjectREFR;
class BGSKeyword;
class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;
    };
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> LinkArray;
typedef BSTArrayIterator<ExtraLinkedRef::LinkedRef> LinkIterator;

template<>
// src: PC_PDB_2019 0x1400dc1e0
LinkIterator LinkArray::RemoveFast(LinkIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ExtraLinkedRef::LinkedRef));
    --size;
    return LinkIterator(*this, index);
}
}   // namespace f4m_1400dc1e0

// @f4 0x1400dc2a0
namespace f4m_1400dc2a0 {
// A 16-byte element.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

// Storage that keeps one element inside itself and moves to the heap when it grows past it.
// src: modding community (BSTSmallArrayHeapAllocator layout)
struct SmallArrayStorage {
    Item* GetData() { return local ? reinterpret_cast<Item*>(&storage) : storage.heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union Storage {
        Item* heap;
        uint64_t inlineItem[2];
    } storage;
};

// Small array of the elements.
struct ItemSmallArray : SmallArrayStorage, BSTArrayBase {
    void FUN_1400dc2a0(uint32_t index, uint32_t count);
};

// Removes count elements at an index without keeping the order: the gap is filled with elements from the end.
void ItemSmallArray::FUN_1400dc2a0(uint32_t index, uint32_t count)
{
    uint32_t after = size - index - count;
    uint32_t moved = after < count ? after : count;
    uint32_t source = size - moved;
    MoveItems(GetData(), index, source, moved, sizeof(Item));
    size -= count;
}
}   // namespace f4m_1400dc2a0

// @f4 0x1400dc300
namespace f4m_1400dc300 {
void FUN_1400dc300(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}
}   // namespace f4m_1400dc300

// @f4 0x1400dc360
namespace f4m_1400dc360 {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400dc360(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void AITimeStampArray::FUN_1400dc360(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(AITimeStamp) */);
    size -= count;
}
}   // namespace f4m_1400dc360

// @f4 0x1400dc3c0
namespace f4m_1400dc3c0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_1400b48f0(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1400dc3c0(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_1400b48f0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1400dc3c0

// @f4 0x1400dc450
namespace f4m_1400dc450 {
// FUN_1400dc450: removes the first item of a simple list whose head node is kept in place: the second node's item and
// link move into the head, and that node is handed to the given deleter (with its context) or, without one, destroyed
// (FUN_1400d29f0) and its memory returned to the heap. An empty list just clears the head's item. The list and its
// nodes are private stand-ins in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_1400d29f0(ListNode* node);   // the node's destructor

struct SimpleList
{
    void FUN_1400dc450(NodeDeleter deleter, void* context);

    ListNode head;
};

void SimpleList::FUN_1400dc450(NodeDeleter deleter, void* context)
{
    ListNode* second = head.next;
    if (second)
    {
        head.next = second->next;
        head.item = second->item;
        second->next = 0;
        if (deleter)
        {
            deleter(second, context);
        }
        else
        {
            FUN_1400d29f0(second);
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        head.item = 0;
    }
}
}   // namespace f4m_1400dc450

// @f4 0x1400dc4d0
namespace f4m_1400dc4d0 {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b137e0(void* block);
};

// A stand-in for BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier> (24 bytes, read from the page size).  src: reasoned
struct BSTTupleBSTTupleBSFixedStringBoolSubgraphIdentifierItem {
    uint8_t bytes[0x18];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBSTTupleBSFixedStringBoolSubgraphIdentifierItem, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        FUN_141b137e0(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1400dc4d0

// @f4 0x1400dc640
namespace f4m_1400dc640 {
// addr: 0x1400dc640
// src: reasoned name -- save buffer raw write of a 16 byte block

struct Vec4_1400dc640
{
    float x, y, z, w;
};

struct Layout_1400dc640
{
    uint8_t pad[8];
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveGameBuffer : public Layout_1400dc640
{
public:
    void SaveDataEndian(const void* data, uint32_t size, uint32_t type, uint32_t meta);
    void SaveData16(const void* data, uint32_t size, uint32_t meta);
    void Put(Vec4_1400dc640 value, uint32_t size)
    {
        uint32_t next = position + size;
        if (next > capacity)
            ExpandBuffer(next);
        *reinterpret_cast<Vec4_1400dc640*>(buffer + position) = value;
        position = next;
    }

protected:
    void ExpandBuffer(uint32_t newSize);
};

void BGSSaveGameBuffer::SaveData16(const void* data, uint32_t size, uint32_t meta)
{
    if (size == 16)
    {
        Put(*static_cast<const Vec4_1400dc640*>(data), size);
    }
    else
    {
        SaveDataEndian(data, size, 4, meta);
    }
}
}   // namespace f4m_1400dc640

// @f4 0x1400dc6b0
namespace f4m_1400dc6b0 {
extern "C" void FUN_140d0a110(void* buffer, uint32_t requiredSize);
extern "C" void FUN_140d09eb0(void* buffer, const void* source, uint32_t sourceSize,
                             uint32_t valueSize, uint32_t flags);

// src: reasoned name from the eight-byte append and size conversion paths.
void AppendEightByteValue(void* buffer, const void* source, uint32_t sourceSize, uint32_t flags)
{
    if (sourceSize == 8) {
        const uint64_t value = *static_cast<const uint64_t*>(source);
        uint8_t* const fields = static_cast<uint8_t*>(buffer);
        uint32_t& size = *reinterpret_cast<uint32_t*>(fields + 0x14);
        const uint32_t newSize = size + sourceSize;

        if (newSize > *reinterpret_cast<const uint32_t*>(fields + 0x10)) {
            FUN_140d0a110(buffer, newSize);
        }

        uint8_t* const data = *reinterpret_cast<uint8_t**>(fields + 0x08);
        *reinterpret_cast<uint64_t*>(data + size) = value;
        size = newSize;
    } else {
        FUN_140d09eb0(buffer, source, sourceSize, 8, flags);
    }
}
}   // namespace f4m_1400dc6b0

// @f4 0x1400dc720
namespace f4m_1400dc720 {
struct ByteBuffer {
    void* allocator;
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;

    void FUN_140d0a110(uint32_t requiredSize);
    void FUN_140d09eb0(const void* source, uint32_t length, uint32_t alignment, uint32_t mode);
    void FUN_1400dc720(const void* source, uint32_t length, uint32_t mode);
};

void ByteBuffer::FUN_1400dc720(const void* source, uint32_t length, uint32_t mode) {
    if (length == sizeof(uint64_t)) {
        uint64_t value;
        memcpy(&value, source, sizeof(value));
        const uint32_t nextSize = size + length;
        if (nextSize > capacity)
            FUN_140d0a110(nextSize);
        memcpy(data + size, &value, sizeof(value));
        size = nextSize;
    } else {
        FUN_140d09eb0(source, length, sizeof(uint64_t), mode);
    }
}
}   // namespace f4m_1400dc720

// @f4 0x1400dc7a0
namespace f4m_1400dc7a0 {
extern "C" bool FUN_141b10f40(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    uint32_t capacity,
    uint32_t minimumCapacity,
    uint32_t itemSize);

// src: reasoned name
bool Reserve16ByteArrayStorage(BSTArrayHeapAllocator* storage, uint32_t minimumCapacity)
{
    const uint32_t capacity = storage->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(storage);
    return FUN_141b10f40(
        reinterpret_cast<BSTArrayBase*>(storage + 1),
        allocator, capacity, minimumCapacity, 16);
}
}   // namespace f4m_1400dc7a0

// @f4 0x1400dc7e0
namespace f4m_1400dc7e0 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace f4m_1400dc7e0

// @f4 0x1400dc820
namespace f4m_1400dc820 {
struct SubGraphData;  // SubGraphData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>
struct SubGraphDataArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubGraphDataArraySmall112::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 112  /* sizeof(SubGraphData) */);
}
}   // namespace f4m_1400dc820

// @f4 0x1400dc860
namespace f4m_1400dc860 {
struct SubgraphHandle;  // SubgraphHandle

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>
struct SubgraphHandleArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubgraphHandleArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(SubgraphHandle) */);
}
}   // namespace f4m_1400dc860

// @f4 0x1400dc8a0
namespace f4m_1400dc8a0 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_1400dc8a0

// @f4 0x1400dc8e0
namespace f4m_1400dc8e0 {
struct BSFixedString;  // BSFixedString
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSFixedStringArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSFixedString) */);
}
}   // namespace f4m_1400dc8e0

// @f4 0x1400dc940
namespace f4m_1400dc940 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1400d9ff0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1400dc940(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1400d9ff0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1400dc940

// @f4 0x1400dca90
namespace f4m_1400dca90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1400da050(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1400dca90(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1400da050(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1400dca90

// @f4 0x1400dcbe0
namespace f4m_1400dcbe0 {
struct HashMap_1400dcbe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1400d0080(HashMap_1400dcbe0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1400db360(HashMap_1400dcbe0* map);

void FUN_1400dcbe0(HashMap_1400dcbe0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1400d0080(map, map->entries, keyHash, key, value, &result))
        FUN_1400db360(map);
}
}   // namespace f4m_1400dcbe0

// @f4 0x1400dcc70
namespace f4m_1400dcc70 {
struct HashMap_1400dcc70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1400d01f0(HashMap_1400dcc70* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1400db470(HashMap_1400dcc70* map);

void FUN_1400dcc70(HashMap_1400dcc70* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1400d01f0(map, map->entries, keyHash, key, value, &result))
        FUN_1400db470(map);
}
}   // namespace f4m_1400dcc70

// @f4 0x1400dce00
namespace f4m_1400dce00 {
struct Arg2;
struct Arg1;

struct Memberc_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0xc];
	Memberc_Arg2 kc;
};

struct Memberc_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc];
	Memberc_Arg1 kc;
};

void FUN_1400dce30(unsigned __int64, Arg1*, void*, Arg2*, void*, unsigned char);

void FUN_1400dce00(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, unsigned char auiArg3)
{
	FUN_1400dce30(auiArg0, apArg1, &apArg1->kc, apArg2, &apArg2->kc, (unsigned char)auiArg3);
}
}   // namespace f4m_1400dce00

// @f4 0x1400dce30
namespace f4m_1400dce30 {
struct CurveVector {
    float x, y, z;
    float PlanarLengthSquared() const { return x * x + y * y; }

    CurveVector() {}
    CurveVector(float a, float b, float c) : x(a), y(b), z(c) {}
    CurveVector(const CurveVector& other) : x(other.x), y(other.y), z(other.z) {}

    CurveVector& operator=(const CurveVector& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    CurveVector& operator+=(const CurveVector& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    CurveVector& operator-=(const CurveVector& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    CurveVector operator*(float scale) const {
        return CurveVector(scale * x, scale * y, scale * z);
    }
};

struct HermiteSegment {
    CurveVector cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
};

void FUN_1400dce30(HermiteSegment& segment, const CurveVector& start, const CurveVector& startTangent,
                   const CurveVector& end, const CurveVector& endTangent, bool disableProjection)
{
    segment.cubic = start * 2.0f;
    segment.cubic += end * -2.0f;
    segment.cubic += startTangent * 1.0f;
    segment.cubic += endTangent * 1.0f;
    segment.quadratic = start * -3.0f;
    segment.quadratic += end * 3.0f;
    segment.quadratic += startTangent * -2.0f;
    segment.quadratic += endTangent * -1.0f;
    segment.linear = startTangent;
    segment.origin = start;
    segment.displacement = end;
    segment.displacement -= start;

    if (disableProjection) {
        segment.inversePlanarLengthSquared = FLT_MAX;
        return;
    }
    const float lengthSquared = segment.displacement.PlanarLengthSquared();
    if (lengthSquared > 0.001f)
        segment.inversePlanarLengthSquared = 1.0f / lengthSquared;
    else
        segment.inversePlanarLengthSquared = FLT_MAX;
}
}   // namespace f4m_1400dce30
