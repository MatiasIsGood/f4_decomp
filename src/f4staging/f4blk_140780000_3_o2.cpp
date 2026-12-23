// src/f4staging/f4blk_140780000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x1407830f0
namespace f4m_1407830f0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

void FUN_14250f0d0(void*);

Object* FUN_1407830f0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	FUN_14250f0d0(&apThis->k8);
	return apThis;
}
}   // namespace f4m_1407830f0

// @f4 0x140783260
namespace f4m_140783260 {
// Vtable of the A* search class instantiated over the BSFastNavmesh tri-location and edge-handle types.
extern char DAT_142d00158[];

void FUN_141b11be0(unsigned char* list);
void FUN_141b10fc0(unsigned char* array);
void FUN_140783400(unsigned char* member);
void FUN_1407834c0(unsigned char* base);

// Destructor body of the A* search object.
void FUN_140783260(unsigned char* self)
{
    *(void**)self = DAT_142d00158;

    unsigned char* list = self + 0x138;
    void* heap = (*(uint32_t*)list & 0x80000000u) ? (void*)(list + 8) : *(void**)(list + 8);
    if (heap != NULL) {
        FUN_141b11be0(list);
        *(uint32_t*)(list + 0x20) = 0;
    }
    FUN_141b10fc0(list + 0x20);
    FUN_140783400(self + 0x50);
    return FUN_1407834c0(self + 0x10);
}
}   // namespace f4m_140783260

// @f4 0x1407832d0
namespace f4m_1407832d0 {
// FUN_1407832d0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407832d0 {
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
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1407832d0 {
    void FUN_1407832d0();

    SmallArrayAllocator_1407832d0 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1407832d0::FUN_1407832d0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1407832d0

// @f4 0x140783310
namespace f4m_140783310 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x38];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140783310(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140783310

// @f4 0x140783350
namespace f4m_140783350 {
// src: PC_PDB_2019 0x140783350
// BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >
// ::~BSTArray() (Shared/Pathfinding/Searches/NavMeshSearchClosePoint.cpp): releases the navmeshes, frees the storage
// and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSNavmesh, reduced: intrusive count at +8)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >;
}   // namespace f4m_140783350

// @f4 0x140783400
namespace f4m_140783400 {
struct Item14077e820_140783400
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block14077e820_140783400
{
    Item14077e820_140783400 items[84];
    Block14077e820_140783400* links[85];
    uint32_t count;
};

struct Pool14077e820_140783400
{
    uint32_t used;
    uint32_t capacity;
    Block14077e820_140783400* current;
    Block14077e820_140783400* freeBlocks;
};

void FUN_140781c30(Pool14077e820_140783400* pool, Block14077e820_140783400** link, uint32_t* out, bool flag);
void FUN_141b137e0(Pool14077e820_140783400* pool, Block14077e820_140783400* block);

void FUN_140783400(Pool14077e820_140783400* pool)
{
    Block14077e820_140783400* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block14077e820_140783400** link = block->links;
            uint32_t i = count;
            do
            {
                FUN_140781c30(pool, link, &out, true);
                ++link;
            } while (--i);
            FUN_140781c30(pool, link, &out, true);
        }
        FUN_141b137e0(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block14077e820_140783400** head = &pool->freeBlocks;
    Block14077e820_140783400* next = *head;
    while (next)
    {
        Block14077e820_140783400* doomed = next;
        next = next->links[0];
        FUN_141b137e0(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace f4m_140783400

// @f4 0x1407834c0
namespace f4m_1407834c0 {
struct PoolChunk {
    char items[0xc000];
    PoolChunk* next;
};

struct PoolHeader {
    PoolChunk* head;
    PoolHeader* self;
    PoolChunk* tail;
    PoolChunk* spare;
    uint64_t reserved;
    char* cursor;
    uint32_t count;
};

extern "C" void FUN_141b137e0(PoolHeader* pool, PoolChunk* chunk);

void FUN_1407834c0(PoolHeader* pool)
{
    if (pool->count != 0) {
        do {
            PoolChunk* chunk = pool->head;
            pool->cursor += 0x60;
            if ((uintptr_t)pool->cursor >= (uintptr_t)chunk + 0xc000) {
                PoolChunk* next = chunk->next;
                if (chunk == pool->tail) {
                    pool->reserved = 0;
                    pool->cursor = 0;
                    pool->self = pool;
                    pool->tail = 0;
                } else {
                    pool->cursor = (char*)next;
                }
                FUN_141b137e0(pool, chunk);
                pool->head = next;
            }
        } while (--pool->count != 0);
    }

    while (pool->head != 0) {
        PoolChunk* chunk = pool->head;
        PoolChunk* next = chunk->next;
        if (pool->head == pool->tail) {
            pool->reserved = 0;
            pool->cursor = 0;
            pool->self = pool;
            pool->tail = 0;
        } else {
            pool->cursor = (char*)next;
        }
        FUN_141b137e0(pool, pool->head);
        pool->head = next;
    }

    pool->tail = 0;
    pool->reserved = 0;
    pool->cursor = 0;
    pool->self = pool;

    while (pool->spare != 0) {
        PoolChunk* chunk = pool->spare;
        PoolChunk* next = chunk->next;
        FUN_141b137e0(pool, pool->spare);
        pool->spare = next;
    }
}
}   // namespace f4m_1407834c0

// @f4 0x1407835c0
namespace f4m_1407835c0 {
// FUN_1407835c0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407835c0 {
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
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1407835c0 {
    void FUN_1407835c0();

    SmallArrayAllocator_1407835c0 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1407835c0::FUN_1407835c0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1407835c0

// @f4 0x140783600
namespace f4m_140783600 {
// FUN_140783600: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140783600 {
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
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140783600 {
    void FUN_140783600();

    SmallArrayAllocator_140783600 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140783600::FUN_140783600()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140783600

// @f4 0x140783660
namespace f4m_140783660 {
// FUN_140783660: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140783660 {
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
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140783660 {
    void FUN_140783660();

    SmallArrayAllocator_140783660 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140783660::FUN_140783660()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140783660

// @f4 0x1407836b0
namespace f4m_1407836b0 {
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_140783350(void* self);

struct Cls_1407836b0 {
    uint8_t unk00[8];
    uint8_t unk08[0x110];
    uint32_t flags118;
    uint32_t unk11c;
    void* data120;
    uint8_t unk128[0x38];
    uint32_t unk160;
    uint8_t unk164[0x14];
    void* unk178;
};

struct RefCounted_1407836b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1407836b0(Cls_1407836b0* self)
{
    void* rc = self->unk178;
    if (rc != nullptr) {
        RefCounted_1407836b0* obj = static_cast<RefCounted_1407836b0*>(rc);
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(obj, 1);
        }
    }
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x118;
    void* rax;
    if ((*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) != 0) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        FUN_141b11be0(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x48) = 0;
    }
    FUN_141b10fc0(rbx + 0x48);
    FUN_140783350(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1407836b0

// @f4 0x140783750
namespace f4m_140783750 {
// FUN_140783750: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140783750 {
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
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140783750 {
    void FUN_140783750();

    SmallArrayAllocator_140783750 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140783750::FUN_140783750()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140783750

// @f4 0x140783790
namespace f4m_140783790 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140783790 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140783790 {
    RefCounted140783790* object;

    SmartPointer140783790* FUN_140783790(const SmartPointer140783790& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140783790* SmartPointer140783790::FUN_140783790(const SmartPointer140783790& other)
{
    RefCounted140783790* newObject = other.object;
    RefCounted140783790* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140783790

// @f4 0x140783980
namespace f4m_140783980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140783980(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140783980

// @f4 0x1407839d0
namespace f4m_1407839d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140783260(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407839d0(void* apArg1, int apArg2)
{
    FUN_140783260(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407839d0

// @f4 0x140783a30
namespace f4m_140783a30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140783a30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140783a30

// @f4 0x140783a80
namespace f4m_140783a80 {
extern "C" void* DAT_142d00178;
extern "C" void FUN_140783260(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct NavMeshSearchClosePoint_140783a80 {
    void* vtable;
    uint8_t unk08[0x160];
    void* unk168;
};

extern "C" NavMeshSearchClosePoint_140783a80* FUN_140783a80(NavMeshSearchClosePoint_140783a80* self, uint32_t flags)
{
    self->vtable = &DAT_142d00178;
    uint32_t f = flags;
    void* ref = self->unk168;
    if (ref != nullptr) {
        long* count = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(count) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(ref, 1);
        }
    }
    FUN_140783260(self);
    if (f & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140783a80

// @f4 0x140783b10
namespace f4m_140783b10 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<24> SmallPointerStorage_140783b10;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140783b10> SmallPointerAllocator_140783b10;

// An array of up to 3 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140783b10 : public SmallPointerStorage_140783b10
{
public:
    BSTArrayBase base;  // 0x20
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140783b10(SmallPointerArray_140783b10* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140783b10 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140783b10

// @f4 0x140783b90
namespace f4m_140783b90 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
};



unsigned int FUN_140783b90(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u8 = (unsigned short)apArg1->u8;
	v2->u10 = apArg1->u10;
	}
	}
	return v1;
}
}   // namespace f4m_140783b90

// @f4 0x140783c10
namespace f4m_140783c10 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
};



unsigned int FUN_140783c10(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x20);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u8 = (unsigned short)apArg1->u8;
	v2->u10 = apArg1->u10;
	v2->u14 = apArg1->u14;
	v2->u18 = apArg1->u18;
	}
	}
	return v1;
}
}   // namespace f4m_140783c10

// @f4 0x140783c90
namespace f4m_140783c90 {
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
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t FUN_140783c90();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140783c90()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_140783c90

// @f4 0x140783ce0
namespace f4m_140783ce0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000) ? static_cast<void*>(&storage) : storage.heap;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7fffffff;
    }

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[N];
    } storage;
};

struct Sample {
    uint32_t id;
    float a;
    float b;
    float c;
};

struct SampleArray : BSTSmallArrayHeapAllocator<0x40>, BSTArrayBase {
    void FUN_140783ce0(uint32_t id, float a, float b, float c);
};

// Appends a sample.
void SampleArray::FUN_140783ce0(uint32_t id, float a, float b, float c) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    uint32_t index = AddUninitialized(functor, Capacity(), sizeof(Sample));
    Sample& sample = static_cast<Sample*>(Data())[index];
    sample.id = id;
    sample.a = a;
    sample.b = b;
    sample.c = c;
}
}   // namespace f4m_140783ce0

// @f4 0x140783d80
namespace f4m_140783d80 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element_140783d80
{
    uint32_t id;                // 0x00
    float x;                    // 0x04
    float y;                    // 0x08
    float z;                    // 0x0c
};

struct Owner_140783d80 : public BSTSmallArrayHeapAllocator<0x40>
{
    BSTArrayBase base;          // 0x48
    char pad4c[4];
    uint32_t maskA;             // 0x50
    uint32_t maskB;             // 0x54

    void FUN_140783d80(uint32_t id, bool setA, bool setB, float x, float y, float z);
};

void Owner_140783d80::FUN_140783d80(uint32_t id, bool setA, bool setB, float x, float y, float z)
{
    if (setA)
        maskA |= id;
    if (setB)
        maskB |= id;
    if (!setA && !setB)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(Element_140783d80));
        Element_140783d80* element = &((Element_140783d80*)GetData())[index];
        element->id = id;
        element->x = x;
        element->y = y;
        element->z = z;
    }
}
}   // namespace f4m_140783d80

// @f4 0x140783e20
namespace f4m_140783e20 {
// src: PC_PDB_2019 (layouts of AStarNode / AStarQueue; the location and edge types are 32 and 24 bytes)
struct BSFastNavmeshTriLocation
{
    unsigned __int64 uiStorage[4];
};

struct BSFastNavmeshEdgeHandle
{
    unsigned __int64 uiStorage[3];
};

template <class T_LOCATION, class T_EDGE>
class AStarNode
{
public:
    float fCost;                     // 00
    float fHeuristic;                // 04
    T_LOCATION NodeData;             // 08
    T_EDGE ParentLink;               // 28
    unsigned __int64 iKey;           // 40
    AStarNode* pParentAStarNode;     // 48
    AStarNode** ppPrevNode;          // 50
    AStarNode* pNextNode;            // 58

    float GetFitness() const { return fHeuristic + fCost; }
};

template <class T_LOCATION, class T_EDGE>
class AStarQueue
{
public:
    enum { NUM_BUCKETS = 20 };

    float fMaxFitness;                                      // 00
    AStarNode<T_LOCATION, T_EDGE>* Buckets[NUM_BUCKETS];    // 08

    void AddNode(AStarNode<T_LOCATION, T_EDGE>* apNode);
};

// src: PC_PDB_2019 0x140783e20
template <class T_LOCATION, class T_EDGE>
void AStarQueue<T_LOCATION, T_EDGE>::AddNode(AStarNode<T_LOCATION, T_EDGE>* apNode)
{
    float fFitness = apNode->GetFitness();
    unsigned int uiBucket;
    if (fFitness >= fMaxFitness)
        uiBucket = NUM_BUCKETS - 1;
    else
        uiBucket = (unsigned int)(fFitness * (NUM_BUCKETS - 1) / fMaxFitness);

    AStarNode<T_LOCATION, T_EDGE>** ppNode = &Buckets[uiBucket];
    while (*ppNode)
    {
        if ((*ppNode)->GetFitness() >= fFitness)
            break;
        ppNode = &(*ppNode)->pNextNode;
    }

    if (*ppNode)
        (*ppNode)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppNode;
    apNode->ppPrevNode = ppNode;
    *ppNode = apNode;
}

template class AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>;
}   // namespace f4m_140783e20

// @f4 0x140783ea0
namespace f4m_140783ea0 {

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : BSFastNavmeshTriHandle(other), Location(other.Location) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

template<class T, class E>
class AStarNode {
public:
    float fCost, fHeuristic;
    T NodeData;
    E ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    AStarNode(const T& data) : fCost(0), fHeuristic(0), NodeData(data),
        iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}
};

struct BSTObjectArenaHeapAlloc {};
template<class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
public:
    template<class U> T* Allocate(const U& data) {
        return new (Reserve()) T(data);
    }
};

template<class T, class E, int N>
class AStarNodeHeap {
public:
    BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena;
    AStarNode<T,E>* AllocateNode(const T& data) { return Arena.Allocate(data); }
};

template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
        Node* QLeftEntryNode(unsigned index) const { return pNodes[index]; }
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor {
        V& rValueStore;
        explicit ExtractValueFunctor(V& store) : rValueStore(store) {}
        void operator()(const V& value) { rValueStore = value; }
    };

    template<class F>
    static bool Search(const Node* root, const K& aiKey, F& functor) {
        do {
            const unsigned count = root->uiUsedEntries;
            unsigned first = 0;
            unsigned last = count;
            while (first < last) {
                unsigned middle = (last + first) >> 1;
                if (aiKey <= root->Entries[middle].QKey())
                    last = middle;
                else
                    first = middle + 1;
            }
            if (last < count && root->Entries[last].QKey() == aiKey) {
                functor(root->Entries[last].QValue());
                return true;
            }
            root = root->QLeftEntryNode(last);
        } while (root);
        return false;
    }
    template<class F>
    bool SearchAtRoot(const K& key, F& functor) const {
        return pRoot && Search(pRoot, key, functor);
    }
    bool GetAtImpl(const K& key, V& value) const {
        ExtractValueFunctor extract(value);
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const K& key, const V& value);
};

template<class K, class V, class P> class BSTHashMapTraits {
public:
    typedef K Key;
    typedef V Value;
    typedef P Policy;
};
template<class Traits> class BSTHashMapBase : public Traits, public Traits::Policy {
public:
    bool GetAt(const typename Traits::Key& key, typename Traits::Value& value) const {
        return this->GetAtImpl(key, value);
    }
    bool SetAt(const typename Traits::Key& key, const typename Traits::Value& value) {
        return this->SetAtImpl(key, value);
    }
};
template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<K,V,BSTBTreePolicy<K,V,Entry,Alloc,PageSize,Mode> > > {};

template<class T, class E> class AStarQueue {
public:
    void RemoveNode(AStarNode<T,E>* apNode) {
        if (apNode->ppPrevNode)
            *apNode->ppPrevNode = apNode->pNextNode;
        if (apNode->pNextNode)
            apNode->pNextNode->ppPrevNode = apNode->ppPrevNode;
        apNode->ppPrevNode = nullptr;
        apNode->pNextNode = nullptr;
    }
    void AddNode(AStarNode<T,E>* node);
};

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class T, class E> struct CopyConstructNodeHelper {
    AStarNodeHeap<T,E,512>& rHeap;
    const T& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<T,E,512>& heap, const T& data) : rHeap(heap), rNodeData(data) {}
    AStarNode<T,E>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

class BSIntrusiveRefCounted {
    unsigned uiRefCount;
};
class AStarSearchBase : public BSIntrusiveRefCounted {};
template<class FirstType, class SecondType> struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template<class T, class E, int N> class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<T,E> SearchNode;
    struct MapEntry : BSTTuple<unsigned __int64, SearchNode*> {
        unsigned __int64 QKey() const { return First; }
        SearchNode* QValue() const { return Second; }
    };
    typedef BSTBTree<unsigned __int64, SearchNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMap;
    virtual ~AStarSearch();
    AStarNodeHeap<T,E,512> NodeHeap;
    NodeMap AStarNodeMap;
    AStarQueue<T,E> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const Helper& arHelper, SearchNode*& pastarNode) {
        if (AStarNodeMap.GetAt(aiKey, pastarNode)) {
            if (afCost >= pastarNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(pastarNode);
            pastarNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }
        pastarNode = arHelper.Create();
        pastarNode->iKey = aiKey;
        pastarNode->fCost = afCost;
        AStarNodeMap.SetAt(aiKey, pastarNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const T& arNodeData, SearchNode*& arpRetNode) {
        CopyConstructNodeHelper<T,E> helper(NodeHeap, arNodeData);
        return GetOrCreateAStarNode(aiKey, afCost, helper, arpRetNode);
    }
    SearchNode* AddNode(unsigned __int64 aiKey, const T& aNodeData, float afCost, float afHeuristic);
};

// src: PC_PDB_2019 0x140783ea0
template<> AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>*
AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::AddNode(
    unsigned __int64 aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    SearchNode* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost, aNodeData, pastarNode)) {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}
}   // namespace f4m_140783ea0
