// src/f4staging/f4blk_140670000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140672000
namespace f4m_140672000 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1406772e0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140672000(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1406772e0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140672000

// @f4 0x140672030
namespace f4m_140672030 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140677370(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140672030(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140677370(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140672030

// @f4 0x140672060
namespace f4m_140672060 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueItem;

// Lock-free ring of 1024 item pointers: writers reserve a slot, fill it, then advance the commit index
// over every filled slot.
struct ItemRing
{
    QueueItem* slots[0x400];
    uint8_t pad2000[0x80];
    volatile long readIndex;     // 0x2080
    uint8_t pad2084[0x7c];
    volatile long commitIndex;   // 0x2100
    uint8_t pad2104[0x7c];
    volatile long reserveIndex;  // 0x2180
};

// Adds an item, waiting while the ring is full.
void FUN_140672060(ItemRing* ring, QueueItem* item)
{
    long reserved = ring->reserveIndex;
    for (;;)
    {
        long next = reserved + 1;
        if (((ring->readIndex ^ next) & 0x3ff) == 0)
        {
            Sleep(0);
            reserved = ring->reserveIndex;
        }
        else if (_InterlockedCompareExchange(&ring->reserveIndex, next, reserved) == reserved)
        {
            break;
        }
        else
        {
            reserved = ring->reserveIndex;
        }
    }
    ring->slots[reserved & 0x3ff] = item;

    long committed = ring->commitIndex;
    while (ring->slots[committed & 0x3ff] && ring->commitIndex != ring->reserveIndex &&
           _InterlockedCompareExchange(&ring->commitIndex, committed + 1, committed) == committed)
        committed = ring->commitIndex;
}
}   // namespace f4m_140672060

// @f4 0x1406721b0
namespace f4m_1406721b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t FUN_1406721b0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1406721b0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_1406721b0

// @f4 0x140672210
namespace f4m_140672210 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140672210(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140672210

// @f4 0x140672280
namespace f4m_140672280 {
// A pair of pointers handed back by the query.  src: reasoned name
struct PointerPair
{
    void* m_pFirst;   // +0x00
    void* m_pSecond;  // +0x08

    PointerPair() {}
    PointerPair(const PointerPair& aOther)
        : m_pFirst(aOther.m_pFirst), m_pSecond(aOther.m_pSecond) {}
};

// The structure the query walks: a payload pointer, a block, a limit and an
// end pointer.  src: reasoned name
struct PointerStore
{
    void* m_unknown00;  // +0x00
    void* m_pValue;     // +0x08
    void* m_unknown10;  // +0x10
    void* m_pBlock;     // +0x18
    void* m_unknown20;  // +0x20
    void* m_pLimit;     // +0x28
    void* m_pEnd;       // +0x30

    PointerPair GetPair() const;
};

// Builds the pair for the exhausted end of the block chain.  src: reasoned name
inline PointerPair MakeEmptyPair(void* apLimit, void* apBlock)
{
    PointerPair result;
    if (apBlock)
    {
        void* pNext = (char*)apBlock + 0x400;
        if (apLimit >= pNext)
        {
            void* pValue = *(void**)pNext;
            if (pValue)
                apLimit = pValue;
        }
    }
    result.m_pFirst = apLimit;
    result.m_pSecond = 0;
    return result;
}

// Builds the pair for a populated store.  src: reasoned name
inline PointerPair MakeEntryPair(void* apValue, void* apEnd)
{
    PointerPair result;
    result.m_pSecond = apValue;
    result.m_pFirst = apValue ? apEnd : 0;
    return result;
}

// Picks the pair that describes the store's current position.  src: reasoned name
PointerPair PointerStore::GetPair() const
{
    return m_pEnd == m_pLimit
               ? MakeEmptyPair(m_pLimit, m_pBlock)
               : MakeEntryPair(m_pValue, m_pEnd);
}
}   // namespace f4m_140672280

// @f4 0x1406722f0
namespace f4m_1406722f0 {
// FUN_1406722f0: finds the object for a key in the owner's table (FUN_1406718a0 or, when the flag is clear,
// FUN_140671770) and hands it to the given holder (FUN_140670e40); when the holder already holds that object it is
// cleared first. Returns whether an object was found. The owner, its table, the holder and the object are private
// stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* FUN_1406718a0(void* key);
    FoundObject* FUN_140671770(void* key);

    uint8_t unknown000[0x8];
};

struct ObjectHolder
{
    void FUN_140670e40(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct TableOwner
{
    bool FUN_1406722f0(void* key, ObjectHolder& holder, bool second);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

bool TableOwner::FUN_1406722f0(void* key, ObjectHolder& holder, bool second)
{
    FoundObject* found = second ? table.FUN_1406718a0(key) : table.FUN_140671770(key);
    bool result = found != 0;
    if (holder.object == found)
        holder.FUN_140670e40(0);
    holder.FUN_140670e40(found);
    return result;
}
}   // namespace f4m_1406722f0

// @f4 0x140672360
namespace f4m_140672360 {
struct LookupEntry;

// Owner of the lookup table, which sits at 0x80.
struct LookupOwner
{
    uint8_t headerData[0x80];
    uint8_t table[0x10];  // 0x80
};

LookupEntry* FUN_1406718a0(void* table, uint32_t key);
LookupEntry* FUN_140671770(void* table, uint32_t key);

// Looks key up in one of the two tables and reports whether an entry was found.
bool FUN_140672360(LookupOwner* owner, uint32_t key, LookupEntry** entry, bool secondary)
{
    LookupEntry* found = secondary ? FUN_1406718a0(owner->table, key) : FUN_140671770(owner->table, key);
    *entry = found;
    return found != 0;
}
}   // namespace f4m_140672360

// @f4 0x1406723a0
namespace f4m_1406723a0 {
struct Tag {};

void FUN_14066bfa0(void*, void*, uint8_t, void*);

void FUN_1406723a0(void* owner, void* first, void* second, uint8_t* flagSource, void* entry, Tag)
{
    FUN_14066bfa0(first, second, *flagSource, (uint8_t*)entry + 0x20);
}
}   // namespace f4m_1406723a0

// @f4 0x1406723f0
namespace f4m_1406723f0 {
// An 8-byte record passed by value.
struct Extra_1406723f0
{
	void* m_ptr;  // 00
};

void FUN_141b6e600(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);

// A handler that forwards to FUN_141b6e600; it keeps no state used here.
struct Handler_1406723f0
{
	void FUN_1406723f0(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);
};

// Forwards the target, flag, value and the by-value record to FUN_141b6e600.
void Handler_1406723f0::FUN_1406723f0(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra)
{
	FUN_141b6e600(a_target, a_flag, a_value, a_extra);
}
}   // namespace f4m_1406723f0

// @f4 0x140672420
namespace f4m_140672420 {
// An 8-byte record passed by value.
struct Extra_1406723f0
{
	void* m_ptr;  // 00
};

void FUN_141b6e600(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);

// A handler that forwards to FUN_141b6e600; it keeps no state used here.
struct Handler_140672420
{
	void FUN_140672420(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);
};

// Forwards the target, flag, value and the by-value record to FUN_141b6e600.
void Handler_140672420::FUN_140672420(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra)
{
	FUN_141b6e600(a_target, a_flag, a_value, a_extra);
}
}   // namespace f4m_140672420

// @f4 0x140672450
namespace f4m_140672450 {
struct EntryNode_140672450 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_140672450* apEntry);
extern "C" void FUN_1400f0580(void* apQueue, EntryNode_140672450* apEntry);

struct QueueSlot_140672450 {
    EntryNode_140672450* pHead;
    EntryNode_140672450** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140672450* apEntry) {
        FUN_1400f0580(this, apEntry);
    }
};

struct BucketQueue_140672450 {
    QueueSlot_140672450 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140672450* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_140672450 {
    uint64_t aHeader[8384];
    BucketQueue_140672450 CancelQueue;

    void CancelEntry(EntryNode_140672450* apEntry);
};

// src: PC_PDB_2019 0x140672450
void EntryDBBase_140672450::CancelEntry(EntryNode_140672450* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_140672450

// @f4 0x1406724a0
namespace f4m_1406724a0 {
struct EntryNode_1406724a0 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_1406724a0* apEntry);
extern "C" void FUN_1400f0620(void* apQueue, EntryNode_1406724a0* apEntry);

struct QueueSlot_1406724a0 {
    EntryNode_1406724a0* pHead;
    EntryNode_1406724a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1406724a0* apEntry) {
        FUN_1400f0620(this, apEntry);
    }
};

struct BucketQueue_1406724a0 {
    QueueSlot_1406724a0 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1406724a0* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1406724a0 {
    uint64_t aHeader[8896];
    BucketQueue_1406724a0 CancelQueue;

    void CancelEntry(EntryNode_1406724a0* apEntry);
};

// src: PC_PDB_2019 0x1406724a0
void EntryDBBase_1406724a0::CancelEntry(EntryNode_1406724a0* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1406724a0

// @f4 0x1406724f0
namespace f4m_1406724f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_140673800(void*);

void FUN_1406724f0(Object* apArg1)
{
    FUN_140673800(&apArg1->m100);
}
}   // namespace f4m_1406724f0

// @f4 0x140672500
namespace f4m_140672500 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_1406738b0(void*);

void FUN_140672500(Object* apArg1)
{
    FUN_1406738b0(&apArg1->m100);
}
}   // namespace f4m_140672500

// @f4 0x140672510
namespace f4m_140672510 {
// BSTArray<short, BSTArrayHeapAllocator>
struct ShortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ShortArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140672510

// @f4 0x140672540
namespace f4m_140672540 {
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_140672540(int64_t *argument1,char argument2)

{
  int64_t *value1;
  uint64_t value2;
  int64_t value3;
  
  value3 = *argument1;
  if (value3 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      value1 = (int64_t *)(value3 + 0x10);
      do {
        if (*value1 != 0) {
          FUN_141b111f0((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        FUN_141b10fc0((uint64_t)(value1 + 2));
        FUN_141b11250((uint64_t)(value1));
        FUN_141b41e60((uint64_t)(value3));
        value3 = value3 + 0x38;
        value1 = value1 + 7;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140672540

// @f4 0x140672680
namespace f4m_140672680 {
struct FR2Vect3TCFloat;  // FR2Vect3TC<float>

// BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>
struct FR2Vect3TCFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FR2Vect3TCFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140672680

// @f4 0x1406726b0
namespace f4m_1406726b0 {
struct ChunkSlot {
    ChunkSlot* link;
};

struct ChunkQueue {
    uint64_t field_00;
    ChunkSlot* head;
    ChunkSlot** headLink;
    ChunkSlot* current;
    ChunkSlot* freeList;
    uint64_t field_28;
    ChunkSlot* cursor;
    uint32_t count;
};

void FUN_141b138c0(ChunkQueue* queue, ChunkSlot* block);

void FUN_1406726b0(ChunkQueue* queue, bool release)
{
    if (queue->count != 0) {
        do {
            ChunkSlot* block = queue->head;
            queue->cursor += 1;
            ChunkSlot* end = block + 128;
            if (queue->cursor >= end) {
                ChunkSlot* next = end->link;
                if (block == queue->current) {
                    queue->field_28 = 0;
                    queue->cursor = 0;
                    queue->headLink = &queue->head;
                    queue->current = 0;
                } else {
                    queue->cursor = next;
                }
                if (release) {
                    FUN_141b138c0(queue, block);
                } else {
                    end->link = queue->freeList;
                    queue->freeList = queue->head;
                }
                queue->head = next;
            }
            --queue->count;
        } while (queue->count != 0);
    }
    if (queue->head) {
        do {
            ChunkSlot* next = queue->head[128].link;
            if (queue->head == queue->current) {
                queue->field_28 = 0;
                queue->cursor = 0;
                queue->headLink = &queue->head;
                queue->current = 0;
            } else {
                queue->cursor = next;
            }
            if (release) {
                FUN_141b138c0(queue, queue->head);
            } else {
                queue->head[128].link = queue->freeList;
                queue->freeList = queue->head;
            }
            queue->head = next;
        } while (queue->head);
    }
    queue->current = 0;
    queue->field_28 = 0;
    queue->cursor = 0;
    queue->headLink = &queue->head;
    if (release && queue->freeList) {
        do {
            ChunkSlot* next = queue->freeList[128].link;
            FUN_141b138c0(queue, queue->freeList);
            queue->freeList = next;
        } while (queue->freeList);
    }
}
}   // namespace f4m_1406726b0

// @f4 0x140672800
namespace f4m_140672800 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_140672800(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140672800

// @f4 0x140672950
namespace f4m_140672950 {
// FUN_140672950: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140672950 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140672950 {
    void FUN_140672950();

    uint64_t       table[0x400];  // 0
    Bucket_140672950 buckets[4];    // 2000
};

void Object_140672950::FUN_140672950()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140672950

// @f4 0x140672990
namespace f4m_140672990 {
// FUN_140672990: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140672990 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140672990 {
    void FUN_140672990();

    uint64_t       table[0x400];  // 0
    Bucket_140672990 buckets[4];    // 2000
};

void Object_140672990::FUN_140672990()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140672990

// @f4 0x1406729d0
namespace f4m_1406729d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_1406729d0(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1406729d0

// @f4 0x140672a90
namespace f4m_140672a90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_140672a90(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_140672a90

// @f4 0x140672b50
namespace f4m_140672b50 {
struct QueueBlock
{
    void* items[128];
    QueueBlock* next;
};

struct QueueAllocator
{
    uint64_t unk00;

    void FUN_141b138c0(QueueBlock* block);
};

// Block-linked queue of pointers: items are read from the head block and
// written to the tail block; emptied blocks are freed or kept for reuse.
struct BlockPointerQueue
{
    QueueAllocator allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* freeBlocks;
    void** writePos;
    void** readPos;
    int32_t count;

    void FUN_140672b50(bool release);
};

// Drops the front item, retiring the head block once it has been read out.
void BlockPointerQueue::FUN_140672b50(bool release)
{
    ++readPos;
    if (readPos >= head->items + 128)
    {
        QueueBlock* next = head->next;
        if (head == tail)
        {
            tailLink = &head;
            writePos = 0;
            readPos = 0;
            tail = 0;
        }
        else
            readPos = next->items;
        if (release)
            allocator.FUN_141b138c0(head);
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140672b50

// @f4 0x140672be0
namespace f4m_140672be0 {
// FUN_140672be0: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140672be0(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140672be0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140672be0

// @f4 0x140672e10
namespace f4m_140672e10 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_140672e10(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140672e10

// @f4 0x140672e90
namespace f4m_140672e90 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_140672e90(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140672e90
