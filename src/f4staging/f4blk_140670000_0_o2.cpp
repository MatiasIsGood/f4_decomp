// src/f4staging/f4blk_140670000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140670000
namespace f4m_140670000 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_140670000(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_140670000

// @f4 0x140670120
namespace f4m_140670120 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_140670120(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_140670120

// @f4 0x1406702a0
namespace f4m_1406702a0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1406702a0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1406702a0

// @f4 0x1406702e0
namespace f4m_1406702e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1406702e0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1406702e0

// @f4 0x140670340
namespace f4m_140670340 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140670340(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140670340

// @f4 0x1406703a0
namespace f4m_1406703a0 {
// Family reference: matched local task-0993; this target has 32 drains, 512 strings, stride 16 and distinct FaceGen bindings.
// src: RTTI identifies BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8;};
struct Pool;
struct Drain {void FUN_14066e1d0(Pool**);};
struct Embedded {void* field0;void FUN_1406729d0();};
struct Pool {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* allocation;
void FUN_140673800();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x10600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x10508);}
};
void FUN_141b7dbe0(void*);void FUN_141b6d1a0(void*);
extern void* DAT_1459de828;
extern const unsigned char DAT_142cea5f8[];
namespace BSFaceGenDB {namespace FG {struct DBTraits;}}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
Pool pool;~EntryDB();};}
template<>BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::~EntryDB(){vtable=DAT_142cea5f8;{Pool* current=&pool;current->FUN_140673800();Pool* context=current;for(unsigned __int64 i=32;i;--i)current->Drains().FUN_14066e1d0(&context);DAT_1459de828=0;StringEntry* end=current->StringEnd();for(int i=511;i>=0;--i)(--end)->name.~BSFixedString();current->field80.FUN_1406729d0();FUN_141b7dbe0(current->allocation);}FUN_141b6d1a0(this);}
}   // namespace f4m_1406703a0

// @f4 0x140670460
namespace f4m_140670460 {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x11470];
    unsigned char m11500;
    uint8_t pad11501[0xff];
    unsigned char m11600;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern void* DAT_1458d08a0;
extern uint8_t DAT_142cea5c0[];
void FUN_14066e2c0(void*, void*);
void FUN_140672a90(void*);
void FUN_1406738b0(void*);
void FUN_141b41e60(void*);
void FUN_141b6d1a0(Object*);
void FUN_141b7dbe0(void*);

void FUN_140670460(Object* apArg1)
{
    apArg1->m0 = DAT_142cea5c0;
    Object2* sub2 = (Object2*)&apArg1->m100;
    FUN_1406738b0(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x20;
        do
        {
            FUN_14066e2c0(&sub2->m11600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_1458d08a0 = (void*)cur;
    uintptr_t cur2 = (uintptr_t)&sub2->m11500;
    int cur3 = 0x1ff;
    do
    {
        cur2 -= 0x18;
        Object4* sub3 = (Object4*)cur2;
        FUN_141b41e60(&sub3->m10);
        FUN_141b41e60(sub3);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    FUN_140672a90(&sub2->m80);
    FUN_141b7dbe0(sub2->m88);
    FUN_141b6d1a0(apArg1);
}
}   // namespace f4m_140670460

// @f4 0x140670520
namespace f4m_140670520 {
struct ResourcePool;
struct FixedString
{
    const void* entry;
};

struct StringRecord
{
    FixedString name;
    uintptr_t recordState;
};

struct PoolLock
{
    uint32_t state;
    uint32_t waiters;
};

struct StringCache
{
    uint8_t cacheHeader[0x80];
    PoolLock lock;
    ResourcePool* pool;
    uint8_t cacheStorage[0xe478];
    StringRecord records[512];
};

void FUN_141b41e60(FixedString* name);
void FUN_1406729d0(PoolLock* lock);
void FUN_141b7dbe0(ResourcePool* pool);

void FUN_140670520(StringCache* cache)
{
    int remaining = (sizeof(cache->records) / sizeof(cache->records[0])) - 1;
    StringRecord* end = cache->records + (sizeof(cache->records) / sizeof(cache->records[0]));
    do
    {
        --end;
        FUN_141b41e60(&end->name);
    } while (--remaining >= 0);

    FUN_1406729d0(&cache->lock);
    FUN_141b7dbe0(cache->pool);
}
}   // namespace f4m_140670520

// @f4 0x140670580
namespace f4m_140670580 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_140672a90(void* self);
extern "C" void FUN_141b7dbe0(void* self);

struct Cls_140670580 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x8];
    void* ptr88;
};

extern "C" void FUN_140670580(Cls_140670580* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x11500;
    int edi = 0x1FF;
    do {
        rbx -= 0x18;
        FUN_141b41e60(rbx + 0x10);
        FUN_141b41e60(rbx);
        --edi;
    } while (edi >= 0);
    FUN_140672a90(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* p = self->ptr88;
    FUN_141b7dbe0(p);
}
}   // namespace f4m_140670580

// @f4 0x140670600
namespace f4m_140670600 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140670600(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140670600

// @f4 0x1406706d0
namespace f4m_1406706d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_1406729d0(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1406706d0(NiAVObject* object)
{
    FUN_1406729d0(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1406706d0

// @f4 0x1406706f0
namespace f4m_1406706f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_140672a90(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1406706f0(NiAVObject* object)
{
    FUN_140672a90(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1406706f0

// @f4 0x140670710
namespace f4m_140670710 {
struct EntryNode_140670710 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_140670710* apEntry);
extern "C" void FUN_1400f0580(void* apQueue, EntryNode_140670710* apEntry);

struct QueueSlot_140670710 {
    EntryNode_140670710* pHead;
    EntryNode_140670710** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140670710* apEntry) {
        FUN_1400f0580(this, apEntry);
    }
};

struct BucketQueue_140670710 {
    QueueSlot_140670710 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140670710* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140670710 {
    uint64_t aHeader[8416];
    BucketQueue_140670710 ReleaseQueue;
};

extern "C" EntryDBMgr_140670710* DAT_1459de828;

struct RHandle_140670710 {
    EntryNode_140670710* pEntry;
    ~RHandle_140670710();
};

// src: PC_PDB_2019 0x140670710
RHandle_140670710::~RHandle_140670710() {
    EntryNode_140670710* entry = pEntry;
    if (entry) {
        EntryDBMgr_140670710* db = DAT_1459de828;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_140670710

// @f4 0x140670770
namespace f4m_140670770 {
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_140670770(void* self)
{
    int count = 0x1FF;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x10408;
    do {
        p -= 0x10;
        FUN_141b41e60(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_140670770

// @f4 0x1406707b0
namespace f4m_1406707b0 {
extern "C" void FUN_141b41e60(void* self);

struct Element_1406707b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1406707b0(uint8_t* self)
{
    uint8_t* p = self + 0x11400;
    int32_t count = 0x1ff;
    do {
        p -= 0x18;
        FUN_141b41e60(p + 0x10);
        FUN_141b41e60(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1406707b0

// @f4 0x140670800
namespace f4m_140670800 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140670800(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140670800

// @f4 0x140670870
namespace f4m_140670870 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140670870(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140670870

// @f4 0x1406709f0
namespace f4m_1406709f0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void (*DAT_142c176f8)(void* self);

struct Cls_1406709f0 {
    uint8_t unk00[0x68];
};

extern "C" void FUN_1406709f0(Cls_1406709f0* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x88;
    int edi = 3;
    do {
        rbx -= 0x20;
        if (*reinterpret_cast<void**>(rbx) != nullptr) {
            (DAT_142c176f8)(rbx);
            void* rsi = *reinterpret_cast<void**>(rbx);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rsi, false);
            *reinterpret_cast<void**>(rbx) = nullptr;
            *reinterpret_cast<void**>(rbx + 8) = nullptr;
            *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
        }
        --edi;
    } while (edi >= 0);
}
}   // namespace f4m_1406709f0

// @f4 0x140670a80
namespace f4m_140670a80 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// An object whose array sits at +0x10.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x10];
    HeapArray array;

    void FUN_140670a80();
};

void FUN_141b41e60(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FUN_140670a80()
{
    array.Destroy();
    FUN_141b41e60(this);
}
}   // namespace f4m_140670a80

// @f4 0x140670b30
namespace f4m_140670b30 {
void FUN_141b41e60();

void FUN_140670b30(void)
{
    FUN_141b41e60();
    return;
}
}   // namespace f4m_140670b30

// @f4 0x140670b40
namespace f4m_140670b40 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x18];
    HeapArray array;

    void FUN_140670b40();
};

void FUN_141b41e60(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FUN_140670b40()
{
    array.Destroy();
    FUN_141b41e60(this);
}
}   // namespace f4m_140670b40

// @f4 0x140670c10
namespace f4m_140670c10 {
// BSStringPool::Entry: a string pool node; only its address is used here. // src: PDB 1.10.155
namespace BSStringPool {
    struct Entry;
}

// Facegen coordinate file payload; its destructor is FUN_140670900. // src: PDB 1.10.155
struct FanFgFileDataS {
    unsigned int egmKey;
    unsigned int egtKey;
};

// Object with an intrusive reference count. // src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

namespace BSFaceGenDB {
    // Common header of the facegen database entries. // src: PDB 1.10.155
    struct BaseData : BSIntrusiveRefCounted {
        BSFixedString Name;
    };

    namespace FG {
        // Coordinate-morph entry of the facegen database. // src: PDB 1.10.155
        struct CoordData : BaseData {
            FanFgFileDataS Data;
        };
    }
}

// BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>. // src: PDB 1.10.155
struct BSTSmartPointer {
    BSFaceGenDB::FG::CoordData* pPtr;
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};

// ~FanFgFileDataS. // src: PDB 1.10.155
void FUN_140670900(FanFgFileDataS* aThis);

// ~BSFixedString. // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* aThis);

// MemoryManager::UpdateInitState. // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* aCbuffer, unsigned int* aFence);

// MemoryManager::Deallocate. // src: PDB 1.10.155
void FUN_141b0f2e0(unsigned char* aCbuffer, void* aMemory, bool aFree);

// MemoryManager::Instance's static buffer (cbuffer) and init fence (uiinitFence). // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

BSTSmartPointer& BSTSmartPointer::operator=(const BSTSmartPointer& aRhs)
{
    BSFaceGenDB::FG::CoordData* pPtr = aRhs.pPtr;
    BSFaceGenDB::FG::CoordData* pOld = this->pPtr;

    if (pPtr != pOld) {
        if (pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
        this->pPtr = pPtr;
        if (pOld != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
            // Last reference released: destroy the payload, the name, then free the object.
            FUN_140670900(&pOld->Data);
            FUN_141b41e60(&pOld->Name);
            if (DAT_1438cce00 != 2u)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pOld, false);
        }
    }
    return *this;
}
}   // namespace f4m_140670c10

// @f4 0x140670c90
namespace f4m_140670c90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140670900(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_140670c90(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            FUN_140670900(p + 16);
            FUN_141b41e60(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_140670c90

// @f4 0x140670d10
namespace f4m_140670d10 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_14066bc00(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_140670d10(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_14066bc00(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140670d10

// @f4 0x140670d90
namespace f4m_140670d90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_14066bc00(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_140670d90(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_14066bc00(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_140670d90

// @f4 0x140670e00
namespace f4m_140670e00 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140670e00(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140670e00

// @f4 0x140670e40
namespace f4m_140670e40 {
// src: PC_PDB_2019 0x140670e40

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4192];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;

namespace BSResource {

template <>
RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::FG::DBTraits>
>& RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::FG::DBTraits>
>::operator=(Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSFaceGenDB::FG::DBTraits>* db = DAT_1459de828;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_140670e40

// @f4 0x140670ec0
namespace f4m_140670ec0 {
// src: PC_PDB_2019 0x140670ec0

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits {}; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4448];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSResource {

template <>
RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::TRI::DBTraits>
>& RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::TRI::DBTraits>
>::operator=(Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSFaceGenDB::TRI::DBTraits>* db = DAT_1458d08a0;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_140670ec0

// @f4 0x140670f40
namespace f4m_140670f40 {
struct RefPtr {
    void* pointee;
};

void FUN_141b41ed0(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* FUN_140670f40(FlaggedHolder* self, const FlaggedHolder* rhs)
{
    self->flag = rhs->flag;
    FUN_141b41ed0(&self->ref, &rhs->ref);
    return self;
}
}   // namespace f4m_140670f40
