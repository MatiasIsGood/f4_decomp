// src/f4staging/f4blk_140180000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14018f060
namespace f4m_14018f060 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_14018f060(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_14018f060

// @f4 0x14018f170
namespace f4m_14018f170 {
struct ArrayEntry;

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void FUN_141b10d10(uint32_t* count, ArrayEntry* entries, uint32_t destination,
                  uint32_t source, uint32_t tailCount, uint32_t elementSize);

void FUN_14018f170(EntryArray* array, uint32_t index, uint32_t removeCount)
{
    uint32_t& count = array->count;
    if (removeCount == count)
    {
        if (array->entries)
            count = 0;
        return;
    }

    FUN_141b10d10(&count, array->entries, index, index + removeCount,
                  count - index - removeCount, 0x10);
    count -= removeCount;
}
}   // namespace f4m_14018f170

// @f4 0x14018f1d0
namespace f4m_14018f1d0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class IOTask {
public:
    virtual ~IOTask();

    long DecRefCount() {
        return _InterlockedDecrement(&iRefCount);
    }

private:
    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    unsigned eState;
    const bool bPausable;
    IOTask();
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const unsigned newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

class QueuedPromoteReferencesTask : public IOTask {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14018f1d0
void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<QueuedPromoteReferencesTask> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_14018f1d0

// @f4 0x14018f280
namespace f4m_14018f280 {
struct QueuePage {
    void* entries[32];
    QueuePage* next;
};

struct PagedQueue {
    void* allocator;
    QueuePage* first;
    QueuePage** appendLink;
    QueuePage* last;
    QueuePage* freePages;
    void* readCursor;
    QueuePage* readPage;

    void FUN_14018f280(bool releasePage);
};

void FUN_141b138c0(PagedQueue*, QueuePage*);

void PagedQueue::FUN_14018f280(bool releasePage)
{
    QueuePage*& head = first;
    QueuePage* page = head;
    QueuePage* next = page->next;
    if (page == last) {
        appendLink = &head;
        readCursor = 0;
        readPage = 0;
        last = 0;
    } else {
        readPage = next;
    }

    if (releasePage) {
        FUN_141b138c0(this, page);
        head = next;
    } else {
        page->next = freePages;
        QueuePage* recycled = head;
        head = next;
        freePages = recycled;
    }
}
}   // namespace f4m_14018f280

// @f4 0x14018f300
namespace f4m_14018f300 {
struct PoolBlock_14018f300
{
    void* items[32];
    PoolBlock_14018f300* next;
};

struct BlockPool_14018f300
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14018f300** tailLink;
    PoolBlock_14018f300* current;
    PoolBlock_14018f300* freeList;
    void** cursor;
    PoolBlock_14018f300* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_14018f300* pool, size_t size);

void** FUN_14018f300(BlockPool_14018f300* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14018f300* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14018f300*)FUN_141b138a0(pool, sizeof(PoolBlock_14018f300));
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
}   // namespace f4m_14018f300

// @f4 0x14018f3b0
namespace f4m_14018f3b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char FUN_14018d700(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* FUN_141b138a0(void*, int);

int FUN_14018f3b0(Object* arKey, void* arValue, void* apArg1)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = FUN_141b138a0(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = FUN_14018d700(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 1);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = FUN_141b138a0(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_14018f3b0

// @f4 0x14018f550
namespace f4m_14018f550 {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*DAT_142c18040)(void*, uint64_t, const void*, uint64_t);

void FUN_14018f550(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    DAT_142c18040(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    DAT_142c18040(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace f4m_14018f550

// @f4 0x14018f620
namespace f4m_14018f620 {
struct Entry;

struct Block_14018f620
{
    Entry* slots[32];   // 0x000
    Entry* next;        // 0x100
};

struct Iterator_14018f620
{
    Iterator_14018f620(Entry* a_entry, void* a_owner) : entry(a_entry), owner(a_owner) {}

    Entry* entry;       // 00
    void* owner;        // 08
};

struct Container_14018f620
{
    uint64_t unk00;     // 00
    void* owner;        // 08
    uint64_t unk10;     // 10
    Block_14018f620* block;       // 18
    uint64_t unk20;     // 20
    Entry* end;         // 28
    Entry* cur;         // 30

    Entry* GetEndEntry() const
    {
        Entry* entry = end;
        Block_14018f620* b = block;
        if (b && entry >= (Entry*)&b->next && b->next)
            entry = b->next;
        return entry;
    }

    Iterator_14018f620 FUN_14018f620();
};

Iterator_14018f620 Container_14018f620::FUN_14018f620()
{
    return cur == end ? Iterator_14018f620(GetEndEntry(), 0) : Iterator_14018f620(owner ? cur : 0, owner);
}
}   // namespace f4m_14018f620

// @f4 0x14018f7d0
namespace f4m_14018f7d0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14018f7d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14018f7d0

// @f4 0x14018f820
namespace f4m_14018f820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14018f820(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14018f820

// @f4 0x14018f870
namespace f4m_14018f870 {
// BGSQueuedGrassModelHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BGSQueuedGrassModelHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BGSQueuedGrassModelHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142c4f558[];
extern const void* const DAT_142c4f610[];
extern const void* const DAT_142c5bc48[];
extern const void* const DAT_142c5bd00[];
// base-class constructor
void FUN_141ca8880(BGSQueuedGrassModelHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BGSQueuedGrassModelHandles (BSQueuedResourceCollection constructor inlined)
BGSQueuedGrassModelHandles* ConstructBGSQueuedGrassModelHandles(BGSQueuedGrassModelHandles* handles, void* arg1, void* arg2)
{
    FUN_141ca8880(handles, arg1, arg2, true);
    handles->vtable = DAT_142c4f558;
    handles->postFlushNotifyVtable = DAT_142c4f610;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142c5bc48;
    handles->postFlushNotifyVtable = DAT_142c5bd00;
    return handles;
}
}   // namespace f4m_14018f870

// @f4 0x14018fe50
namespace f4m_14018fe50 {
class BGSGrassManager;
class MemoryManager;
void FUN_14018fe50(uint8_t *self);
class BGSGrassManager {
public:
    void Clear();
};
class MemoryManager {
    friend void FUN_14018fe50(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_1458d0a98;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_140194ff0(uint8_t *);
void FUN_1401953b0(uint8_t *);

inline uint32_t decref_19(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

void FUN_14018fe50(uint8_t *self)
{
    int64_t *v1;
    struct { uint32_t v; } w_v2;
    uint8_t *v3;
    int64_t *v4;

    w_v2.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x20;
    ((BGSGrassManager *)(self))->Clear();
    v3 = *(uint8_t **)(self + 0x78);
    if (v3 != (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
    }
    DAT_146a8c9c0 = w_v2.v;
    v4 = *(int64_t **)(self + 0x60);
    if (v4 != (int64_t *)0x0) {
        v1 = v4 + 1;
        decref_19(v1, v4);
    }
    FUN_140194ff0 ((uint8_t *)(self + 0x40));
    FUN_1401953b0 ((uint8_t *)(self + 0x10));
    DAT_1458d0a98 = 0;
    return;
}
}   // namespace f4m_14018fe50
