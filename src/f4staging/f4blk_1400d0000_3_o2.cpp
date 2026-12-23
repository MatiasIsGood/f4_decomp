// src/f4staging/f4blk_1400d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1400d3020
namespace f4m_1400d3020 {
struct NiPoint3;  // NiPoint3
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d3020();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint3Array::FUN_1400d3020()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d3020

// @f4 0x1400d3060
namespace f4m_1400d3060 {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void FUN_141b114b0(ScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage_1400d3060(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_1400d3060

// @f4 0x1400d3290
namespace f4m_1400d3290 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_1400d3290 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_1400d3290 {
    QueueElem_1400d3290 items[32];
    QueuePage_1400d3290* next;
};

struct PagedQueue_1400d3290 {
    QueuePage_1400d3290* headPage;
    QueuePage_1400d3290** tailNextPtr;
    QueuePage_1400d3290* tailPage;
    QueuePage_1400d3290* freePages;
    QueueElem_1400d3290* writePtr;
    QueueElem_1400d3290* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1400d3290* queue, QueuePage_1400d3290* page);

inline void PagedQueue_1400d3290::ReleaseHeadPage(bool freeMem) {
    QueuePage_1400d3290* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy BSFixedString-keyed paged queue entries and release all pages)
void DestroyPagedQueue_1400d3290(PagedQueue_1400d3290* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1400d3290();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_1400d3290* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_1400d3290

// @f4 0x1400d33b0
namespace f4m_1400d33b0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1400dab80(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1400d33b0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1400dab80(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1400d33b0

// @f4 0x1400d3470
namespace f4m_1400d3470 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1400dab90(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1400d3470(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1400dab90(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1400d3470

// @f4 0x1400d35c0
namespace f4m_1400d35c0 {
// FUN_1400d35c0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d35c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d35c0 {
    void FUN_1400d35c0();

    SmallArrayAllocator_1400d35c0 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_1400d35c0::FUN_1400d35c0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1400d35c0

// @f4 0x1400d3600
namespace f4m_1400d3600 {
// FUN_1400d3600: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d3600 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d3600 {
    void FUN_1400d3600();

    SmallArrayAllocator_1400d3600 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d3600::FUN_1400d3600()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1400d3600

// @f4 0x1400d3640
namespace f4m_1400d3640 {
// FUN_1400d3640: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d3640 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d3640 {
    void FUN_1400d3640();

    SmallArrayAllocator_1400d3640 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d3640::FUN_1400d3640()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1400d3640

// @f4 0x1400d3680
namespace f4m_1400d3680 {
// FUN_1400d3680: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d3680 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d3680 {
    void FUN_1400d3680();

    SmallArrayAllocator_1400d3680 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d3680::FUN_1400d3680()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1400d3680

// @f4 0x1400d36c0
namespace f4m_1400d36c0 {
// FUN_1400d36c0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d36c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d36c0 {
    void FUN_1400d36c0();

    SmallArrayAllocator_1400d36c0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d36c0::FUN_1400d36c0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1400d36c0

// @f4 0x1400d3810
namespace f4m_1400d3810 {
struct EntryNode_1400d3810 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400d3810* apEntry);
extern "C" void FUN_140011ed0(void* apQueue, EntryNode_1400d3810* apEntry);

struct QueueSlot_1400d3810 {
    EntryNode_1400d3810* pHead;
    EntryNode_1400d3810** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400d3810* apEntry) {
        FUN_140011ed0(this, apEntry);
    }
};

struct BucketQueue_1400d3810 {
    QueueSlot_1400d3810 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400d3810* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1400d3810 {
    uint64_t aHeader[1248];
    BucketQueue_1400d3810 ReleaseQueue;
};

extern "C" EntryDBMgr_1400d3810* DAT_1458d0790;

struct RHandle_1400d3810 {
    EntryNode_1400d3810* pEntry;
    ~RHandle_1400d3810();
};

// src: PC_PDB_2019 0x1400d3810
RHandle_1400d3810::~RHandle_1400d3810() {
    EntryNode_1400d3810* entry = pEntry;
    if (entry) {
        EntryDBMgr_1400d3810* db = DAT_1458d0790;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1400d3810

// @f4 0x1400d3870
namespace f4m_1400d3870 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_1400d3870(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1400d3870

// @f4 0x1400d39c0
namespace f4m_1400d39c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1400d39c0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1400d39c0

// @f4 0x1400d3a00
namespace f4m_1400d3a00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1400d3a00(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1400d3a00

// @f4 0x1400d3a80
namespace f4m_1400d3a80 {
extern void FUN_141b41e60(void*);
extern void FUN_1400aae20(void*);

struct S { char pad[0x18]; char field; };

void FUN_1400d3a80(S* self)
{
    FUN_141b41e60((char*)self + 0x18);
    FUN_1400aae20(self);
}
}   // namespace f4m_1400d3a80

// @f4 0x1400d3ae0
namespace f4m_1400d3ae0 {
// addr: 0x1400d3ae0
// src: RTTI


extern void* DAT_142c4bdf0[];
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* alloc);

struct RefCounted_1400d3ae0
{
    virtual void Release(int flags);

    uint8_t unk08[0x28];
    long refCount;
};

template <class T>
struct SmartPtr_1400d3ae0
{
    ~SmartPtr_1400d3ae0()
    {
        T* p = ptr;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0)
                p->Release(1);
        }
    }

    T* ptr;
};

template <class T>
struct Array_1400d3ae0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    ~Array_1400d3ae0()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct BSExtraData_1400d3ae0
{
    void* vftable;
    BSExtraData_1400d3ae0* pNext;
    uint16_t flags;
    uint8_t type;

    ~BSExtraData_1400d3ae0()
    {
        vftable = DAT_142c4bdf0;
    }
};

struct Extra_1400d3ae0 : BSExtraData_1400d3ae0
{
    Array_1400d3ae0<void*> items;
    SmartPtr_1400d3ae0<RefCounted_1400d3ae0> task;

    void FUN_1400d3ae0();
};

void Extra_1400d3ae0::FUN_1400d3ae0()
{
    task.~SmartPtr_1400d3ae0<RefCounted_1400d3ae0>();
    items.~Array_1400d3ae0<void*>();
    BSExtraData_1400d3ae0::~BSExtraData_1400d3ae0();
}
}   // namespace f4m_1400d3ae0

// @f4 0x1400d3bb0
namespace f4m_1400d3bb0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d3bb0_Array_1400d3bb0 {
    ~FUN_1400d3bb0_Array_1400d3bb0()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d3bb0_ExtraData_1400d3bb0 : public BSExtraData {
public:
    FUN_1400d3bb0_Array_1400d3bb0 array;
};

void FUN_1400d3bb0(FUN_1400d3bb0_ExtraData_1400d3bb0* data)
{
    data->array.~FUN_1400d3bb0_Array_1400d3bb0();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d3bb0

// @f4 0x1400d3c00
namespace f4m_1400d3c00 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { char pad[0x30]; long refs; };
void FUN_1400d3c00(char* self)
{
    R* p = *(R**)(self + 0x18);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = *(void***)p;
            ((void (*)(R*, int))vt[0])(p, 1);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3c00

// @f4 0x1400d3c50
namespace f4m_1400d3c50 {
extern "C" void FUN_141b41e60(void* a);
class BSExtraData { public: virtual void f() {} char pad[8]; };
void FUN_1400d3c50(char* self)
{
    FUN_141b41e60(self + 0x28);
    FUN_141b41e60(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3c50

// @f4 0x1400d3c90
namespace f4m_1400d3c90 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c4bdf0[];
unsigned int FUN_141b22460(unsigned __int64);
void FUN_141b0f450(void*, void*);

void FUN_1400d3c90(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	unsigned int r0 = FUN_141b22460(v0);
	if (!(unsigned int)r0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	apThis->pVtable = DAT_142c4bdf0;
	return;
	}
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400d3c90

// @f4 0x1400d3d10
namespace f4m_1400d3d10 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { void* vt; long refs; };
void FUN_1400d3d10(char* self)
{
    R* p = *(R**)(self + 0x20);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = *(void***)p;
            ((void (*)(R*, int))vt[0])(p, 1);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3d10

// @f4 0x1400d3d50
namespace f4m_1400d3d50 {
extern "C" void FUN_1400d2f60(void* a);
class BSExtraData { public: virtual void f() {} char pad[8]; };
void FUN_1400d3d50(char* self)
{
    FUN_1400d2f60(self + 0x18);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3d50

// @f4 0x1400d3e20
namespace f4m_1400d3e20 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d3e20_Array_1400d3e20 {
    ~FUN_1400d3e20_Array_1400d3e20()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d3e20_ExtraData_1400d3e20 : public BSExtraData {
public:
    FUN_1400d3e20_Array_1400d3e20 array;
};

void FUN_1400d3e20(FUN_1400d3e20_ExtraData_1400d3e20* data)
{
    data->array.~FUN_1400d3e20_Array_1400d3e20();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d3e20

// @f4 0x1400d3eb0
namespace f4m_1400d3eb0 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { void* vt; long refs; };
void FUN_1400d3eb0(char* self)
{
    R* p = *(R**)(self + 0x18);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = (void**)p->vt;
            ((void (*)(R*))vt[1])(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3eb0

// @f4 0x1400d3f10
namespace f4m_1400d3f10 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { void* vt; long refs; };
void FUN_1400d3f10(char* self)
{
    R* p = *(R**)(self + 0x18);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = (void**)p->vt;
            ((void (*)(R*))vt[1])(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3f10

// @f4 0x1400d3f50
namespace f4m_1400d3f50 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d3f50_Array_1400d3f50 {
    ~FUN_1400d3f50_Array_1400d3f50()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d3f50_ExtraData_1400d3f50 : public BSExtraData {
public:
    FUN_1400d3f50_Array_1400d3f50 array;
};

void FUN_1400d3f50(FUN_1400d3f50_ExtraData_1400d3f50* data)
{
    data->array.~FUN_1400d3f50_Array_1400d3f50();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d3f50

// @f4 0x1400d3fd0
namespace f4m_1400d3fd0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1400d3fd0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1400d3fd0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

class ExtraWithArray_1400d3fd0 : public BSExtraData
{
public:
    void FUN_1400d3fd0();

    char pad10[8];
    BSTArray_1400d3fd0<void*> items;    // 0x18
};

void ExtraWithArray_1400d3fd0::FUN_1400d3fd0()
{
    this->ExtraWithArray_1400d3fd0::~ExtraWithArray_1400d3fd0();
}
}   // namespace f4m_1400d3fd0
