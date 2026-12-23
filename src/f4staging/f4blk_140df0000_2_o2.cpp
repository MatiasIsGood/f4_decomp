// src/f4staging/f4blk_140df0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140df2020
namespace f4m_140df2020 {
void FUN_140df2020(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df2020

// @f4 0x140df2080
namespace f4m_140df2080 {
void FUN_140df2080(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df2080

// @f4 0x140df20e0
namespace f4m_140df20e0 {
void FUN_140df20e0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df20e0

// @f4 0x140df2140
namespace f4m_140df2140 {
void FUN_140df2140(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df2140

// @f4 0x140df21a0
namespace f4m_140df21a0 {
void FUN_140df21a0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df21a0

// @f4 0x140df2200
namespace f4m_140df2200 {
void FUN_140df2200(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df2200

// @f4 0x140df2260
namespace f4m_140df2260 {
void FUN_140df2260(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df2260

// @f4 0x140df22c0
namespace f4m_140df22c0 {
void FUN_140df22c0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df22c0

// @f4 0x140df2320
namespace f4m_140df2320 {
void FUN_140df2320(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df2320

// @f4 0x140df2380
namespace f4m_140df2380 {
void FUN_140df2380(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df2380

// @f4 0x140df23e0
namespace f4m_140df23e0 {
void FUN_140df23e0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140df23e0

// @f4 0x140df2440
namespace f4m_140df2440 {
struct IDLE_REPLAY_DELAY {
    unsigned char storage[16];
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
typedef BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>> DelayArray;
typedef BSTArrayIterator<IDLE_REPLAY_DELAY> DelayIterator;

template<>
// src: PC_PDB_2019 0x140df2440
DelayIterator DelayArray::RemoveFast(DelayIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(IDLE_REPLAY_DELAY));
    --size;
    return DelayIterator(*this, index);
}
}   // namespace f4m_140df2440

// @f4 0x140df2500
namespace f4m_140df2500 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}
}   // namespace f4m_140df2500

// @f4 0x140df2560
namespace f4m_140df2560 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140df2560(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140df2560

// @f4 0x140df25e0
namespace f4m_140df25e0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_140df25e0(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140df25e0

// @f4 0x140df2660
namespace f4m_140df2660 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140df2660(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140df2660

// @f4 0x140df26e0
namespace f4m_140df26e0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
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
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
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
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_140df26e0

// @f4 0x140df2780
namespace f4m_140df2780 {
struct PoolBlock_140df2780
{
    void* items[32];
    PoolBlock_140df2780* next;
};

struct BlockPool_140df2780
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140df2780** tailLink;
    PoolBlock_140df2780* current;
    PoolBlock_140df2780* freeList;
    void** cursor;
    PoolBlock_140df2780* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140df2780* pool, size_t size);

void** FUN_140df2780(BlockPool_140df2780* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140df2780* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140df2780*)FUN_141b138a0(pool, sizeof(PoolBlock_140df2780));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140df2780

// @f4 0x140df2810
namespace f4m_140df2810 {
struct PoolBlock_140df2810
{
    void* items[32];
    PoolBlock_140df2810* next;
};

struct BlockPool_140df2810
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140df2810** tailLink;
    PoolBlock_140df2810* current;
    PoolBlock_140df2810* freeList;
    void** cursor;
    PoolBlock_140df2810* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140df2810* pool, size_t size);

void** FUN_140df2810(BlockPool_140df2810* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140df2810* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140df2810*)FUN_141b138a0(pool, sizeof(PoolBlock_140df2810));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140df2810

// @f4 0x140df2960
namespace f4m_140df2960 {
class Actor;

class ActorWantBlockChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df2960(BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>* object)
{
}
}   // namespace f4m_140df2960

// @f4 0x140df2970
namespace f4m_140df2970 {
class Actor;

class ActorCCNormDotUpChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df2970(BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>* object)
{
}
}   // namespace f4m_140df2970

// @f4 0x140df2980
namespace f4m_140df2980 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void FUN_140df2980();
};

void FUN_140f62f50(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140df2980()
{
    FUN_140f62f50(&member, item);
}
}   // namespace f4m_140df2980

// @f4 0x140df2990
namespace f4m_140df2990 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void FUN_140df2990();
};

void FUN_140f630c0(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140df2990()
{
    FUN_140f630c0(&member, item);
}
}   // namespace f4m_140df2990

// @f4 0x140df29a0
namespace f4m_140df29a0 {
class Actor;

class ActorLeftWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df29a0(BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>* object)
{
}
}   // namespace f4m_140df29a0

// @f4 0x140df29b0
namespace f4m_140df29b0 {
class Actor;

class ActorPitchChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df29b0(BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>* object)
{
}
}   // namespace f4m_140df29b0

// @f4 0x140df29c0
namespace f4m_140df29c0 {
class Actor;

class ActorPitchDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df29c0(BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>* object)
{
}
}   // namespace f4m_140df29c0

// @f4 0x140df29d0
namespace f4m_140df29d0 {
class Actor;

class ActorRollChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df29d0(BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>* object)
{
}
}   // namespace f4m_140df29d0

// @f4 0x140df29e0
namespace f4m_140df29e0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void FUN_140df29e0();
};

void FUN_140f62a70(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140df29e0()
{
    FUN_140f62a70(&member, item);
}
}   // namespace f4m_140df29e0

// @f4 0x140df29f0
namespace f4m_140df29f0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x48.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x27];
    Item* item;

    void FUN_140df29f0();
};

void FUN_140f63750(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140df29f0()
{
    FUN_140f63750(&member, item);
}
}   // namespace f4m_140df29f0

// @f4 0x140df2a00
namespace f4m_140df2a00 {
class Actor;

class ActorTimeDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df2a00(BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>* object)
{
}
}   // namespace f4m_140df2a00

// @f4 0x140df2a10
namespace f4m_140df2a10 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void FUN_140df2a10();
};

void FUN_140f62ca0(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140df2a10()
{
    FUN_140f62ca0(&member, item);
}
}   // namespace f4m_140df2a10

// @f4 0x140df2a20
namespace f4m_140df2a20 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void FUN_140df2a20();
};

void FUN_140f636a0(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140df2a20()
{
    FUN_140f636a0(&member, item);
}
}   // namespace f4m_140df2a20

// @f4 0x140df2a30
namespace f4m_140df2a30 {
class Actor;

class ActorWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df2a30(BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>* object)
{
}
}   // namespace f4m_140df2a30

// @f4 0x140df2a40
namespace f4m_140df2a40 {
class Actor;

class ActorCCOnStairsChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df2a40(BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>* object)
{
}
}   // namespace f4m_140df2a40

// @f4 0x140df2a50
namespace f4m_140df2a50 {
class Actor;

class ActorCCSuportChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df2a50(BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>* object)
{
}
}   // namespace f4m_140df2a50

// @f4 0x140df2a60
namespace f4m_140df2a60 {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void FUN_140ddc000(unsigned __int64, void*);
void FUN_140df2a60(Obj* self, unsigned __int64 a) { FUN_140ddc000(a, self->m_arr); }
}   // namespace f4m_140df2a60

// @f4 0x140df2a70
namespace f4m_140df2a70 {
class Actor;

// src: RTTI (slot 219 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df2a70(Actor* object)
{
}
}   // namespace f4m_140df2a70

// @f4 0x140df2a80
namespace f4m_140df2a80 {
struct Self140df2a80 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - field accessor at offset 0x20
void FUN_140df2a80(Self140df2a80* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140df2a80

// @f4 0x140df2a90
namespace f4m_140df2a90 {
struct Self140df2a90 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0;
    float value;
};

// src: reasoned - field accessor at offset 0xc8
void FUN_140df2a90(Self140df2a90* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140df2a90

// @f4 0x140df2aa0
namespace f4m_140df2aa0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x40000000;
    } else {
        fields[180] &= ~0x40000000;
    }
}
}   // namespace f4m_140df2aa0

// @f4 0x140df2ac0
namespace f4m_140df2ac0 {
struct Self140df2ac0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; int f0c0;
    float value;
};

// src: reasoned - field accessor at offset 0xc4
void FUN_140df2ac0(Self140df2ac0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140df2ac0

// @f4 0x140df2ad0
namespace f4m_140df2ad0 {
// Stores the 32-bit value pointed at by src into the object's field at offset 0x40.
void FUN_140df2ad0(int* dest, const int* src)
{
    dest[16] = *src;
}
}   // namespace f4m_140df2ad0

// @f4 0x140df2ae0
namespace f4m_140df2ae0 {
struct SpellItem;  // SpellItem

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

// BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>
struct SpellItemPtrArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SpellItemPtrArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(SpellItem*));
}
}   // namespace f4m_140df2ae0

// @f4 0x140df2b20
namespace f4m_140df2b20 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140df2b20(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140df2b20(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140df2b20

// @f4 0x140df2bb0
namespace f4m_140df2bb0 {
// The engine's interned string type; the constructor owns one reference.
// src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
};

// The object that stores an interned name at +0x50.  src: reasoned name
struct NamedObject {
    char pad00[0x50];
    BSFixedString name;   // +0x50
};

extern "C" void FUN_141b41fc0(BSFixedString* target, const BSFixedString& source);

// Interns the caller's text and stores it into the object's name slot.
// src: reasoned name
void FUN_140df2bb0(NamedObject* self, const char* text)
{
    FUN_141b41fc0(&self->name, BSFixedString(text));
}
}   // namespace f4m_140df2bb0

// @f4 0x140df2be0
namespace f4m_140df2be0 {
char* FUN_141b41d40(uint64_t*);
void FUN_141b41fc0(char*, char*);
void FUN_141b41e60(uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140df2be0(char* arg0)
{
    uint64_t out1;
    char* result1 = FUN_141b41d40(&out1);
    FUN_141b41fc0((arg0 + 0x58), result1);
    FUN_141b41e60(&out1);
}
}   // namespace f4m_140df2be0

// @f4 0x140df2c30
namespace f4m_140df2c30 {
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

extern ScatterEntry* FUN_140deb4c0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140df2c30(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140deb4c0(table, entries);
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
}   // namespace f4m_140df2c30

// @f4 0x140df2d80
namespace f4m_140df2d80 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* FUN_140deb520(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140df2d80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140deb520(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140df2d80

// @f4 0x140df2ed0
namespace f4m_140df2ed0 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem_140df2ed0;
struct BSTScatterTableEntry_140df2ed0;
struct NoOpPreviousValueFunctor_140df2ed0 {};

class BSTScatterTableBase_140df2ed0;

// BSCRC32::GenerateCRC
extern void FUN_141b107a0(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash_140df2ed0(const uint32_t& aKey)
{
    uint32_t result;
    FUN_141b107a0(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool FUN_140ddd680(BSTScatterTableBase_140df2ed0* self, BSTScatterTableEntry_140df2ed0* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem_140df2ed0* const& value, NoOpPreviousValueFunctor_140df2ed0& functor);
extern void FUN_140df1a70(BSTScatterTableBase_140df2ed0* self);

class BSTScatterTableBase_140df2ed0 {
public:
    void FUN_140df2ed0(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry_140df2ed0* entries;
};

void BSTScatterTableBase_140df2ed0::FUN_140df2ed0(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue)
{
    const uint32_t hash = CalculateHash_140df2ed0(aKey);
    NoOpPreviousValueFunctor_140df2ed0 functor;
    while (!FUN_140ddd680(this, entries, hash, aKey, aValue, functor)) {
        FUN_140df1a70(this);
    }
}
}   // namespace f4m_140df2ed0

// @f4 0x140df2f60
namespace f4m_140df2f60 {
struct HashMap_140df2f60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ddd7f0(HashMap_140df2f60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140df1b20(HashMap_140df2f60* map);

void FUN_140df2f60(HashMap_140df2f60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ddd7f0(map, map->entries, keyHash, key, value, &result))
        FUN_140df1b20(map);
}
}   // namespace f4m_140df2f60
