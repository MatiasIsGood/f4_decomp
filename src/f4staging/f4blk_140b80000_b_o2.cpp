// src/f4staging/f4blk_140b80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b8b050
namespace f4m_140b8b050 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapPostRendered_EventPtrArray& array, BSTEventSinkLocalMapPostRendered_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapPostRendered_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8b050

// @f4 0x140b8b0b0
namespace f4m_140b8b0b0 {
// Private type for FUN_140b8b0b0 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140b8b0b0(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140b8b0b0

// @f4 0x140b8b110
namespace f4m_140b8b110 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapRendered_EventPtrArray& array, BSTEventSinkLocalMapRendered_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapRendered_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8b110

// @f4 0x140b8b170
namespace f4m_140b8b170 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b8b170(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b8b170

// @f4 0x140b8b190
namespace f4m_140b8b190 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b8b190(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b8b190

// @f4 0x140b8b1b0
namespace f4m_140b8b1b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b8b1b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b8b1b0

// @f4 0x140b8b240
namespace f4m_140b8b240 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B240 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B240();
};

// Starts unlocked with empty lists.
LockedLists140B8B240::LockedLists140B8B240() : flag(false)
{
}
}   // namespace f4m_140b8b240

// @f4 0x140b8b2b0
namespace f4m_140b8b2b0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B2B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B2B0();
};

// Starts unlocked with empty lists.
LockedLists140B8B2B0::LockedLists140B8B2B0() : flag(false)
{
}
}   // namespace f4m_140b8b2b0

// @f4 0x140b8b320
namespace f4m_140b8b320 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B320 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B320();
};

// Starts unlocked with empty lists.
LockedLists140B8B320::LockedLists140B8B320() : flag(false)
{
}
}   // namespace f4m_140b8b320

// @f4 0x140b8b3f0
namespace f4m_140b8b3f0 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b8b3f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::FUN_140b8b3f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b8b3f0

// @f4 0x140b8b430
namespace f4m_140b8b430 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b8b430();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::FUN_140b8b430()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b8b430

// @f4 0x140b8b470
namespace f4m_140b8b470 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b8b470();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapRendered_EventPtrArray::FUN_140b8b470()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b8b470

// @f4 0x140b8b520
namespace f4m_140b8b520 {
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
void FUN_140b8b520(Object* object) {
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
}   // namespace f4m_140b8b520

// @f4 0x140b8b5c0
namespace f4m_140b8b5c0 {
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
void FUN_140b8b5c0(Object* object) {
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
}   // namespace f4m_140b8b5c0

// @f4 0x140b8b660
namespace f4m_140b8b660 {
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
void FUN_140b8b660(Object* object) {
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
}   // namespace f4m_140b8b660

// @f4 0x140b8b7d0
namespace f4m_140b8b7d0 {
void FUN_140044040(char*, char*, uint32_t);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b8b7d0(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg1) = 0;
    *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    FUN_140044040(arg1, value2, 0);
    return arg1;
}
}   // namespace f4m_140b8b7d0

// @f4 0x140b8b810
namespace f4m_140b8b810 {
extern "C" {
    void FUN_141b42770(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

TargetObject* FUN_140b8b810(TargetObject* self, TargetObject* param_rdx) {
    void* arg_rcx_offset = (void*)((uintptr_t)self + 0x18);
    
    FUN_141b42770(param_rdx, arg_rcx_offset);
    
    return param_rdx;
}
}   // namespace f4m_140b8b810

// @f4 0x140b8b920
namespace f4m_140b8b920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142114350(void*, int);

void* FUN_140b8b920(void* apArg1, int apArg2)
{
    FUN_142114350(apArg1, apArg2);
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
}   // namespace f4m_140b8b920

// @f4 0x140b8b980
namespace f4m_140b8b980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1401dcf80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b8b980(void* apArg1, int apArg2)
{
    FUN_1401dcf80(apArg1, apArg2);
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
}   // namespace f4m_140b8b980

// @f4 0x140b8b9e0
namespace f4m_140b8b9e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyMapMenu;

void FUN_140b85c80(PipboyMapMenu* object);  // PipboyMapMenu's destructor

// src: RTTI (slot 0 of PipboyMapMenu's vtable, .?AVPipboyMapMenu@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyMapMenu* object, unsigned int flags)
{
    FUN_140b85c80(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b8b9e0

// @f4 0x140b8ba40
namespace f4m_140b8ba40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b8ba40(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b8ba40

// @f4 0x140b8baa0
namespace f4m_140b8baa0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b8baa0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b8baa0

// @f4 0x140b8bb00
namespace f4m_140b8bb00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b8bb00(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b8bb00

// @f4 0x140b8bb60
namespace f4m_140b8bb60 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapCameraUpdate_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapCameraUpdate_Event*));
}
}   // namespace f4m_140b8bb60

// @f4 0x140b8bba0
namespace f4m_140b8bba0 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapPostRendered_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapPostRendered_Event*));
}
}   // namespace f4m_140b8bba0

// @f4 0x140b8bbe0
namespace f4m_140b8bbe0 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapRendered_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapRendered_Event*));
}
}   // namespace f4m_140b8bbe0

// @f4 0x140b8bca0
namespace f4m_140b8bca0 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b8bca0

// @f4 0x140b8bcd0
namespace f4m_140b8bcd0 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b8bcd0

// @f4 0x140b8bd00
namespace f4m_140b8bd00 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapRendered_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b8bd00

// @f4 0x140b8bd30
namespace f4m_140b8bd30 {
// Does nothing (an empty override or callback).
void FUN_140b8bd30()
{
}
}   // namespace f4m_140b8bd30

// @f4 0x140b8bd40
namespace f4m_140b8bd40 {
// Does nothing (an empty override or callback).
void FUN_140b8bd40()
{
}
}   // namespace f4m_140b8bd40

// @f4 0x140b8bd50
namespace f4m_140b8bd50 {
// Does nothing (an empty override or callback).
void FUN_140b8bd50()
{
}
}   // namespace f4m_140b8bd50

// @f4 0x140b8bd60
namespace f4m_140b8bd60 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140b8bd60(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140b8bd60

// @f4 0x140b8bd90
namespace f4m_140b8bd90 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140b8bd90(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140b8bd90

// @f4 0x140b8bdc0
namespace f4m_140b8bdc0 {
struct Obj {
    char m_pad_0x0[0x230];
    void* m_value;
};

void* FUN_140b8bdc0(Obj* self) { return self->m_value; }
}   // namespace f4m_140b8bdc0

// @f4 0x140b8bdd0
namespace f4m_140b8bdd0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140b8bdd0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140b8bdd0

// @f4 0x140b8bdf0
namespace f4m_140b8bdf0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140b8bdf0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140b8bdf0

// @f4 0x140b8be10
namespace f4m_140b8be10 {
struct Obj {
    char m_pad_0x0[0x228];
    void* m_value;
};

void* FUN_140b8be10(Obj* self) { return self->m_value; }
}   // namespace f4m_140b8be10

// @f4 0x140b8be20
namespace f4m_140b8be20 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocalMapCameraUpdate_Event*));
}
}   // namespace f4m_140b8be20

// @f4 0x140b8be50
namespace f4m_140b8be50 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocalMapPostRendered_Event*));
}
}   // namespace f4m_140b8be50

// @f4 0x140b8be80
namespace f4m_140b8be80 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapRendered_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocalMapRendered_Event*));
}
}   // namespace f4m_140b8be80

// @f4 0x140b8beb0
namespace f4m_140b8beb0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b8beb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b8beb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b8beb0;
class Unknown140b8beb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b8beb0 {
public:
    virtual ~UnknownSink140b8beb0();
    virtual int ProcessEvent(const UnknownEvent140b8beb0* event, Unknown140b8beb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b8beb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b8beb0*> sinks;
    BSTArray<UnknownSink140b8beb0*> pendingRegisters;
    BSTArray<UnknownSink140b8beb0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140b8beb0(const UnknownEvent140b8beb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b8beb0::FUN_140b8beb0(const UnknownEvent140b8beb0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b8beb0
