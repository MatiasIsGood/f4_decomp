// src/f4staging/f4blk_140230000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <atomic>

// @f4 0x14023a040
namespace f4m_14023a040 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Reference-counted object with a 16-bit count; a zero memory size marks a static object.
class ReferencedObject
{
public:
    virtual ~ReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    union
    {
        struct
        {
            uint16_t referenceCount;
            uint16_t memorySize;
        };
        volatile long countAndSize;
    };

    void RemoveReference()
    {
        if (memorySize != 0)
        {
            long previous;
            long updated;
            do
            {
                previous = countAndSize;
                updated = (previous & 0xffff0000) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&countAndSize, updated, previous) != previous);
            if (static_cast<uint16_t>(updated) == 0)
                DeleteThis();
        }
    }
};

// Array element; only its object reference needs releasing.
struct Element
{
    char unk00[0x50];
    ReferencedObject* object;
    char unk58[0x28];

    void Release()
    {
        if (object)
            object->RemoveReference();
        object = 0;
    }
};

// Thread stack allocator: blocks are freed in reverse order of allocation.
struct StackAllocator
{
    void* unk00;
    void* unk08;
    int32_t slabSize;
    int32_t unk14;
    char* current;
    void* unk20;
    char* firstNonStackEnd;
};

void FUN_141507190(StackAllocator* allocator, void* block, int32_t size);

inline void FreeStackBlock(StackAllocator* allocator, void* block, int32_t size)
{
    int32_t alignedSize = (size + 15) & ~15;
    if (size <= allocator->slabSize && static_cast<char*>(block) + alignedSize == allocator->current &&
        allocator->firstNonStackEnd != block)
        allocator->current = static_cast<char*>(block);
    else
        FUN_141507190(allocator, block, alignedSize);
}

// Heap allocator used for array storage.
class HeapAllocator
{
public:
    virtual ~HeapAllocator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void FreeBuffer(void* buffer, int32_t size);
};

extern unsigned long DAT_145b02960; // thread slot of the memory router
extern HeapAllocator DAT_14382a4d0;

inline HeapAllocator* Heap() { return &DAT_14382a4d0; }

// Array that starts in a block of the thread stack allocator.
struct LocalElementArray
{
    Element* data;
    int32_t size;
    int32_t capacityAndFlags;
    Element* localMemory;
    int32_t initialCapacity;

    void FUN_14023a040();
};

// Destroys the array: releases the elements, returns the stack block and frees any heap storage.
void LocalElementArray::FUN_14023a040()
{
    Element* elements = data;
    if (localMemory == elements)
    {
        for (int32_t index = size - 1; index >= 0; --index)
            elements[index].Release();
        size = 0;
    }
    FreeStackBlock(static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960)), localMemory,
                   (initialCapacity * static_cast<int32_t>(sizeof(Element)) + 127) & ~127);
    elements = data;
    for (int32_t index = size - 1; index >= 0; --index)
        elements[index].Release();
    size = 0;
    if (capacityAndFlags >= 0)
        Heap()->FreeBuffer(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Element)));
    data = 0;
    capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_14023a040

// @f4 0x14023a1e0
namespace f4m_14023a1e0 {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long slot);
extern "C" void FUN_141507190(void *pool, char *top, int aligned);

// A dynamic array of 32-byte elements: the buffer, its element count and the block count the buffer was reserved for.
struct ArrayStub
{
    char *data;
    unsigned int unk08;
    int flags;
    char *end;
    int size;

    void FUN_14023a1e0();
};

// Per-thread scratch pool: the block still on offer and the two addresses that describe the last grant.
struct ScratchStub
{
    void *unk00;
    void *unk08;
    int unk10;
    int unk14;
    char *unk18;
    void *unk20;
    char *unk28;
};

// A global object whose first entry is its function table; the game calls it through that table.
struct MemMgrStub
{
    void (**vft)();
};

typedef void (__fastcall *FreeFn)(MemMgrStub *self, void *block, unsigned int bytes);

extern "C" int DAT_145b02960;
extern MemMgrStub DAT_14382a4d0;

// Drops the array's contents: gives the buffer back to the scratch pool when it is the last thing the pool handed
// out, otherwise to the memory manager, and leaves the array empty with its buffer marked as not owned.
void ArrayStub::FUN_14023a1e0()
{
    char *end = this->end;

    if (end == this->data)
        this->unk08 = 0;

    // Pool grants are whole 128-byte blocks; the buffer's end is rounded up to a 16-byte boundary.
    int bytes = (this->size * 32 + 127) & ~127;
    ScratchStub *pool = (ScratchStub *)TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & ~15;

    if (bytes <= pool->unk10 && end + aligned == pool->unk18 && pool->unk28 != end)
        pool->unk18 = end;
    else
        FUN_141507190(pool, end, aligned);

    this->unk08 = 0;

    // The block count sits in the low 30 bits of the flags; the sign bit says the buffer is not ours to free.
    if (this->flags >= 0)
        ((FreeFn)DAT_14382a4d0.vft[4])(&DAT_14382a4d0, this->data, (this->flags & 0x3fffffff) * 32);

    this->data = 0;
    this->flags = (int)0x80000000;
}
}   // namespace f4m_14023a1e0

// @f4 0x14023a2a0
namespace f4m_14023a2a0 {
// A reference-counted game object. Its fourth virtual (vtable +0x18) runs when the shared
// count reaches zero. The count lives in a dword at +0x08 that is really two 16-bit fields:
// the low word counts references, the high word marks the object's sharing state, and the
// atomic updates work on the whole dword while only the low word ever changes.
struct RefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Release();
    union {
        long refCount;   // +0x08 as a dword, for the interlocked update
        struct {
            unsigned short count;   // +0x08
            unsigned short state;   // +0x0A
        };
    };
};

// Releases a held reference: clears the pointer, and when the object is shared, drops one
// from its reference count with an interlocked exchange; the object's Release runs once the
// low word of the count reaches zero.
void FUN_14023a2a0(RefObj** pp) {
    RefObj* p = *pp;
    if (p != 0 && p->state != 0) {
        long cur;
        long newVal;
        do {
            cur = p->refCount;
            newVal = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
        } while (_InterlockedCompareExchange(&p->refCount, newVal, cur) != cur);
        if ((unsigned short)newVal == 0) {
            p->Release();
        }
    }
    *pp = 0;
}
}   // namespace f4m_14023a2a0

// @f4 0x14023a300
namespace f4m_14023a300 {
class hkClass;

class hkReferencedObject14023a300 {
public:
    virtual ~hkReferencedObject14023a300();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14023a300 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14023a300 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14023a300(hkReferencedObject14023a300*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14023a300* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14023a300

// @f4 0x14023a360
namespace f4m_14023a360 {
class hkClass;

class hkReferencedObject14023a360 {
public:
    virtual ~hkReferencedObject14023a360();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14023a360 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14023a360 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14023a360(hkReferencedObject14023a360*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14023a360* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14023a360

// @f4 0x14023a3c0
namespace f4m_14023a3c0 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void FUN_14023a3c0();
};

// Copies the other pointer, // Drops the reference and clears the pointer.
void PackedRefPointer::FUN_14023a3c0()
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = 0;
}
}   // namespace f4m_14023a3c0

// @f4 0x14023a4a0
namespace f4m_14023a4a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14023a4a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14023a4a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14023a4a0

// @f4 0x14023a4d0
namespace f4m_14023a4d0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_14023a4d0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_14023a4d0

// @f4 0x14023a540
namespace f4m_14023a540 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14023a540(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14023a540

// @f4 0x14023a5a0
namespace f4m_14023a5a0 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14023a5a0(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14023a5a0

// @f4 0x14023a600
namespace f4m_14023a600 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14023a600(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14023a600

// @f4 0x14023a660
namespace f4m_14023a660 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14023a660(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14023a660

// @f4 0x14023a6c0
namespace f4m_14023a6c0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceCount;

    void Release()
    {
        if ((_InterlockedDecrement(&referenceCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ReferencedObject
{
    void* primaryVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    HandleReference reference;
};

struct ReferencePair
{
    ReferencedObject* first;
    ReferencedObject* second;
};

void FUN_14023a6c0(ReferencePair* pair)
{
    if (pair->second)
    {
        pair->second->reference.Release();
    }
    if (pair->first)
    {
        pair->first->reference.Release();
    }
}
}   // namespace f4m_14023a6c0

// @f4 0x14023a730
namespace f4m_14023a730 {
extern void* DAT_142c66298[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_14023a730(void** apThis)
{
	*apThis = DAT_142c66298;
	FUN_140d3e590(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_14023a730

// @f4 0x14023a760
namespace f4m_14023a760 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14023a760 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

struct Ref_14023a760 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[8];
};

static inline void Release_14023a760(Ref_14023a760* ref)
{
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    FUN_141b41e60(&ref->unk10);
    FUN_141b41e60(&ref->unk08);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ref, false);
}

extern "C" void FUN_14023a760(Cls_14023a760* self)
{
    Release_14023a760(static_cast<Ref_14023a760*>(self->ptr10));
    Release_14023a760(static_cast<Ref_14023a760*>(self->ptr08));
}
}   // namespace f4m_14023a760

// @f4 0x14023a820
namespace f4m_14023a820 {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object;
struct Type1_50;

struct Member38_Object
{
	char data[0x10];
};

struct Member48_Object
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	BSTArrayHeapAllocator k8;
	unsigned int u18;
	char pad1c[0x4];
	BSTArrayHeapAllocator k20;
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	Member48_Object k48;
	Type1_50* p50;
};
#pragma pack(pop)

struct Type1_50
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_140241160();
void FUN_141b0f450(void*, void*);
void FUN_140240a60(void*, unsigned char);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

void FUN_14023a820(Object* apThis)
{
	FUN_140241160();
	Type1_50* v0 = apThis->p50;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	v0->k10.~BSFixedString();
	v0->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	FUN_140240a60(&apThis->k38, 1);
	FUN_141b10fc0(&apThis->k48);
	FUN_141b11250(&apThis->k38);
	if (apThis->k20.data)
	{
	apThis->k20.Deallocate();
	apThis->u30 = 0;
	}
	FUN_141b10fc0(&apThis->u30);
	FUN_141b11250(&apThis->k20);
	if (apThis->k8.data)
	{
	apThis->k8.Deallocate();
	apThis->u18 = 0;
	}
	FUN_141b10fc0(&apThis->u18);
	FUN_141b11250(&apThis->k8);
}
}   // namespace f4m_14023a820

// @f4 0x14023aa60
namespace f4m_14023aa60 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14023aa60(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14023aa60

// @f4 0x14023aac0
namespace f4m_14023aac0 {
// FUN_14023aac0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14023aac0 {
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

struct SmallArray_14023aac0 {
    void FUN_14023aac0();

    SmallArrayAllocator_14023aac0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_14023aac0::FUN_14023aac0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_14023aac0

// @f4 0x14023ab20
namespace f4m_14023ab20 {
extern void* DAT_142c632f8[]; // ??_7IMessageBoxCallback@@6B@

// The callback's reference-counted interface (count in the low 10 bits).
struct RefCounted_14023ab20
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

struct Owner_14023ab20
{
    uint8_t              unk00[0x20];
    RefCounted_14023ab20 ref; // 0x20
};

struct Callback_14023ab20
{
    void FUN_14023ab20(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Owner_14023ab20* owner;  // 0x10
};

void Callback_14023ab20::FUN_14023ab20()
{
    if (owner)
    {
        RefCounted_14023ab20* ref = &owner->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
        {
            ref->DeleteThis();
        }
    }
    vtable = DAT_142c632f8;
}
}   // namespace f4m_14023ab20

// @f4 0x14023ab60
namespace f4m_14023ab60 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14023ab60 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder_14023ab60 {
    uint64_t unk00;
    RefCounted_14023ab60* ptr;
};

extern "C" void FUN_14023ab60(Holder_14023ab60* self)
{
    RefCounted_14023ab60* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x10);
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x8);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14023ab60

// @f4 0x14023abc0
namespace f4m_14023abc0 {
// addr: 0x14023abc0
// src: FUN

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_14021f650(void* array, bool freeMemory);

struct EntryArray_14023abc0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~EntryArray_14023abc0()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct EntryOwner_14023abc0
{
    void* unk00;
    void* unk08;
    EntryArray_14023abc0 entries;
    void* unk28;
    uint8_t unk30[0x14];
    uint32_t unk44;
    bool unk48;
};

void FUN_14023abc0(EntryOwner_14023abc0* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk28 = 0;
    self->unk44 = 0;
    self->unk48 = false;
    if (self->entries.base.size > 0)
        FUN_14021f650(&self->entries, true);
    self->entries.~EntryArray_14023abc0();
}
}   // namespace f4m_14023abc0

// @f4 0x14023acf0
namespace f4m_14023acf0 {
struct hkMemoryAllocator {
    void** vftable;
};

typedef void (*BufFreeFn)(hkMemoryAllocator*, void*, unsigned int);

extern hkMemoryAllocator DAT_14382a4d0;
extern const unsigned char DAT_142c4cec8[];
extern const unsigned char DAT_142c4a7c0[];
extern const __m128 DAT_143828670;

struct hknpHit { char data[0x60]; };

struct Collector {
    const unsigned char* vftable;   // 0x00
    char pad08[8];                  // 0x08
    __m128 earlyOut;                // 0x10
    hknpHit* hits;                  // 0x20
    int hitCount;                   // 0x28
    unsigned int capacityAndFlags;  // 0x2c
    char rest[0x3f0 - 0x30];        // 0x30
    char visitedKeys[0x20];         // 0x3f0
};

void FUN_14018e110(void* member);

void FUN_14023acf0(Collector* self)
{
    FUN_14018e110((char*)self + 0x3f0);
    self->vftable = DAT_142c4cec8;
    self->earlyOut = DAT_143828670;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->hitCount = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    unsigned int capacity = self->capacityAndFlags;
    if ((int)capacity >= 0)
    {
        hknpHit* hits = self->hits;
        BufFreeFn freeFn = (BufFreeFn)DAT_14382a4d0.vftable[4];
        freeFn(&DAT_14382a4d0, hits, (capacity & 0x3fffffff) * sizeof(hknpHit));
    }
    self->hits = nullptr;
    self->capacityAndFlags = 0x80000000;
    self->vftable = DAT_142c4a7c0;
}
}   // namespace f4m_14023acf0

// @f4 0x14023ad70
namespace f4m_14023ad70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hknpClosestConnectPointCollector;
struct Object2;
struct Object3;

struct hknpClosestConnectPointCollector
{
    ~hknpClosestConnectPointCollector();
    void* m0; // +0x0
    uint8_t pad8[0x418];
    unsigned char m420; // +0x420
    uint8_t pad421[0x1f];
    unsigned char m440; // +0x440
    uint8_t pad441[0x6f];
    unsigned char m4b0; // +0x4b0
    uint8_t pad4b1[0xaf];
    Object3* m560; // +0x560
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c66098[];
extern unsigned char DAT_1438cc980[];
void* FUN_14023a760(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object2*);
void* FUN_141b11250(Object2*);
void* FUN_141b41e60(void*);
void FUN_141db48f0(hknpClosestConnectPointCollector*);

// src: PC_PDB_2019 0x14023ad70
hknpClosestConnectPointCollector::~hknpClosestConnectPointCollector()
{
    this->m0 = DAT_142c66098;
    Object2* sub = (Object2*)&this->m420;
    if (sub->m0 != 0)
    {
        FUN_141b111f0(sub);
        sub->m10 = 0;
    }
    void* value8 = this->m560;
    if (this->m560 != 0)
    {
        Object3* value3 = this->m560;
        if (_InterlockedDecrement((long*)&this->m560->m0) == 0)
        {
            FUN_141b41e60(&value3->m10);
            FUN_141b41e60(&value3->m8);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value3, 0);
        }
        value8 = value3;
    }
    FUN_14023a760(&this->m4b0);
    FUN_14023a760(&this->m440);
    if (sub->m0 != 0)
    {
        FUN_141b111f0(sub);
        sub->m10 = 0;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_141db48f0(this);
}
}   // namespace f4m_14023ad70

// @f4 0x14023ae60
namespace f4m_14023ae60 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding two reference-counted Havok objects (+0x10, +0x18) and a flag at +0x20.  src: reasoned
struct HavokReferencePairOwner_14023ae60 {
    void ReleaseReferences();

    uint8_t unk00[0x10];
    hkReferencedObject* first;
    hkReferencedObject* second;
    int32_t unk20;
};

// src: reasoned name (drops both references unless the flag is set)
void HavokReferencePairOwner_14023ae60::ReleaseReferences()
{
    if (unk20 == 0) {
        first->removeReference();
        second->removeReference();
    }
}
}   // namespace f4m_14023ae60

// @f4 0x14023afc0
namespace f4m_14023afc0 {
struct RefCounted_14023afc0 {
    void** vtable;
    uint16_t refCount;
    uint16_t unk0a;
};

struct Object_14023afc0 {
    uint64_t unk00[10];
    RefCounted_14023afc0* ptr50;
};

extern "C" void FUN_14023afc0(Object_14023afc0* self)
{
    RefCounted_14023afc0* p = self->ptr50;
    if (p != nullptr && p->unk0a != 0) {
        uint32_t oldVal;
        uint32_t newVal;
        do {
            oldVal = *(uint32_t*)&p->refCount;
            newVal = (oldVal - 1) ^ oldVal;
            newVal = (newVal & 0xFFFF) ^ oldVal;
        } while (_InterlockedCompareExchange((long*)&p->refCount, (long)newVal, (long)oldVal) != (long)oldVal);
        if ((uint16_t)newVal == 0) {
            void** vt = p->vtable;
            typedef void (*Dtor)(RefCounted_14023afc0*);
            ((Dtor)vt[3])(p);
        }
    }
    self->ptr50 = nullptr;
}
}   // namespace f4m_14023afc0
