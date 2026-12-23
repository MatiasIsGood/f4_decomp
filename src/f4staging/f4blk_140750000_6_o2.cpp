// src/f4staging/f4blk_140750000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140756130
namespace f4m_140756130 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

unsigned int FUN_140755830(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_140756130(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int r0 = FUN_140755830(auiArg1, apThis->u0, apThis->u8);
	unsigned __int64 v0 = r0;
	apThis->u10 = (unsigned int)v0;
}
}   // namespace f4m_140756130

// @f4 0x140756160
#pragma push_macro("BSTObjectArenaScrapAlloc_140756160")
#pragma push_macro("BSTObjectArena_140756160")
namespace f4m_140756160 {
// addr: 0x140756160
// src: Fallout FindRoadMarkersFunctor::operator() (PC_PDB_2019 0x140756160)
// FindRoadMarkersFunctor::operator() (anonymous namespace)
// Adds a reference to the marker arena when its road matches and it is not already present.
// Shared/Pathfinding/NavMeshInfo/PrecomputedNavmeshInfoPath.cpp

class TESObjectREFR;
#define BSTObjectArenaScrapAlloc_140756160 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc_140756160 {
};

struct RefHdr_140756160 {
    char pad[0xE0];
    void* pRoad;
};

struct ArenaIter_140756160 {
    TESObjectREFR** pPos;
    char* pPage;

    ArenaIter_140756160() {}
    ArenaIter_140756160(const ArenaIter_140756160& o) : pPos(o.pPos), pPage(o.pPage) {}
    ArenaIter_140756160(TESObjectREFR** apPos, char* apPage) : pPos(apPos), pPage(apPage) {}
};

struct Functor_140756160;

#define BSTObjectArena_140756160 BSTObjectArena
template <class T, class Alloc, int PageSize>
class BSTObjectArena_140756160 {
    friend struct Functor_140756160;
public:
    char pad00[8];
    char* pPage;
    char pad10[8];
    char* pBase;
    char pad20[8];
    TESObjectREFR** pEnd;
    TESObjectREFR** pCur;

    TESObjectREFR** Fix(TESObjectREFR** p) const
    {
        if (pBase && (char*)p >= pBase + 0x100) {
            TESObjectREFR** n = *(TESObjectREFR***)(pBase + 0x100);
            if (n)
                p = n;
        }
        return p;
    }

    static bool Find(const BSTObjectArena_140756160* self, const ArenaIter_140756160& first, TESObjectREFR* apRef, unsigned int& aIdx)
    {
        TESObjectREFR** end = self->Fix(self->pEnd);
        ArenaIter_140756160 it(first);
        while (it.pPos != end) {
            if (*it.pPos == apRef)
                return true;
            char* lim = it.pPage + 0x100;
            ++it.pPos;
            ++aIdx;
            if ((char*)it.pPos >= lim) {
                it.pPage = *(char**)lim;
                if (it.pPage)
                    it.pPos = (TESObjectREFR**)it.pPage;
            }
        }
        return false;
    }

    ArenaIter_140756160 Begin() const
    {
        return pCur == pEnd ? ArenaIter_140756160(Fix(pEnd), 0) : ArenaIter_140756160(pPage ? pCur : 0, pPage);
    }

private:
    void* Reserve();
};

typedef BSTObjectArena_140756160<const TESObjectREFR*, BSTObjectArenaScrapAlloc_140756160, 32> Arena_140756160;

struct Functor_140756160 {
    Arena_140756160* pArena;
    void* pRoad;

    int FUN_140756160(TESObjectREFR* apRef);
};

int Functor_140756160::FUN_140756160(TESObjectREFR* apRef)
{
    void* road = ((RefHdr_140756160*)apRef)->pRoad;
    if (road && road == pRoad) {
        Arena_140756160* a = pArena;
        unsigned int idx = 0;
        bool found = Arena_140756160::Find(a, a->Begin(), apRef, idx);
        if (!found || idx == 0xFFFFFFFF) {
            TESObjectREFR** slot = (TESObjectREFR**)a->Reserve();
            if (slot)
                *slot = apRef;
        }
    }
    return 1;
}
}   // namespace f4m_140756160
#pragma pop_macro("BSTObjectArenaScrapAlloc_140756160")
#pragma pop_macro("BSTObjectArena_140756160")

// @f4 0x140756260
namespace f4m_140756260 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140756260(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140756260

// @f4 0x1407562c0
namespace f4m_1407562c0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1407566c0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1407562c0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1407566c0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1407562c0

// @f4 0x1407562f0
namespace f4m_1407562f0 {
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
    uint32_t FUN_1407562f0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1407562f0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1407562f0

// @f4 0x140756330
namespace f4m_140756330 {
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
        char* limit = container->field_18 + 0x100;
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
Cursor* FUN_140756330(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140756330

// @f4 0x1407563a0
namespace f4m_1407563a0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_1407563a0(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1407563a0

// @f4 0x1407564f0
namespace f4m_1407564f0 {
// FUN_1407564f0: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1407564f0(bool releaseBlock);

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

void SlotPool::FUN_1407564f0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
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
}   // namespace f4m_1407564f0

// @f4 0x1407565c0
namespace f4m_1407565c0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1407565c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1407565c0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1407565c0::FUN_1407565c0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1407565c0

// @f4 0x140756640
namespace f4m_140756640 {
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
void FUN_140756640(NodeQueue* queue, bool release)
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
}   // namespace f4m_140756640

// @f4 0x1407566c0
namespace f4m_1407566c0 {
struct PoolBlock_1407566c0
{
    void* items[32];
    PoolBlock_1407566c0* next;
};

struct BlockPool_1407566c0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1407566c0** tailLink;
    PoolBlock_1407566c0* current;
    PoolBlock_1407566c0* freeList;
    void** cursor;
    PoolBlock_1407566c0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1407566c0* pool, size_t size);

void** FUN_1407566c0(BlockPool_1407566c0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1407566c0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1407566c0*)FUN_141b138a0(pool, sizeof(PoolBlock_1407566c0));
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
}   // namespace f4m_1407566c0

// @f4 0x140756750
namespace f4m_140756750 {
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
        char* limit = container->field_18 + 0x100;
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
Cursor* FUN_140756750(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140756750

// @f4 0x140756860
namespace f4m_140756860 {
struct ObstacleManager;
extern ObstacleManager *DAT_1458d0af8;
extern char DAT_143744324, DAT_143744328, DAT_143744320, DAT_14374432c;
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct ObstacleArray {
  BSTArrayHeapAllocator heap;
  BSTArrayBase count;
  void init() {
    FUN_141b10fd0(&heap);
    FUN_141b10d00(&count);
  }
};
struct ObstacleMap {
  char allocator[12];
  unsigned capacity, freeCount, freeIndex;
  const char *sentinel;
  void *allocatorState, *entries;
  void init(const char *end) {
    capacity = 0;
    freeCount = 0;
    freeIndex = 0;
    sentinel = end;
    entries = 0;
  }
};
struct TaskJobber {
  char jobState[0x58];
};
struct TaskName {
  const char *text;
};
extern void FUN_141b60b70(TaskJobber *, bool, unsigned);
extern TaskName *FUN_141b41d40(TaskName *, const char *);
extern void FUN_141b41e60(TaskName *);
extern void FUN_141b60c80(TaskJobber *, const TaskName &, const TaskName &,
                          unsigned char, unsigned, bool);
struct ObstacleUpdates {
  union {
    struct {
      volatile unsigned pending, finished;
    } counts;
    volatile unsigned __int64 state;
  };
  void init() {
    counts.pending = 0;
    counts.finished = 0;
    state;
  }
};
struct ObstacleManager {
  char singleton;
  bool active;
  ObstacleMap obstacles;
  ObstacleArray pending[5];
  ObstacleMap tracked, inserted, removed;
  ObstacleArray deferred[3];
  ObstacleMap queued, processed;
  TaskJobber jobs;
  ObstacleMap workerMap;
  ObstacleArray completed[2];
  ObstacleUpdates updates;
  unsigned index;
  bool running;
  float interval;
};
ObstacleManager *FUN_140756860(ObstacleManager *manager) {
  DAT_1458d0af8 = manager;
  manager->active = false;
  manager->obstacles.init(&DAT_143744324);
  manager->pending[0].init();
  manager->pending[1].init();
  manager->pending[2].init();
  manager->pending[3].init();
  manager->pending[4].init();
  manager->tracked.init(&DAT_143744328);
  manager->inserted.init(&DAT_143744320);
  manager->removed.init(&DAT_143744320);
  manager->deferred[0].init();
  manager->deferred[1].init();
  manager->deferred[2].init();
  manager->queued.init(&DAT_143744324);
  manager->processed.init(&DAT_143744324);
  FUN_141b60b70(&manager->jobs, false, 128);
  manager->workerMap.init(&DAT_14374432c);
  manager->completed[0].init();
  manager->completed[1].init();
  manager->updates.init();
  manager->index = 0;
  manager->running = false;
  manager->interval = 0.5f;
  TaskName first, second;
  const TaskName *end = FUN_141b41d40(&second, "Obstacle1");
  const TaskName *start = FUN_141b41d40(&first, "Obstacle0");
  FUN_141b60c80(&manager->jobs, *start, *end, 61, 4, true);
  FUN_141b41e60(&first);
  FUN_141b41e60(&second);
  return manager;
}
}   // namespace f4m_140756860

// @f4 0x140756ae0
namespace f4m_140756ae0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NavMeshObstacleManager;

struct NavMeshObstacleManager
{
    ~NavMeshObstacleManager();
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
    uint8_t pad4c[0x4];
    void* m50; // +0x50
    uint8_t pad58[0x8];
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x17];
    void* m80; // +0x80
    uint8_t pad88[0x8];
    int m90; // +0x90
    uint8_t pad94[0x4];
    void* m98; // +0x98
    uint8_t pada0[0x8];
    int ma8; // +0xa8
    uint8_t padac[0x4];
    unsigned char mb0; // +0xb0
    uint8_t padb1[0x7];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x2f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x2f];
    unsigned char m118; // +0x118
    uint8_t pad119[0x27];
    void* m140; // +0x140
    uint8_t pad148[0x8];
    int m150; // +0x150
    uint8_t pad154[0x4];
    void* m158; // +0x158
    uint8_t pad160[0x8];
    int m168; // +0x168
    uint8_t pad16c[0x4];
    void* m170; // +0x170
    uint8_t pad178[0x8];
    int m180; // +0x180
    uint8_t pad184[0xc];
    unsigned char m190; // +0x190
    uint8_t pad191[0x2f];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x27];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x5f];
    unsigned char m248; // +0x248
    uint8_t pad249[0x27];
    void* m270; // +0x270
    uint8_t pad278[0x8];
    int m280; // +0x280
    uint8_t pad284[0x4];
    void* m288; // +0x288
    uint8_t pad290[0x8];
    int m298; // +0x298
};

extern __declspec(thread) int DAT_146a8c9c0;
extern void* DAT_1458d0af8;
void* FUN_140756d80(void*);
void FUN_14075bca0();
void* FUN_14075fa40(void*, void (*)());
void* FUN_1407620b0(void*);
void* FUN_140762210(void*);
void* FUN_1407622d0(void*);
void* FUN_1407623a0(void*);
void* FUN_140762460(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_141b60c30(void*);
void* FUN_141b60de0(void*);

// src: PC_PDB_2019 0x140756ae0
NavMeshObstacleManager::~NavMeshObstacleManager()
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4b;
    FUN_14075fa40(&this->mb0, FUN_14075bca0);
    FUN_140756d80(this);
    FUN_141b60de0(&this->m1e8);
    DAT_146a8c9c0 = value;
    if (this->m288 != 0)
    {
        FUN_141b111f0(&this->m288);
        this->m298 = 0;
    }
    FUN_141b10fc0(&this->m298);
    FUN_141b11250(&this->m288);
    if (this->m270 != 0)
    {
        FUN_141b111f0(&this->m270);
        this->m280 = 0;
    }
    FUN_141b10fc0(&this->m280);
    FUN_141b11250(&this->m270);
    FUN_140762210(&this->m248);
    FUN_141b60c30(&this->m1e8);
    FUN_1407622d0(&this->m1c0);
    FUN_1407622d0(&this->m190);
    if (this->m170 != 0)
    {
        FUN_141b111f0(&this->m170);
        this->m180 = 0;
    }
    FUN_141b10fc0(&this->m180);
    FUN_141b11250(&this->m170);
    if (this->m158 != 0)
    {
        FUN_141b111f0(&this->m158);
        this->m168 = 0;
    }
    FUN_141b10fc0(&this->m168);
    FUN_141b11250(&this->m158);
    if (this->m140 != 0)
    {
        FUN_141b111f0(&this->m140);
        this->m150 = 0;
    }
    FUN_141b10fc0(&this->m150);
    FUN_141b11250(&this->m140);
    FUN_1407623a0(&this->m118);
    FUN_1407623a0(&this->me8);
    FUN_140762460(&this->mb8);
    if (this->m98 != 0)
    {
        FUN_141b111f0(&this->m98);
        this->ma8 = 0;
    }
    FUN_141b10fc0(&this->ma8);
    FUN_141b11250(&this->m98);
    if (this->m80 != 0)
    {
        FUN_141b111f0(&this->m80);
        this->m90 = 0;
    }
    FUN_141b10fc0(&this->m90);
    FUN_141b11250(&this->m80);
    FUN_1407620b0(&this->m68);
    if (this->m50 != 0)
    {
        FUN_141b111f0(&this->m50);
        this->m60 = 0;
    }
    FUN_141b10fc0(&this->m60);
    FUN_141b11250(&this->m50);
    if (this->m38 != 0)
    {
        FUN_141b111f0(&this->m38);
        this->m48 = 0;
    }
    FUN_141b10fc0(&this->m48);
    FUN_141b11250(&this->m38);
    FUN_1407622d0(&this->m10);
    DAT_1458d0af8 = 0;
}
}   // namespace f4m_140756ae0

// @f4 0x140756d80
namespace f4m_140756d80 {
template <class T> struct NiPointer;
class BSNavmeshReferenceObstacleArray;
class BSNavmeshObstacleData;
class BSReadWriteLock;
class MemoryManager;
class NavMeshObstacleManager;
class bhkNPCollisionObject;
class ObstacleTaskData;
extern void FUN_140757fe0(NavMeshObstacleManager *self) throw();
extern int FUN_140762cb0(void *self, unsigned int __formal,
                         void *aspArray) throw();
extern void FUN_141b0f450(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired) throw();
extern void
FUN_140764bc0(unsigned int const &arg0,
              const NiPointer<BSNavmeshReferenceObstacleArray> &arg1) throw();
extern void FUN_140764be0(class bhkNPCollisionObject const *const &arg0,
                          const NiPointer<BSNavmeshObstacleData> &arg1) throw();
extern void FUN_140764bb0(unsigned const &key,
                          ObstacleTaskData *const &value) throw();
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
extern BSReadWriteLock DAT_145a06010;
extern unsigned __declspec(thread) DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    const long remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      DeleteThis();
  }
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {};
class BSNavmeshObstacleData : public NiRefObject {};
template <class T> struct NiPointer {
  T *ptr;
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
typedef const bhkNPCollisionObject *CollisionPtr;
struct ClearObstaclesFtor {
  void operator()(unsigned key,
                  NiPointer<BSNavmeshReferenceObstacleArray> &value) throw() {
    FUN_140762cb0(this, key, &value);
  }
};
template <class T, class Entry>
static inline void ClearSlot(NiPointer<T> &p, Entry &entry) {
  T *object = p.ptr;
  entry.next = 0;
  if (object)
    object->DecRefCount();
}
template <class Entry>
static inline void ClearSlot(ObstacleTaskData *&, Entry &entry) {
  entry.next = 0;
}
template <class K, class V> class ObstacleTable {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char policy[12];
  unsigned capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

public:
  template <class F>
  __forceinline void Clear(F &visitor, bool freeMemory = true) throw() {
    Entry *entry = entries;
    if (entry) {
      unsigned left = capacity;
      while (left--) {
        if (entry->next) {
          visitor(entry->key, entry->value);
          ClearSlot(entry->value, *entry);
        }
        ++entry;
      }
      if (freeMemory) {
        Entry *mem = entries;
        if (DAT_1438cce00 != 2)
          FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980),
                        &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, mem, false);
        entries = 0;
        capacity = 0;
      }
    } else
      capacity = 0;
    freeCount = capacity;
    freeOffset = capacity;
  }
};
template <class T>
class ObstacleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() throw() {
    T *p = static_cast<T *>(data);
    if (p) {
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          p->~T();
          ++p;
        } while (--remaining);
      }
      size = 0;
    }
  }
};
class TESObjectREFR;
class NavMeshObstacleManager {
  char state[8];
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray>> FormIDMap;
  ObstacleArray<TESObjectREFR *> QueuedRefsToAddA;
  ObstacleArray<unsigned> QueuedRefsToRemoveA;
  ObstacleArray<NiPointer<BSNavmeshObstacleData>> ObstaclesUpdateA;
  ObstacleArray<CollisionPtr> ObstaclesToAddToUpdateA,
      ObstaclesToRemoveFromUpdateA;
  ObstacleTable<CollisionPtr, NiPointer<BSNavmeshObstacleData>>
      ColObjToObstacleMap;
  char removeSignalAndLostSets[0x60];
  ObstacleArray<TESObjectREFR *> QueuedClosedDoorA;
  ObstacleArray<unsigned> QueuedOpenDoorA, QueuedRemovedDoorA;
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray>>
      OpenDoorMap, ClosedDoorMap;
  char ObstacleTaskletJobber[0x58];
  ObstacleTable<unsigned, ObstacleTaskData *> CurrentNavMeshTaskMap;
  ObstacleArray<ObstacleTaskData *> BackgroundTasks, ProcessedTasks;

public:
  void ClearAllObstacles() throw();
};
struct ScopedObstacleMemory {
  unsigned previous;
  ScopedObstacleMemory() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4b; }
  ~ScopedObstacleMemory() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x140756d80
void NavMeshObstacleManager::ClearAllObstacles() throw() {
  DAT_145a06010.LockForWrite();
  {
    ScopedObstacleMemory memory;
    FUN_140757fe0(this);

    ClearObstaclesFtor clear;
    FormIDMap.Clear(clear);
    OpenDoorMap.Clear(FUN_140764bc0);
    ClosedDoorMap.Clear(FUN_140764bc0);
    ColObjToObstacleMap.Clear(FUN_140764be0);
    QueuedClosedDoorA.Clear();
    QueuedOpenDoorA.Clear();
    QueuedRemovedDoorA.Clear();
    QueuedRefsToAddA.Clear();
    QueuedRefsToRemoveA.Clear();
    ObstaclesToAddToUpdateA.Clear();
    ObstaclesToRemoveFromUpdateA.Clear();
    ObstaclesUpdateA.Clear();
    BackgroundTasks.Clear();
    ProcessedTasks.Clear();
    CurrentNavMeshTaskMap.Clear(FUN_140764bb0);
  }
  DAT_145a06010.UnlockWrite();
}
}   // namespace f4m_140756d80
