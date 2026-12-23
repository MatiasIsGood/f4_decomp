// src/f4staging/f4blk_140510000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1405150c0
namespace f4m_1405150c0 {
struct SelectedObject;
struct ObjectHandle;
struct SpinLock;

extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);
void FUN_1416a7560(ObjectHandle* output, SelectedObject* const* object);

struct SpinLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct SelectionAccess
{
    SpinLock* lock;

    void Enter(SpinLock& target)
    {
        lock = &target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Leave();
    }
};

struct SelectionArray
{
    uint32_t storageFlags;
    union
    {
        SelectedObject** allocated;
        SelectedObject* embedded[1];
    };
    uint32_t count;

    SelectedObject** Data()
    {
        return storageFlags & 0x80000000u ? embedded : allocated;
    }
};

struct ObjectSelection
{
    static const size_t objectsOffset = 0x40;
    static const size_t lockOffset = 0xc8;
    static const size_t selectedIndexOffset = 0xd8;

    SelectionArray& Objects()
    {
        return *reinterpret_cast<SelectionArray*>(reinterpret_cast<char*>(this) + objectsOffset);
    }

    SpinLock& Lock()
    {
        return *reinterpret_cast<SpinLock*>(reinterpret_cast<char*>(this) + lockOffset);
    }

    uint32_t SelectedIndex() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + selectedIndexOffset);
    }

    void FUN_1405150c0(ObjectHandle* output);
};

void ObjectSelection::FUN_1405150c0(ObjectHandle* output)
{
    AllocationContextScope allocation;
    allocation.Enter(0x73);

    SelectionAccess access;
    access.Enter(Lock());
    const uint32_t index = SelectedIndex();
    if (index < Objects().count)
        FUN_1416a7560(output, Objects().Data() + index);
    access.Leave();

    allocation.Leave();
}
}   // namespace f4m_1405150c0

// @f4 0x140515270
namespace f4m_140515270 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140515270 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140515270* FUN_140515270();
};

extern void FUN_141b10d00(void*);

Cls140515270* Cls140515270::FUN_140515270()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140515270

// @f4 0x1405152a0
namespace f4m_1405152a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405152a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405152a0* FUN_1405152a0();
};

extern void FUN_141b10d00(void*);

Cls1405152a0* Cls1405152a0::FUN_1405152a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1405152a0

// @f4 0x1405152d0
namespace f4m_1405152d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405152d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405152d0* FUN_1405152d0();
};

extern void FUN_141b10d00(void*);

Cls1405152d0* Cls1405152d0::FUN_1405152d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1405152d0

// @f4 0x140515300
namespace f4m_140515300 {
void FUN_141b10d00(void*);

void* FUN_140515300(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140515300

// @f4 0x140515330
namespace f4m_140515330 {
class BSTArrayHeapAllocator
{
public:
    void* storage;
    uint32_t capacity;
};

struct BSTArrayCount
{
    uint32_t count;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor
{
    virtual bool Reserve(uint32_t count, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* heap) : allocator(heap) {}
};

struct PointerArray : BSTArrayHeapAllocator
{
    BSTArrayCount count;
    PointerArray* FUN_140515330(uint32_t capacity);
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayCount* count);
bool FUN_141b10d50(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

PointerArray* PointerArray::FUN_140515330(uint32_t capacity)
{
    FUN_141b10fd0(this);
    FUN_141b10d00(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
    FUN_141b10d50(&count, &reserve, capacity, sizeof(void*));
    return this;
}
}   // namespace f4m_140515330

// @f4 0x140515390
namespace f4m_140515390 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140515390 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140515390* FUN_140515390();
};

extern void FUN_141b10d00(void*);

Cls140515390* Cls140515390::FUN_140515390()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140515390

// @f4 0x140515420
namespace f4m_140515420 {
void FUN_141b10d00(void*);

void* FUN_140515420(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140515420

// @f4 0x140515580
namespace f4m_140515580 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned __int64 u20;
	unsigned int u28;
};

void FUN_141b10d00(void*);

Object* FUN_140515580(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	FUN_141b10d00(&apThis->k18);
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_140515580

// @f4 0x1405155c0
namespace f4m_1405155c0 {
// src: PC_PDB_2019 0x1405155c0
extern "C" void FUN_141b41d40(void* self, const char* str);
struct Functor {
    uint8_t name[8];   // +0
    void* val;         // +8
    void* v1;          // +0x10
    void* v2;          // +0x18
    uint8_t flag;      // +0x20
};

void* FUN_1405155c0(Functor* self, const char* name, const char* val, const char* v1, const char* v2)
{
    FUN_141b41d40(&self->name, name);
    self->val = (void*)val;
    self->v1 = (void*)v1;
    self->v2 = (void*)v2;
    self->flag = 0;
    return self;
}
}   // namespace f4m_1405155c0

// @f4 0x140515660
namespace f4m_140515660 {
extern "C" void FUN_1405157d0(void* self);
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct FUN_140515660_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140515660(FUN_140515660_Struct* self)
{
    FUN_1405157d0(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (self->unk08 != nullptr) {
        FUN_141b114b0(self);
        self->unk18 = 0;
    }
    FUN_141b10fc0(&self->unk18);
}
}   // namespace f4m_140515660

// @f4 0x1405156a0
namespace f4m_1405156a0 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1405156a0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSHeadPartPtrArrayScrap::FUN_1405156a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1405156a0

// @f4 0x1405156d0
namespace f4m_1405156d0 {
struct TESNPC;  // TESNPC
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESNPC*, BSScrapArrayAllocator>
struct TESNPCPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1405156d0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESNPCPtrArrayScrap::FUN_1405156d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1405156d0

// @f4 0x140515700
namespace f4m_140515700 {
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

    void FUN_140515700();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140515700()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140515700

// @f4 0x140515730
namespace f4m_140515730 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140515730(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140515730

// @f4 0x140515770
namespace f4m_140515770 {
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

    void FUN_140515770();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140515770()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140515770

// @f4 0x1405157a0
namespace f4m_1405157a0 {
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

    void FUN_1405157a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1405157a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1405157a0

// @f4 0x1405157d0
namespace f4m_1405157d0 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x8];
    RefCounted** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_1405157d0(Object* object)
{
    RefCounted** entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                RefCounted* entry = *entries;
                if (entry != NULL && _InterlockedDecrement(&entry->refCount) == 0)
                    entry->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_1405157d0

// @f4 0x1405158a0
namespace f4m_1405158a0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_1405158a0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_1405158a0

// @f4 0x140515900
namespace f4m_140515900 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140515900();
};

void ObjectStub::FUN_140515900()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140515900

// @f4 0x140515970
namespace f4m_140515970 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140515970(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140515970

// @f4 0x1405159b0
namespace f4m_1405159b0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1405159b0();
};

void ObjectStub::FUN_1405159b0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1405159b0

// @f4 0x140515a00
namespace f4m_140515a00 {
extern "C" void FUN_1405157d0(void* self);
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct FUN_140515660_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140515a00(FUN_140515660_Struct* self)
{
    FUN_1405157d0(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (self->unk08 != nullptr) {
        FUN_141b114b0(self);
        self->unk18 = 0;
    }
    FUN_141b10fc0(&self->unk18);
}
}   // namespace f4m_140515a00

// @f4 0x140515a50
namespace f4m_140515a50 {
class ScrapHeap;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. Owns one block from the engine heap.
class HeapBlockHolder {
public:
    void FUN_140515a50();

    void* block;  // 00
};

// Returns the block to the heap and forgets it.
void HeapBlockHolder::FUN_140515a50()
{
    void* toFree = block;
    if (toFree) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(toFree, false);
        block = 0;
    }
}
}   // namespace f4m_140515a50

// @f4 0x140515ac0
namespace f4m_140515ac0 {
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

    void FUN_140515ac0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140515ac0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140515ac0

// @f4 0x140515af0
namespace f4m_140515af0 {
extern "C" void FUN_141b41e60(void* self);

struct RefCounted_140515af0 {
    virtual void Release(uint32_t flags);
    uint32_t refCount;
};

struct Obj_140515af0 {
    uint64_t unk00;
    void* str08;
    RefCounted_140515af0* ref10;
};

extern "C" void FUN_140515af0(Obj_140515af0* self)
{
    RefCounted_140515af0* ref = self->ref10;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) == 0) {
            ref->Release(1);
        }
    }
    FUN_141b41e60(&self->str08);
    FUN_141b41e60(self);
}
}   // namespace f4m_140515af0

// @f4 0x140515b40
namespace f4m_140515b40 {
void FUN_141c91e10(void*, int);

void* FUN_140515b40(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    FUN_141c91e10(apArg1, aArg2);
    return apArg1;
}
}   // namespace f4m_140515b40

// @f4 0x140515b60
namespace f4m_140515b60 {
void FUN_141c91e10(void*, int);

void* FUN_140515b60(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    FUN_141c91e10(apArg1, aArg2);
    return apArg1;
}
}   // namespace f4m_140515b60

// @f4 0x140515b80
namespace f4m_140515b80 {
void FUN_141c91f50(void* apThis);

void* FUN_140515b80(void* apThis)
{
	FUN_141c91f50(apThis);
	return apThis;
}
}   // namespace f4m_140515b80

// @f4 0x140515ba0
namespace f4m_140515ba0 {
struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};

void FUN_141c91e10(FlaggedObject* self);

FlaggedObject* FUN_140515ba0(FlaggedObject* self, bool value)
{
    self->flag = (uint8_t)value;
    FUN_141c91e10(self);
    return self;
}
}   // namespace f4m_140515ba0

// @f4 0x140515bc0
namespace f4m_140515bc0 {
void FUN_141c91e10(void*, int);

void* FUN_140515bc0(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    FUN_141c91e10(apArg1, aArg2);
    return apArg1;
}
}   // namespace f4m_140515bc0

// @f4 0x140515be0
namespace f4m_140515be0 {
void FUN_141c91f50(void* apThis);

void* FUN_140515be0(void* apThis)
{
	FUN_141c91f50(apThis);
	return apThis;
}
}   // namespace f4m_140515be0

// @f4 0x140515d80
namespace f4m_140515d80 {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped* FUN_1416269a0(void* object);
int FUN_1405165f0(void* handler, void* object, UnkTyped* typed);
int FUN_140515d80(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_1405165f0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140515d80

// @f4 0x140515de0
namespace f4m_140515de0 {
struct ItemForm
{
    typedef bool (*FormPredicate)(ItemForm*);
    FormPredicate* virtualFunctions;
};

struct InventoryList;
struct InventoryStack;
struct InventoryFilter;
struct InventoryResult;

struct InventoryVisitor
{
    InventoryList* inventory;
    int32_t count;
};

void FUN_14015c940(InventoryList* inventory, ItemForm* form, int32_t count,
    InventoryStack* stack, InventoryResult* result, InventoryFilter* filter);

enum VisitResult
{
    ContinueVisit = 1
};

VisitResult FUN_140515de0(InventoryVisitor* visitor, ItemForm* form)
{
    if (form->virtualFunctions[46](form))
    {
        FUN_14015c940(visitor->inventory, form, visitor->count, 0, 0, 0);
    }
    return ContinueVisit;
}
}   // namespace f4m_140515de0

// @f4 0x140515e30
namespace f4m_140515e30 {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

// src: reasoned name. A BSTArray of form pointers on the engine heap.
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

// src: reasoned name. A visitor that collects the forms passing the slot 0x2e test into an array.
class CollectFormsVisitor {
public:
    uint32_t FUN_140515e30(TESForm* form);

    FormArray* forms;  // 00
};

// Appends the form when it passes the test; always asks for the next form.
uint32_t CollectFormsVisitor::FUN_140515e30(TESForm* form)
{
    if (form->PassesCollectTest()) {
        FormArray* array = forms;
        uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                                 sizeof(TESForm*));
        if (index != static_cast<uint32_t>(-1)) {
            new (&static_cast<TESForm**>(array->data)[index]) TESForm*(form);
        }
    }
    return 1;
}
}   // namespace f4m_140515e30

// @f4 0x140515f40
namespace f4m_140515f40 {
// src: RTTI .?AVDefaultMessageBoxCallback@@; slot 1 of its vtable is the message box's answer handler. Its real name is
// not known yet.
class DefaultMessageBoxCallback {
public:
    virtual void FUN_140515f40(uint8_t button);  // vtable slot 1

    uint64_t unk08;
    void (*callback)(uint8_t button);  // 10
};

// Forwards the chosen button to the stored callback, if there is one.
void DefaultMessageBoxCallback::FUN_140515f40(uint8_t button)
{
    if (callback) {
        callback(button);
    }
}
}   // namespace f4m_140515f40
