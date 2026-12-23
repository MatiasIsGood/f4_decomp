// src/f4staging/f4blk_140740000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14074d070
namespace f4m_14074d070 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14074d070(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14074d070

// @f4 0x14074d0f0
namespace f4m_14074d0f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14074d0f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14074d0f0

// @f4 0x14074d180
namespace f4m_14074d180 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14074d180(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14074d180

// @f4 0x14074d1a0
namespace f4m_14074d1a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14074d1a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14074d1a0

// @f4 0x14074d230
namespace f4m_14074d230 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14074d230 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14074d230 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14074d230* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14074d230* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14074d230(void* context, Entry14074d230** item)
{
    EntryManager14074d230* manager = DAT_1438ccfd0;
    Entry14074d230* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14074d230

// @f4 0x14074d280
namespace f4m_14074d280 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14074d280(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14074d280

// @f4 0x14074d350
namespace f4m_14074d350 {
struct Array_14074d350
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int FUN_14074d770(void** item) throw();   // push back
    int FUN_14074d350(void** item);
};

int Array_14074d350::FUN_14074d350(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = FUN_14074d770(item);
    return result;
}
}   // namespace f4m_14074d350

// @f4 0x14074d3f0
namespace f4m_14074d3f0 {
int32_t FUN_14074d3f0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14074d3f0

// @f4 0x14074d440
namespace f4m_14074d440 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_14074d440(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14074d440

// @f4 0x14074d490
namespace f4m_14074d490 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14074d490 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14074d490* FUN_14074d490();
};

extern void FUN_141b10d00(void*);

Cls14074d490* Cls14074d490::FUN_14074d490()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14074d490

// @f4 0x14074d4c0
namespace f4m_14074d4c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14074d4c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14074d4c0* FUN_14074d4c0();
};

extern void FUN_141b10d00(void*);

Cls14074d4c0* Cls14074d4c0::FUN_14074d4c0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14074d4c0

// @f4 0x14074d520
namespace f4m_14074d520 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_14074d520(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_14074d520(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_14074d520

// @f4 0x14074d710
namespace f4m_14074d710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142510ea0(void*, int);

void* FUN_14074d710(void* apArg1, int apArg2)
{
    FUN_142510ea0(apArg1, apArg2);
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
}   // namespace f4m_14074d710

// @f4 0x14074d770
namespace f4m_14074d770 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray_14074d770 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_14074d770(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray_14074d770::FUN_14074d770(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace f4m_14074d770

// @f4 0x14074d7e0
namespace f4m_14074d7e0 {
struct BSTSmartPointerBSPathingDoorBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSPathingDoorBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSPathingDoorBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14074d7e0

// @f4 0x14074d860
namespace f4m_14074d860 {
// src: RTTI (class name)
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    uint32_t* data;             // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_14074d860 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_14074d860(ScrapArray_14074d860* array, uint32_t index, const uint32_t* value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = FUN_141b10e10(&array->base, functor, array->data, array->capacity, index, sizeof(uint32_t));
    if (ok)
    {
        uint32_t* slot = &array->data[index];
        if (slot)
            *slot = *value;
    }
    return ok;
}
}   // namespace f4m_14074d860

// @f4 0x14074d8d0
namespace f4m_14074d8d0 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_14074d8d0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 4);
    return callResult1;
}
}   // namespace f4m_14074d8d0

// @f4 0x14074da80
namespace f4m_14074da80 {
extern uint8_t DAT_142cfeb48[];
extern uint8_t DAT_142cfeda0[];
extern void FUN_140152030(uint64_t);
extern void FUN_14074fa90(void);
extern void FUN_140752970(uint64_t);
extern void FUN_140752a30(uint64_t);
extern void FUN_140754f90(uint64_t);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);
extern void FUN_142514090(uint64_t);

void FUN_14074da80(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cfeb48);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_142cfeda0);
  FUN_14074fa90();
  FUN_140752a30((uint64_t)(argument1 + 0x1a));
  FUN_140752970((uint64_t)(argument1 + 0x14));
  if (argument1[0x10] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x10));
    *(uint32_t *)(argument1 + 0x12) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x12));
  FUN_141b11250((uint64_t)(argument1 + 0x10));
  FUN_140754f90((uint64_t)(argument1 + 6));
  FUN_142514090((uint64_t)(argument1 + 4));
  FUN_140152030((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14074da80

// @f4 0x14074df90
namespace f4m_14074df90 {
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint64_t unk00;
};

void FUN_141b109b0(BSReadWriteLock* lock);
void FUN_14074cd70(void* item, int flag);

struct Slot {
    uint64_t key;
    void* value;
    void* link;
};

struct LockGuard {
    explicit LockGuard(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    void Release() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct Owner {
    uint8_t pad[0xa4];
    uint32_t count;
    uint8_t pad2[0x18];
    Slot* slots;
    uint8_t pad3[0x30];
    BSReadWriteLock lock;
};

void FUN_140153d90(Owner* o, bool b);

inline bool IsEmpty(const Slot* cur, const Slot* end)
{
    return cur < end && cur->link == 0;
}

void FUN_14074df90(Owner* self, bool b)
{
    FUN_140153d90(self, b);
    if (!b) {
        LockGuard guard(&self->lock);
        Slot* it = 0;
        Slot* end = 0;
        if (self->slots) {
            it = self->slots;
            end = self->slots + self->count;
            while (IsEmpty(it, end)) ++it;
        }
        void* item;
        for (;;) {
            Slot* cur = self->slots ? self->slots + self->count : 0;
            if (it == cur) break;
            if (it) item = it->value;
            do ++it;
            while (IsEmpty(it, end));
            FUN_14074cd70(item, 0);
        }
        guard.Release();
    }
}
}   // namespace f4m_14074df90
