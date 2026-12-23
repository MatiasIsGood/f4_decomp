// src/f4staging/f4blk_142750000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14275b0c0
namespace f4m_14275b0c0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_14275b0c0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_14275b0c0

// @f4 0x14275b310
namespace f4m_14275b310 {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock_14275b310
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock_14275b310* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable_14275b310
{
	void*                m_unk00;   // 00
	PoolBlock_14275b310* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool_14275b310
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable_14275b310 m_table;      // 10

	void FUN_14274e9a0(PoolTable_14275b310* a_table, void* a_result, bool a_flag);
	void FUN_141b138c0(PoolBlock_14275b310* a_block);
	void FUN_141b13890();

	void ClearTable()
	{
		void* result;
		FUN_14274e9a0(&m_table, &result, true);
	}

	void FUN_14275b310();
};

// Clears the pool: runs FUN_14274e9a0 on the table, frees every block of the list, zeroes the count, then FUN_141b13890.
void BlockPool_14275b310::FUN_14275b310()
{
	ClearTable();
	PoolBlock_14275b310* block = m_table.m_blocks;
	while (block) {
		PoolBlock_14275b310* current = block;
		block = block->m_next;
		FUN_141b138c0(current);
	}
	m_count = 0;
	FUN_141b13890();
}
}   // namespace f4m_14275b310

// @f4 0x14275b4c0
namespace f4m_14275b4c0 {
void FUN_141b13890(void*);
void FUN_1427632d0(void*, unsigned char);

void FUN_14275b4c0(void* apArg1)
{
    FUN_1427632d0(apArg1, 1);
    FUN_141b13890(apArg1);
}
}   // namespace f4m_14275b4c0

// @f4 0x14275b4e0
namespace f4m_14275b4e0 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14275b4e0 {
    uint64_t flags;
};

extern "C" void FUN_14275b4e0(Cls_14275b4e0* self)
{
    self->flags &= 0xFFFFFFFFFFFFFFFEULL;
    void* rbx = reinterpret_cast<void*>(self->flags);
    if (rbx == nullptr) {
        return;
    }
    if (FUN_1426ed210(rbx) != 0) {
        return;
    }
    FUN_1426ebfa0(rbx);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_14275b4e0

// @f4 0x14275b6a0
namespace f4m_14275b6a0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// Returns a block to the global memory pool.
inline void PoolFree(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, block, 0);
}

// One 24-byte slot of the scatter table.
struct ScatterTableSlot14275b6a0 {
    uint64_t key;
    uint64_t value;
    ScatterTableSlot14275b6a0* next;
};

void FUN_142767c60(ScatterTableSlot14275b6a0* slot, uint64_t* value);

struct ScatterTable14275b6a0 {
    void Clear();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t sentinel;
    ScatterTableSlot14275b6a0* entries;
};

// src: reasoned name (destroys every occupied slot, frees the slot block and resets the table)
void ScatterTable14275b6a0::Clear()
{
    if (entries) {
        ScatterTableSlot14275b6a0* slot = entries;
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (slot->next) {
                FUN_142767c60(slot, &slot->value);
                slot->next = 0;
            }
            ++slot;
        }
        PoolFree(entries);
        capacity = 0;
        free = 0;
        entries = 0;
        lastFree = 0;
    } else {
        capacity = 0;
        free = 0;
        lastFree = 0;
    }
}
}   // namespace f4m_14275b6a0

// @f4 0x14275b760
namespace f4m_14275b760 {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct RefCountedData_140ed8d00_14275b760 {
    volatile long refCount;
};

void FUN_142703a20(RefCountedData_140ed8d00_14275b760* data);

struct RefHolder_140ed8d00_14275b760 {
    uint64_t unk00;
    RefCountedData_140ed8d00_14275b760* data;
};

void FUN_14275b760(RefHolder_140ed8d00_14275b760* holder)
{
    RefCountedData_140ed8d00_14275b760* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        FUN_142703a20(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_14275b760

// @f4 0x14275b7c0
namespace f4m_14275b7c0 {
struct TriggerEnterEventSink;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; the count word sits at +0x0.
struct RefCountedBlock_14275b7c0
{
    volatile long value;
};

// Object holding the block pointer at +8.
struct BlockHolder_14275b7c0
{
    void* unk00;
    RefCountedBlock_14275b7c0* block;
};

void FUN_14275cb80(RefCountedBlock_14275b7c0* object);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);
void FUN_141b41e60(void* field);

// Drops the held block, then destroys the string field the holder starts with.
void FUN_14275b7c0(BlockHolder_14275b7c0* holder)
{
    {
        RefCountedBlock_14275b7c0* object = holder->block;
        if (object != nullptr && _InterlockedDecrement(&object->value) == 0)
        {
            FUN_14275cb80(object);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0((uint64_t*)&DAT_1438cc980, (TriggerEnterEventSink*)object, false);
        }
    }

    FUN_141b41e60(holder);
}
}   // namespace f4m_14275b7c0

// @f4 0x14275b830
namespace f4m_14275b830 {
extern "C" void FUN_1412f9a60(void* self, void* fn, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1413033a0();
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141318db0 {
    volatile long refCount;
};

struct Cls_141318db0 {
    uint64_t unk00;
    RefCounted_141318db0* ref;
};

extern "C" void FUN_14275b830(Cls_141318db0* self)
{
    RefCounted_141318db0* rbx = self->ref;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            FUN_1412f9a60(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(&FUN_1413033a0), true);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_14275b830

// @f4 0x14275b8a0
namespace f4m_14275b8a0 {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct RefCountedData_140ed8d00_14275b8a0 {
    volatile long refCount;
};

void FUN_142718050(RefCountedData_140ed8d00_14275b8a0* data);

struct RefHolder_140ed8d00_14275b8a0 {
    uint64_t unk00;
    RefCountedData_140ed8d00_14275b8a0* data;
};

void FUN_14275b8a0(RefHolder_140ed8d00_14275b8a0* holder)
{
    RefCountedData_140ed8d00_14275b8a0* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        FUN_142718050(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_14275b8a0

// @f4 0x14275b920
namespace f4m_14275b920 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* state);
void FUN_142753550(void* p, void (*fn)(), bool flag); void FUN_142767c00();
struct SharedBlock_14275b920 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_14275b920 { void* owner; SharedBlock_14275b920* block; void Release(); };
void SharedHolder_14275b920::Release() { SharedBlock_14275b920* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { FUN_142753550(b->data, &FUN_142767c00, true); if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_14275b920

// @f4 0x14275b980
namespace f4m_14275b980 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14275b980 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void FUN_14275b980(Cls_14275b980* self)
{
    void* rbx = self->unk08;
    if (rbx == nullptr) {
        return;
    }
    if (FUN_1426ed210(rbx) != 0) {
        return;
    }
    FUN_1426ebfa0(rbx);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_14275b980

// @f4 0x14275b9e0
namespace f4m_14275b9e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Shared_14275b9e0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;
};

void FUN_14271b7e0(Shared_14275b9e0* p);

struct Holder_14275b9e0
{
    void* pad0;
    Shared_14275b9e0* shared;
};

void FUN_14275b9e0(Holder_14275b9e0* self)
{
    Shared_14275b9e0* p = self->shared;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        FUN_14271b7e0(p);
        delete p;
    }
}
}   // namespace f4m_14275b9e0

// @f4 0x14275ba40
namespace f4m_14275ba40 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FUN_142703a20(RefCounted* object);
void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_14275ba40(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_142703a20(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_14275ba40

// @f4 0x14275baa0
namespace f4m_14275baa0 {
extern "C" void FUN_14275cb80(void* object);
extern "C" void FUN_141b0f450(void* manager, void* state);
extern "C" void FUN_141b0f2e0(void* manager, void* object, bool unk);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The engine's fixed string, used as the base class.  src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    volatile long m_uRefCount;  // 0x00
};

// The object being destroyed.  src: reasoned name
struct Derived : BSFixedString
{
    RefObject* m_pRef;   // 0x08
    uint64_t m_uField10; // 0x10
};

// src: reasoned name — releases the stored reference and the base string.
void FUN_14275baa0(Derived* self)
{
    RefObject* ref = self->m_pRef;
    self->m_uField10 = 0;

    if (ref)
    {
        if (_InterlockedDecrement(&ref->m_uRefCount) == 0)
        {
            FUN_14275cb80(ref);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, ref, false);
        }
    }

    ((BSFixedString*)self)->~BSFixedString();
}
}   // namespace f4m_14275baa0

// @f4 0x14275bb20
namespace f4m_14275bb20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
struct Shared_14275bb20 {
    long references;  // 00
};
struct Holder_14275bb20 {
    char pad00[8];
    Shared_14275bb20* shared;  // 08
    char pad10[8];
    void* extra;               // 18
};
void FUN_142718050(Shared_14275bb20* object);

// Clears +0x18 and drops the holder's reference; on the last one destroys the object and frees it on the engine heap.
void FUN_14275bb20(Holder_14275bb20* holder)
{
    Shared_14275bb20* object = holder->shared;
    holder->extra = 0;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        FUN_142718050(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_14275bb20

// @f4 0x14275bba0
namespace f4m_14275bba0 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct SharedMap_14275bba0;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void FUN_142767c00(void* entry, void* value);
void FUN_142753550(SharedMap_14275bba0* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_14275bba0 {
    uint64_t unk00;
};

struct SharedMapBlock_14275bba0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_14275bba0 map;
};

struct SharedMapHandle_14275bba0 {
    uint64_t unk00;
    SharedMapBlock_14275bba0* block;
    uint64_t cursor;
};

void FUN_14275bba0(SharedMapHandle_14275bba0* handle)
{
    SharedMapBlock_14275bba0* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        FUN_142753550(&block->map, FUN_142767c00, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_14275bba0

// @f4 0x14275bc10
namespace f4m_14275bc10 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14275bc10 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14275bc10(Cls_14275bc10* self)
{
    void* rbx = self->unk08;
    self->unk10 = nullptr;
    if (rbx != nullptr) {
        if (FUN_1426ed210(rbx) == 0) {
            FUN_1426ebfa0(rbx);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
}
}   // namespace f4m_14275bc10

// @f4 0x14275bc80
namespace f4m_14275bc80 {
struct SharedStorage
{
    long references;
};

struct SharedResource
{
    void* owner;
    SharedStorage* storage;
    void* view;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14271b7e0(SharedStorage* storage);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_14275bc80(SharedResource* resource)
{
    SharedStorage* storage = resource->storage;
    resource->view = 0;
    if (storage && !_InterlockedDecrement(&storage->references))
    {
        FUN_14271b7e0(storage);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
}
}   // namespace f4m_14275bc80

// @f4 0x14275be90
namespace f4m_14275be90 {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock_14275be90
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock_14275be90* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable_14275be90
{
	void*                m_unk00;   // 00
	PoolBlock_14275be90* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool_14275be90
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable_14275be90 m_table;      // 10

	void FUN_14274e9a0(PoolTable_14275be90* a_table, void* a_result, bool a_flag);
	void FUN_141b138c0(PoolBlock_14275be90* a_block);
	void FUN_141b13890();

	void ClearTable()
	{
		void* result;
		FUN_14274e9a0(&m_table, &result, true);
	}

	void FUN_14275be90();
};

// Clears the pool: runs FUN_14274e9a0 on the table, frees every block of the list, zeroes the count, then FUN_141b13890.
void BlockPool_14275be90::FUN_14275be90()
{
	ClearTable();
	PoolBlock_14275be90* block = m_table.m_blocks;
	while (block) {
		PoolBlock_14275be90* current = block;
		block = block->m_next;
		FUN_141b138c0(current);
	}
	m_count = 0;
	FUN_141b13890();
}
}   // namespace f4m_14275be90

// @f4 0x14275bf10
namespace f4m_14275bf10 {
struct FUN_14275bf10_Object {
    volatile long refCount;
    uint8_t reserved[0xc];
    uint8_t member[1];
};

struct FUN_14275bf10_Pointer {
    FUN_14275bf10_Object* object;
};

void FUN_142767c00();
void FUN_142753550(void* member, void (*callback)(), bool flag);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Drops a reference; at zero runs the member cleanup and frees the object through the pool.
void FUN_14275bf10(FUN_14275bf10_Pointer* pointer)
{
    FUN_14275bf10_Object* object = pointer->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        FUN_142753550(object->member, FUN_142767c00, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_14275bf10

// @f4 0x14275bf70
namespace f4m_14275bf70 {
// A reference-counted payload; the count occupies the first word.
struct RefCounted {
    long refCount;
};

// A counted handle holding a pointer to the payload at offset zero.
struct CountedHandle {
    RefCounted* ptr;
};

extern "C" {
void FUN_14275cb80(void* obj);
void FUN_141b0f450(void* registry, int* state);
void FUN_141b0f2e0(void* registry, void* obj, int flags);
extern int DAT_1438cce00;
extern int DAT_1438cc980;
}

extern "C" void FUN_14275bf70(CountedHandle* handle)
{
    RefCounted* obj = handle->ptr;
    if (!obj)
        return;
    if (_InterlockedDecrement(&obj->refCount) != 0)
        return;

    FUN_14275cb80(obj);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, obj, 0);
}
}   // namespace f4m_14275bf70

// @f4 0x14275bfd0
namespace f4m_14275bfd0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1413033a0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412f9a60(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_14275bfd0(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412f9a60(&object->unknown010, DAT_1413033a0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14275bfd0
