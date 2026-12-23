// src/f4staging/f4blk_1400b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x1400b5000
namespace f4m_1400b5000 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator EraseUnordered(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::EraseUnordered(Iterator pos)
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
}   // namespace f4m_1400b5000

// @f4 0x1400b5090
namespace f4m_1400b5090 {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400b5090(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraPowerLinks_ElementArray::FUN_1400b5090(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(ExtraPowerLinks::Element) */);
    size -= count;
}
}   // namespace f4m_1400b5090

// @f4 0x1400b50f0
namespace f4m_1400b50f0 {
class TESFaction;
struct FACTION_RANK {
    TESFaction* faction;
    int8_t rank;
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
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRankArray;
typedef BSTArrayIterator<FACTION_RANK> FactionRankIterator;

template<>
// src: PC_PDB_2019 0x1400b50f0
FactionRankIterator FactionRankArray::RemoveFast(FactionRankIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(FACTION_RANK));
    --size;
    return FactionRankIterator(*this, index);
}
}   // namespace f4m_1400b50f0

// @f4 0x1400b5180
namespace f4m_1400b5180 {
struct FACTION_RANK;  // FACTION_RANK

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400b5180(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void FACTION_RANKArray::FUN_1400b5180(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(FACTION_RANK) */);
    size -= count;
}
}   // namespace f4m_1400b5180

// @f4 0x1400b51e0
namespace f4m_1400b51e0 {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400b51e0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraFollower_FollowerInfoArray::FUN_1400b51e0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
    size -= count;
}
}   // namespace f4m_1400b51e0

// @f4 0x1400b5240
namespace f4m_1400b5240 {
class BGSKeyword;
class ExtraLinkedRefChildren {
public:
    struct LinkedRefChild {
        BGSKeyword* keyword;
        unsigned childHandle;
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
typedef BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>> LinkArray;
typedef BSTArrayIterator<ExtraLinkedRefChildren::LinkedRefChild> LinkIterator;

template<>
// src: PC_PDB_2019 0x1400b5240
LinkIterator LinkArray::RemoveFast(LinkIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ExtraLinkedRefChildren::LinkedRefChild));
    --size;
    return LinkIterator(*this, index);
}
}   // namespace f4m_1400b5240

// @f4 0x1400b5300
namespace f4m_1400b5300 {
// A dynamic array with inline-or-heap storage: flags at 0 (bit 31 = inline),
// the block/inline storage at 0x08 and the shared size bookkeeping at 0x18.
struct InlineArray {
    uint32_t flags;     // 0x00
    uint32_t data04;    // 0x04
    void* data08;       // 0x08
    uint64_t data10;    // 0x10
    BSTArrayBase base;  // 0x18
};

void FUN_1400b5300(InlineArray* self, uint32_t from, uint32_t count)
{
    uint32_t size = self->base.size;
    uint32_t space = size - from - count;
    uint32_t moved = (space < count) ? space : count;
    uint32_t tail = size - moved;

    void* items = (self->flags & 0x80000000u) ? (void*)&self->data08 : self->data08;
    self->base.MoveItems(items, from, tail, moved, 16);
    self->base.size -= count;
}
}   // namespace f4m_1400b5300

// @f4 0x1400b5360
namespace f4m_1400b5360 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_1400b53d0(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_1400b5360(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_1400b5360(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_1400b53d0(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_1400b5360

// @f4 0x1400b53d0
namespace f4m_1400b53d0 {
// Removes a_count smart pointers starting at a_start without keeping order: releases them, then fills the gap with
// the elements from the end of the array.

class NiRefObject
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct RefPointerArray
{
	void FUN_1400b53d0(uint32_t a_start, uint32_t a_count);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void RefPointerArray::FUN_1400b53d0(uint32_t a_start, uint32_t a_count)
{
	uint32_t tail = base.size - a_start - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiRefObject** entry = static_cast<NiRefObject**>(allocator.data) + a_start;
	for (uint32_t i = 0; i < a_count; ++i) {
		NiRefObject* object = entry[i];
		if (object && _InterlockedDecrement(&object->refCount) == 0)
			object->DeleteThis(1);
	}
	base.MoveItems(allocator.data, a_start, base.size - moveCount, moveCount, sizeof(NiRefObject*));
	base.size -= a_count;
}
}   // namespace f4m_1400b53d0

// @f4 0x1400b5490
namespace f4m_1400b5490 {
struct MemoryManager;
struct ListItem;

struct ListNode
{
    ListItem* item;
    ListNode* next;
};

typedef void (*DestroyListNode)(ListNode*, void*);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1400aa700(ListNode* node);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeListNode(ListNode* node)
{
    FUN_1400aa700(node);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
}

void FUN_1400b5490(ListNode* head, DestroyListNode destroy, void* context)
{
    ListNode* successor = head->next;
    if (successor)
    {
        head->next = successor->next;
        head->item = successor->item;
        successor->next = 0;
        if (destroy)
            return destroy(successor, context);

        return FreeListNode(successor);
    }

    head->item = 0;
}
}   // namespace f4m_1400b5490

// @f4 0x1400b5510
namespace f4m_1400b5510 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct ListNode
{
    uint32_t value;
    ListNode* next;
};

typedef void (*ReleaseNode)(ListNode* node, void* context);

void FUN_1400b4c40(ListNode* node, ReleaseNode releaseNode, void* context);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_1400b5510(ListNode* head, ReleaseNode releaseNode, void* context)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (releaseNode)
            return releaseNode(next, context);

        FUN_1400b4c40(next, 0, 0);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, next, false);
    }

    head->value = 0;
}
}   // namespace f4m_1400b5510

// @f4 0x1400b55a0
namespace f4m_1400b55a0 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_1400b55a0 {
    uint8_t items[0xe00];
    Page_1400b55a0* next;
};

struct ChunkQueue_1400b55a0 {
    uint64_t unk00;
    Page_1400b55a0* head;
    Page_1400b55a0** tailNext;
    Page_1400b55a0* tail;
    Page_1400b55a0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1400b55a0(ChunkQueue_1400b55a0* queue, bool freePages) {
    Page_1400b55a0* cur = queue->head;
    Page_1400b55a0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1400b55a0

// @f4 0x1400b5620
namespace f4m_1400b5620 {
extern "C" {
extern BSSpinLock DAT_1458d06f8;
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);
void FUN_1400a7730(void* collection, void** entry);
}

// src: reasoned name
void UpdateCollectionUnderLock(void* owner, void* entry)
{
    FUN_1400244d0(&DAT_1458d06f8, 0);
    FUN_1400a7730(static_cast<uint8_t*>(owner) + 0x18, &entry);

    uint32_t count = DAT_1458d06f8.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0) {
        DAT_1458d06f8.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(
            (long*)&DAT_1458d06f8.lockCount,
            static_cast<long>(remaining), static_cast<long>(count));
    } else {
        _InterlockedDecrement(
            (long*)&DAT_1458d06f8.lockCount);
    }
}
}   // namespace f4m_1400b5620

// @f4 0x1400b5680
namespace f4m_1400b5680 {
extern "C" void FUN_140c66b90(void* self);
// src: PC_PDB_2019 0x1400b5680
void FUN_1400b5680(void* self) { FUN_140c66b90(self); }
}   // namespace f4m_1400b5680

// @f4 0x1400b5690
namespace f4m_1400b5690 {
struct Pool_1400b5690;

extern "C" void* FUN_141b138a0(Pool_1400b5690* pool, unsigned int size);

struct Block_1400b5690
{
    unsigned char data[0xe00];
    Block_1400b5690* next;
};

struct Pool_1400b5690
{
    unsigned char pad_0[0x10];
    Block_1400b5690** tail;
    Block_1400b5690* current;
    Block_1400b5690* recycled;
    unsigned char* cursor;
    Block_1400b5690* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_1400b5690(Pool_1400b5690* pool)
{
    Block_1400b5690* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0xe00)
    {
        Block_1400b5690* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_1400b5690*)FUN_141b138a0(pool, 0xe08);
        }
        if (fresh != 0)
        {
            Block_1400b5690** link = &fresh->next;
            *link = 0;
            Block_1400b5690** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x70;
    return result;
}
}   // namespace f4m_1400b5690

// @f4 0x1400b5790
namespace f4m_1400b5790 {
extern "C" {
void FUN_140d0a110(void* buffer, uint32_t capacity);
void FUN_140d09eb0(void* buffer, const uint8_t* source, uint32_t count,
                   uint32_t itemSize, uint32_t growth);
}

// src: reasoned name
void FUN_1400b5790(void* buffer, const uint8_t* source, uint32_t count,
                 uint32_t growth)
{
    if (count == 1) {
        const uint8_t value = *source;
        uint8_t* const fields = static_cast<uint8_t*>(buffer);
        uint32_t& size = *reinterpret_cast<uint32_t*>(fields + 0x14);
        const uint32_t newSize = size + 1;
        if (newSize > *reinterpret_cast<const uint32_t*>(fields + 0x10)) {
            FUN_140d0a110(buffer, newSize);
        }

        const uint32_t index = size;
        uint8_t* const data = *reinterpret_cast<uint8_t**>(fields + 0x08);
        data[index] = value;
        size = newSize;
    } else {
        FUN_140d09eb0(buffer, source, count, 1, growth);
    }
}
}   // namespace f4m_1400b5790

// @f4 0x1400b5800
namespace f4m_1400b5800 {
struct ByteBuffer
{
    void* vtable;
    unsigned char* bytes;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t requiredCapacity);
void FUN_140d09eb0(ByteBuffer* buffer, const void* source, uint32_t byteCount,
                   uint32_t elementSize, uint32_t writeFlags);

void FUN_1400b5800(ByteBuffer* buffer, const uint16_t& source, uint32_t byteCount, uint32_t writeFlags)
{
    if (byteCount == sizeof(uint16_t))
    {
        const uint16_t value = source;
        const uint32_t newSize = buffer->size + byteCount;
        if (newSize > buffer->capacity)
            FUN_140d0a110(buffer, newSize);
        memcpy(buffer->bytes + buffer->size, &value, sizeof(value));
        buffer->size = newSize;
    }
    else
    {
        FUN_140d09eb0(buffer, &source, byteCount, sizeof(uint16_t), writeFlags);
    }
}
}   // namespace f4m_1400b5800

// @f4 0x1400b5880
namespace f4m_1400b5880 {
extern "C" {
    void* FUN_141b41d40(void* p);
    void FUN_141b41fc0(void* self, void* v);
    void FUN_141b41e60(void* p);
}
void FUN_1400b5880(char* self)
{
    void* local;
    void* v = FUN_141b41d40(&local);
    FUN_141b41fc0(self + 0x18, v);
    FUN_141b41e60(&local);
}
}   // namespace f4m_1400b5880

// @f4 0x1400b58e0
namespace f4m_1400b58e0 {
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void FloatArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 4  /* sizeof(float) */);
}
}   // namespace f4m_1400b58e0

// @f4 0x1400b5920
namespace f4m_1400b5920 {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiAVObjectPtrArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(NiAVObject*));
}
}   // namespace f4m_1400b5920

// @f4 0x1400b5960
namespace f4m_1400b5960 {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void ExtraFollower_FollowerInfoArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
}
}   // namespace f4m_1400b5960

// @f4 0x1400b59a0
namespace f4m_1400b59a0 {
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

// BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>
struct SubgraphHandleArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubgraphHandleArraySmall16::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(SubgraphHandle) */);
}
}   // namespace f4m_1400b59a0

// @f4 0x1400b59e0
namespace f4m_1400b59e0 {
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BoolArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 1  /* sizeof(bool) */);
}
}   // namespace f4m_1400b59e0

// @f4 0x1400b5a30
namespace f4m_1400b5a30 {
struct SetEntry
{
    uint32_t key;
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

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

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
bool FUN_1400b5a30(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1400b5a30

// @f4 0x1400b5bd0
namespace f4m_1400b5bd0 {
struct BTreeNode
{
    uint32_t key;
    uint8_t unk04[0x1c];
    BTreeNode* child;
    void* value;
    uint8_t unk30[0x38];
    uint32_t count;
    uint8_t unk6C[0x14];
};

struct BTreeSplit
{
    uint32_t key;
    void* value;
};

struct BTreeInsertResult
{
    bool* found;
    int32_t added;
};

class BTree
{
public:
    void* unk00;
    int32_t size;
    int32_t allocated;
    BTreeNode* root;
    BTreeNode* freeList;

    BTreeNode* AllocateNode();
    bool FUN_1400b5bd0(void* key, void* value);
};

extern BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
extern bool FUN_1400a6530(BTree* tree, BTreeNode* node, int32_t* split, BTreeSplit* promoted, void* key, void* value,
                          BTreeInsertResult* result, bool replace);

inline BTreeNode* BTree::AllocateNode()
{
    BTreeNode* node = freeList;
    if (node)
    {
        freeList = node->child;
    }
    else
    {
        node = FUN_141b138a0(this, sizeof(BTreeNode));
        allocated += 8;
    }
    return node;
}

bool BTree::FUN_1400b5bd0(void* key, void* value)
{
    if (!root)
    {
        BTreeNode* node = AllocateNode();
        node->count = 0;
        root = node;
        node->child = nullptr;
    }
    BTreeNode* oldRoot = root;
    BTreeSplit promoted;
    promoted.key = 0;
    promoted.value = nullptr;
    int32_t split = 0;
    bool found;
    BTreeInsertResult result;
    result.found = &found;
    result.added = 1;
    bool inserted = FUN_1400a6530(this, oldRoot, &split, &promoted, key, value, &result, true);
    if (split)
    {
        BTreeNode* node = AllocateNode();
        node->count = 1;
        node->child = oldRoot;
        node->key = promoted.key;
        node->value = promoted.value;
        root = node;
    }
    size += result.added;
    return inserted;
}
}   // namespace f4m_1400b5bd0

// @f4 0x1400b5d00
namespace f4m_1400b5d00 {
struct FormIdEntry
{
    uint32_t id;
    FormIdEntry* next;
};

struct FormIdSet;

void FUN_141b107a0(uint32_t* hash, uint32_t id, uint32_t seed);
bool FUN_1400a79b0(FormIdSet* set, FormIdEntry* buckets, uint32_t hash,
                   const uint32_t& id, void* insertionContext, bool* inserted);
void FUN_1400b3e50(FormIdSet* set);

struct FormIdSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;

    void FUN_1400b5d00(const uint32_t& id, void* insertionContext);
};

void FormIdSet::FUN_1400b5d00(const uint32_t& id, void* insertionContext)
{
    uint32_t hashOutput;
    FUN_141b107a0(&hashOutput, id, 0);
    uint32_t hash = hashOutput;
    bool inserted;
    while (!FUN_1400a79b0(this, buckets, hash, id, insertionContext, &inserted))
        FUN_1400b3e50(this);
}
}   // namespace f4m_1400b5d00

// @f4 0x1400b5df0
namespace f4m_1400b5df0 {
class MagicCaster;

// src: RTTI and CommonLibF4, MagicCaster::SetDualCasting, slot 0x18.
extern "C" void FUN_1400b5df0(MagicCaster*, bool)
{
}
}   // namespace f4m_1400b5df0

// @f4 0x1400b5e00
namespace f4m_1400b5e00 {
// A record whose status word sits at 0x30.
struct StatusRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t status;                 // 0x30
};

// Sets the record's status word.
void FUN_1400b5e00(StatusRecord* record, uint32_t status)
{
    record->status = status;
}
}   // namespace f4m_1400b5e00

// @f4 0x1400b5e10
namespace f4m_1400b5e10 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1400b5e10 {
    uint8_t unknown0[24];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1400b5e10(Owner_1400b5e10* self, bool value) { self->value = value; }
}   // namespace f4m_1400b5e10

// @f4 0x1400b5e20
namespace f4m_1400b5e20 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1400b5e20 {
    uint8_t unknown0[18];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1400b5e20(Owner_1400b5e20* self, bool value) { self->value = value; }
}   // namespace f4m_1400b5e20

// @f4 0x1400b5e30
namespace f4m_1400b5e30 {
struct Flags18 { char pad[0x18]; uint32_t flags; };
void SetFlagMask_1400b5e30(Flags18* s, uint32_t mask, bool set) { if (set) s->flags |= mask; else s->flags &= ~mask; }
}   // namespace f4m_1400b5e30

// @f4 0x1400b5e40
namespace f4m_1400b5e40 {
void FUN_1400b5e40(int64_t argument1,uint16_t argument2,char argument3)
{
  *(uint16_t *)(argument1 + 0x10) = argument3 != '\0'
    ? (*(uint16_t *)(argument1 + 0x10) | argument2)
    : (*(uint16_t *)(argument1 + 0x10) & ~argument2);
  return;
}
}   // namespace f4m_1400b5e40

// @f4 0x1400b5e60
namespace f4m_1400b5e60 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1400b5e60 {
    uint8_t unknown0[16];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1400b5e60(Owner_1400b5e60* self, bool value) { self->value = value; }
}   // namespace f4m_1400b5e60

// @f4 0x1400b5e70
namespace f4m_1400b5e70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1400b5e70(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1400b5e70

// @f4 0x1400b5e80
namespace f4m_1400b5e80 {
struct Src_1400b5e80 {
    unsigned int a;          // 0
    unsigned int unk04;      // 4
    unsigned long long b;    // 8
};

struct Self_1400b5e80 {
    unsigned int arrA[8];            // 0x0
    unsigned long long arrB[8];      // 0x20
};

void FUN_1400b5e80(Self_1400b5e80* self, unsigned int index, Src_1400b5e80* src)
{
    unsigned int* p = &self->arrA[index];
    if (p)
        *p = src->a;
    self->arrB[index + 1] = src->b;
}
}   // namespace f4m_1400b5e80

// @f4 0x1400b5ea0
namespace f4m_1400b5ea0 {
void FUN_1401547a0(unsigned __int64, unsigned int, unsigned int);

void FUN_1400b5ea0(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	FUN_1401547a0(auiArg0, 4, (unsigned char)auiArg1);
}
}   // namespace f4m_1400b5ea0

// @f4 0x1400b5eb0
namespace f4m_1400b5eb0 {
struct Record_1400b5eb0
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit zero according to the supplied Boolean.
void SetFirstFlag(Record_1400b5eb0* record, bool enabled)
{
    if (enabled)
        record->flags |= 1;
    else
        record->flags &= 0xfe;
}
}   // namespace f4m_1400b5eb0

// @f4 0x1400b5ec0
namespace f4m_1400b5ec0 {
// src: reasoned - copies the source integer only when it is nonzero.
void CopyNonzeroInteger(unsigned int* destination, const unsigned int* source)
{
    if (*source != 0)
        *destination = *source;
}
}   // namespace f4m_1400b5ec0

// @f4 0x1400b5ed0
namespace f4m_1400b5ed0 {
// Stores a 32-bit value through the destination pointer.
void FUN_1400b5ed0(int* dst, int value)
{
    *dst = value;
}
}   // namespace f4m_1400b5ed0

// @f4 0x1400b5ee0
namespace f4m_1400b5ee0 {
void FUN_1400b5ee0(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index) + 4] = value;
}
}   // namespace f4m_1400b5ee0

// @f4 0x1400b5ef0
namespace f4m_1400b5ef0 {
// src: reasoned name

void* FUN_141ca8de0(void*, void*);

void* FUN_1400b5ef0(char* rcx, char* rdx)
{
    return FUN_141ca8de0(rdx, rcx);
}
}   // namespace f4m_1400b5ef0

// @f4 0x1400b5f00
namespace f4m_1400b5f00 {
// src: reasoned - assigns a 64-bit slot after thirty-four leading slots.
void SetIndexedSlot34(unsigned __int64* values, int index, unsigned __int64 value)
{
    values[static_cast<__int64>(index) + 34] = value;
}
}   // namespace f4m_1400b5f00

// @f4 0x1400b5f10
namespace f4m_1400b5f10 {
struct S_1400b5f10 {
    unsigned char unk00[0x20];
    unsigned short flags;   // 0x20
};

void FUN_1400b5f10(S_1400b5f10* self, bool set)
{
    if (set)
        self->flags |= 0x20;
    else
        self->flags &= (unsigned short)0xffdf;
}
}   // namespace f4m_1400b5f10

// @f4 0x1400b5f30
namespace f4m_1400b5f30 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void FUN_1400b5f30(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1400b5f30

// @f4 0x1400b5f40
namespace f4m_1400b5f40 {
struct Obj {
    char m_pad_0x0[0x138];
    void* m_value;
};

void FUN_1400b5f40(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1400b5f40

// @f4 0x1400b5f50
namespace f4m_1400b5f50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1400b5f50(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1400b5f50

// @f4 0x1400b5f60
namespace f4m_1400b5f60 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1400b5f60 {
    uint8_t unknown0[28];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_1400b5f60(Owner_1400b5f60* self, int value) { self->value = value; }
}   // namespace f4m_1400b5f60

// @f4 0x1400b5f70
namespace f4m_1400b5f70 {
// FUN_1400b5f70: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct Self1400b5f70 {
    void* f00; void* f08; void* f10;
    int value;
};
void FUN_1400b5f70(Self1400b5f70* self, int* src) { self->value = *src; }
}   // namespace f4m_1400b5f70

// @f4 0x1400b5f80
namespace f4m_1400b5f80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1400b5f80(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1400b5f80

// @f4 0x1400b5f90
namespace f4m_1400b5f90 {
struct Record_1400b5f90
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit one according to the supplied Boolean.
void SetSecondFlag(Record_1400b5f90* record, bool enabled)
{
    if (enabled)
        record->flags |= 2;
    else
        record->flags &= 0xfd;
}
}   // namespace f4m_1400b5f90

// @f4 0x1400b5fa0
namespace f4m_1400b5fa0 {
struct Record_1400b5fa0
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit two according to the supplied Boolean.
void SetThirdFlag(Record_1400b5fa0* record, bool enabled)
{
    if (enabled)
        record->flags |= 4;
    else
        record->flags &= 0xfb;
}
}   // namespace f4m_1400b5fa0

// @f4 0x1400b5fb0
namespace f4m_1400b5fb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1400b5fb0(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1400b5fb0

// @f4 0x1400b5fc0
namespace f4m_1400b5fc0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1400b5fc0 {
    uint8_t unknown0[25];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1400b5fc0(Owner_1400b5fc0* self, bool value) { self->value = value; }
}   // namespace f4m_1400b5fc0

// @f4 0x1400b5fd0
namespace f4m_1400b5fd0 {
struct S_1400b5fd0 {
    unsigned char unk00[0x20];
    unsigned short flags;   // 0x20
};

void FUN_1400b5fd0(S_1400b5fd0* self, bool set)
{
    if (set)
        self->flags |= 8;
    else
        self->flags &= (unsigned short)0xfff7;
}
}   // namespace f4m_1400b5fd0

// @f4 0x1400b5ff0
namespace f4m_1400b5ff0 {
// FUN_1400b5ff0: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct Self1400b5ff0 {
    void* f00; void* f08; void* f10;
    int value;
};
void FUN_1400b5ff0(Self1400b5ff0* self, int* src) { self->value = *src; }
}   // namespace f4m_1400b5ff0
