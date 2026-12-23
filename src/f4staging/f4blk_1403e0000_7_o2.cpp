// src/f4staging/f4blk_1403e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1403e71d0
namespace f4m_1403e71d0 {
// The type info for the lookup.  src: data in the executable
extern "C" char DAT_1459d6e30[];

// The typed-object lookup.  src: traced callee
extern "C" void* FUN_141b97a10(void* a2, void* p);

// The reference lock init.  src: traced callee
extern "C" void FUN_1400244d0(void* p, uint32_t v);

// The owner.  src: reasoned name
struct Obj {
    uint8_t m_pad000[0x108];
    uint64_t m_uField108;   // +0x108
};

// Looks the object up when the high flag is set.  src: reasoned name
void** FUN_1403e71d0(void** out, Obj* a2)
{
    *out = 0;

    uint8_t bit = (uint8_t)(a2->m_uField108 >> 47) & 1;
    if (bit)
    {
        void* r = FUN_141b97a10(a2, DAT_1459d6e30);
        *out = r;

        if (r)
            FUN_1400244d0((char*)r + 0x18, 0);
    }

    return out;
}
}   // namespace f4m_1403e71d0

// @f4 0x1403e7220
namespace f4m_1403e7220 {
extern uint8_t DAT_142c876f8[];
extern uint8_t DAT_1459d6e30[];
extern void FUN_141b965e0(void* self);
extern void FUN_141b966c0(void* self, void* name);

struct ChildLockExtra {
    void* vtbl;
    uint64_t pad[2];
    BSSpinLock lock;
};

ChildLockExtra* FUN_1403e7220(ChildLockExtra* p)
{
    FUN_141b965e0(p);
    p->vtbl = DAT_142c876f8;
    p->lock.owningThread = 0;
    p->lock.lockCount = 0;
    p->lock;
    FUN_141b966c0(p, DAT_1459d6e30);
    return p;
}
}   // namespace f4m_1403e7220

// @f4 0x1403e72d0
namespace f4m_1403e72d0 {
extern "C" void FUN_140411410(void* self, void* other);
extern "C" void FUN_1403e3c90(void* self);

struct Cls_1403e72d0 {
    uint32_t unk00;
    uint8_t b04;
};

extern "C" Cls_1403e72d0* FUN_1403e72d0(Cls_1403e72d0* self, void* obj, uint8_t flag)
{
    FUN_140411410(obj, self);
    self->b04 = flag;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (*Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[0x8C])(obj);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x28);
    if (p != nullptr) {
        FUN_1403e3c90(p);
    }
    return self;
}
}   // namespace f4m_1403e72d0

// @f4 0x1403e7390
namespace f4m_1403e7390 {
void FUN_1403e8550(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1403e7390(void* apArg1)
{
    FUN_1403e8550(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1403e7390

// @f4 0x1403e7410
namespace f4m_1403e7410 {
struct Slot_1403e7410 {
    uint64_t f0;
};

struct Block_1403e7410 {
    Slot_1403e7410 slots[128];
    Block_1403e7410* next;
};

struct BlockQueue_1403e7410 {
    Block_1403e7410* head;
    Block_1403e7410** tailPtr;
    Block_1403e7410* tail;
    Block_1403e7410* freeList;
    Slot_1403e7410* writeCur;
    Slot_1403e7410* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_1403e7410* blk);
    void FUN_1403e7410();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1403e7410::FUN_1403e7410() {
    while (count != 0) {
        ++readCur;
        Slot_1403e7410* end = reinterpret_cast<Slot_1403e7410*>(&head->next);
        if (readCur >= end) {
            Block_1403e7410* next = *reinterpret_cast<Block_1403e7410**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1403e7410* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1403e7410* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1403e7410

// @f4 0x1403e7520
namespace f4m_1403e7520 {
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

void FUN_1403e91f0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1403e7520(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1403e91f0(entry, &entry->owner);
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
}   // namespace f4m_1403e7520

// @f4 0x1403e7650
namespace f4m_1403e7650 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0f2e0(void* manager, void* memory, bool aligned) throw();

class Counted_1403e7650
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Member_1403e7650;
void FUN_1403e7410(Member_1403e7650* member) throw();

struct Node_1403e7650
{
    Counted_1403e7650* owner;   // 0x00
    char pad08[8];
    char member[1];             // 0x10
};

void FUN_1403e7650(Node_1403e7650** holder)
{
    Node_1403e7650* node = *holder;
    if (node)
    {
        FUN_1403e7410((Member_1403e7650*)node->member);
        Counted_1403e7650* o = node->owner;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_1403e7650

// @f4 0x1403e7750
namespace f4m_1403e7750 {
uint64_t FUN_1403e7410(uint64_t);
class DispatchInterface1403e7750_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1403e7750(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_1403e7410((arg1 + 16));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value2 == 0) {
        return callResult1;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface1403e7750_28*>(value2)->Invoke();
}
}   // namespace f4m_1403e7750

// @f4 0x1403e77a0
namespace f4m_1403e77a0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1403e77a0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1403e77a0

// @f4 0x1403e77e0
namespace f4m_1403e77e0 {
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
RefCell42a* FUN_1403e77e0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1403e77e0

// @f4 0x1403e79f0
namespace f4m_1403e79f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object6* volatile m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x370];
    Object5* m370; // +0x370
};

struct Object5
{
    uint8_t pad0[0x190];
    unsigned char m190; // +0x190
};

struct Object6
{
    unsigned char m0; // +0x0
};

extern void* DAT_145b02e50;
Object2* FUN_1416269a0(void*, Object*);

int FUN_1403e79f0(Object3* apArg1, Object* apArg2)
{
    int value7 = 1;
    if (apArg2->m0 != 0)
    {
        int value6 = 1;
        if ((FUN_1416269a0(apArg2->m0, apArg2))->m0 == DAT_145b02e50)
        {
            int value5 = 1;
            Object4* graph = (&apArg2->m0)[0];
            Object6* out = apArg1->m0;
            if (graph->m370 != 0)
            {
                int value4 = 1;
                if (graph->m370->m190 != 0)
                {
                    out->m0 = 1;
                    value4 = 0;
                }
                value5 = value4;
            }
            value6 = value5;
        }
        value7 = value6;
    }
    return value7;
}
}   // namespace f4m_1403e79f0

// @f4 0x1403e7a60
namespace f4m_1403e7a60 {
struct Arg1;
class Type1_0;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	Type1_0* p0;
	char pad08[0x8];
	Member10_Arg1 k10;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1403e7410(void*);
void FUN_141b0f450(void*, void*);

void FUN_1403e7a60(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	FUN_1403e7410(&apArg1->k10);
	Type1_0* v0 = apArg1->p0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
}
}   // namespace f4m_1403e7a60

// @f4 0x1403e7ae0
namespace f4m_1403e7ae0 {
void FUN_1403f4250(void*, void*);

int FUN_1403e7ae0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1403f4250(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1403e7ae0

// @f4 0x1403e7b30
namespace f4m_1403e7b30 {
void FUN_1403f41d0(void*, void*);

int FUN_1403e7b30(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1403f41d0(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1403e7b30

// @f4 0x1403e7b50
namespace f4m_1403e7b50 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_1403e7b50(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403e7b50

// @f4 0x1403e7ba0
namespace f4m_1403e7ba0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1403e7410(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

Object* FUN_1403e7ba0(Object* apArg1, int apArg2)
{
    void* value7 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        FUN_1403e7410(&apArg1->m0->m10, apArg2);
        if (value->m0 != 0)
        {
            Object3* value3 = value->m0;
            long count0 = _InterlockedDecrement((long*)&value->m0->m8);
            if (count0 == 0)
            {
                value3->vf1();
            }
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        value7 = value;
    }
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
}   // namespace f4m_1403e7ba0

// @f4 0x1403e7c50
namespace f4m_1403e7c50 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403b6370(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403e7c50(void* object, uint32_t flags)
{
    FUN_1403b6370(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403e7c50

// @f4 0x1403e7cb0
namespace f4m_1403e7cb0 {
struct ChildLockExtraVTable;
struct MemoryManager;

struct BSChildLockExtra
{
    const ChildLockExtraVTable* vtable;
};

extern const ChildLockExtraVTable DAT_142c876f8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b96670(BSChildLockExtra* extra);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BSChildLockExtra* FUN_1403e7cb0(BSChildLockExtra* extra, uint32_t flags)
{
    extra->vtable = &DAT_142c876f8;
    FUN_141b96670(extra);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1403e7cb0

// @f4 0x1403e7d10
namespace f4m_1403e7d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459d6e70;
void* FUN_140388290(void*, int);
void* FUN_1403e8550(void*, unsigned char);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b11250(void*);

void* FUN_1403e7d10(Object* apArg1, int apArg2)
{
    FUN_140388290(&apArg1->m28, apArg2);
    FUN_1403e8550(&apArg1->m8, 1);
    FUN_141b10fc0(&apArg1->m18);
    FUN_141b11250(&apArg1->m8);
    DAT_1459d6e70 = 0;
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
}   // namespace f4m_1403e7d10

// @f4 0x1403e7da0
namespace f4m_1403e7da0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct SharedObject;
struct SharedObjectMethods
{
    void (*Destroy)(SharedObject*);
    void (*DeleteThis)(SharedObject*);
};

struct SharedObject
{
    SharedObjectMethods* methods;
    long references;
};

struct EntryList
{
    void* entries;
};

void FUN_1403e7410(EntryList* list);

struct EntryOwner
{
    SharedObject* shared;
    void* owner;
    EntryList list;
    EntryOwner* FUN_1403e7da0(uint32_t flags);
};

EntryOwner* EntryOwner::FUN_1403e7da0(uint32_t flags)
{
    FUN_1403e7410(&list);
    SharedObject* object = shared;
    if (object && !_InterlockedDecrement(&object->references))
        object->methods->DeleteThis(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1403e7da0

// @f4 0x1403e7e10
namespace f4m_1403e7e10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403b6370(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403e7e10(void* object, uint32_t flags)
{
    FUN_1403b6370(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403e7e10

// @f4 0x1403e7e70
namespace f4m_1403e7e70 {
// LOADED_CELL_DATA::AnimatedRefObject
struct LOADED_CELL_DATA_AnimatedRefObject {
    LOADED_CELL_DATA_AnimatedRefObject(const LOADED_CELL_DATA_AnimatedRefObject& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const LOADED_CELL_DATA_AnimatedRefObject& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::Add(const LOADED_CELL_DATA_AnimatedRefObject& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(LOADED_CELL_DATA_AnimatedRefObject));
    if (index != (uint32_t)-1) {
        new (&static_cast<LOADED_CELL_DATA_AnimatedRefObject*>(data)[index]) LOADED_CELL_DATA_AnimatedRefObject(item);
    }
    return index;
}
}   // namespace f4m_1403e7e70

// @f4 0x1403e7ee0
namespace f4m_1403e7ee0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};



unsigned int FUN_1403e7ee0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	unsigned __int64 v2 = apArg1->u0;
	apArg1->u0 = 0;
	v1->u0 = (unsigned __int64)v2;
	}
	return r0;
}
}   // namespace f4m_1403e7ee0

// @f4 0x1403e7f40
namespace f4m_1403e7f40 {
extern "C" void* FUN_1403e9e80(void* self);

struct Data_1403e7f40 {
    uint32_t value;
    uint8_t flag;
};

struct Obj_1403e7f40 {
    uint64_t unk00[6];
    uint32_t count;
};

extern "C" uint32_t FUN_1403e7f40(Obj_1403e7f40* self, Data_1403e7f40* src)
{
    void* result = FUN_1403e9e80(self);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = src->value;
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 4) = src->flag;
    }
    return self->count - 1;
}
}   // namespace f4m_1403e7f40

// @f4 0x1403e7f90
namespace f4m_1403e7f90 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

// Reference-counted object: refcount at +0x8, virtual slot 1 deletes it.
struct RefObject_1403e7f90
{
    virtual ~RefObject_1403e7f90();
    virtual void DeleteThis();

    volatile long refCount;
};

// Smart pointer that holds a reference to its object.
struct Pointer_1403e7f90
{
    Pointer_1403e7f90(RefObject_1403e7f90* p) throw() : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~Pointer_1403e7f90() throw()
    {
        if (object && AtomicDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    Pointer_1403e7f90& operator=(const Pointer_1403e7f90& other) throw()
    {
        RefObject_1403e7f90* old = object;
        if (old != other.object)
        {
            if (other.object)
                _InterlockedIncrement(&other.object->refCount);
            object = other.object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefObject_1403e7f90* object;
};

struct ListItem_1403e7f90
{
    ListItem_1403e7f90* next;
    ListItem_1403e7f90* prev;
    Pointer_1403e7f90 element;
};

struct Allocator_1403e7f90
{
    ListItem_1403e7f90* FUN_141bb7450() throw();

    uint32_t count;
};

// Doubly linked pointer list (head, tail, allocator with the count).
struct PointerList_1403e7f90
{
    void AddTail(const Pointer_1403e7f90& element) throw()
    {
        ListItem_1403e7f90* item = allocator.FUN_141bb7450();
        item->element = element;
        item->next = 0;
        item->prev = tail;
        if (tail)
            tail->next = item;
        else
            head = item;
        ++allocator.count;
        tail = item;
    }

    ListItem_1403e7f90* head;       // 0x180
    ListItem_1403e7f90* tail;       // 0x188
    Allocator_1403e7f90 allocator;  // 0x190
};

struct Owner_1403e7f90
{
    void FUN_1403e7f90(RefObject_1403e7f90* object);

    char pad00[0x180];
    PointerList_1403e7f90 list;     // 0x180
};

// Appends the object to the list, holding a reference to it.
void Owner_1403e7f90::FUN_1403e7f90(RefObject_1403e7f90* object)
{
    Pointer_1403e7f90 pointer(object);
    list.AddTail(pointer);
}
}   // namespace f4m_1403e7f90
