// src/f4staging/f4blk_140a70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <atomic>

// @f4 0x140a77020
namespace f4m_140a77020 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a77020(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a77020

// @f4 0x140a77070
namespace f4m_140a77070 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a77070(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a77070

// @f4 0x140a770c0
namespace f4m_140a770c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a770c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a770c0

// @f4 0x140a77110
namespace f4m_140a77110 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a77110(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a77110

// @f4 0x140a77160
namespace f4m_140a77160 {
extern unsigned char DAT_145a65290[];
extern void* DAT_145a651a0;
void* FUN_140a77e30(void*, void*);

void FUN_140a77160(void* apArg1)
{
    if (DAT_145a651a0 == 0)
    {
        DAT_145a651a0 = FUN_140a77e30(DAT_145a65290, apArg1);
    }
}
}   // namespace f4m_140a77160

// @f4 0x140a77190
namespace f4m_140a77190 {
extern unsigned char DAT_145a651b0[];
extern void* DAT_145a65190;
void* FUN_140a77ee0(void*, void*);

void FUN_140a77190(void* apArg1)
{
    if (DAT_145a65190 == 0)
    {
        DAT_145a65190 = FUN_140a77ee0(DAT_145a651b0, apArg1);
    }
}
}   // namespace f4m_140a77190

// @f4 0x140a771c0
namespace f4m_140a771c0 {
extern unsigned char DAT_145a65220[];
extern void* DAT_145a65198;
void* FUN_140a77f90(void*, void*);

void FUN_140a771c0(void* apArg1)
{
    if (DAT_145a65198 == 0)
    {
        DAT_145a65198 = FUN_140a77f90(DAT_145a65220, apArg1);
    }
}
}   // namespace f4m_140a771c0

// @f4 0x140a771f0
namespace f4m_140a771f0 {
extern unsigned char DAT_145a65300[];
extern void* DAT_145a651a8;
void* FUN_140a78040(void*, void*);

void FUN_140a771f0(void* apArg1)
{
    if (DAT_145a651a8 == 0)
    {
        DAT_145a651a8 = FUN_140a78040(DAT_145a65300, apArg1);
    }
}
}   // namespace f4m_140a771f0

// @f4 0x140a77220
namespace f4m_140a77220 {
extern unsigned char DAT_145a65290[];
extern void* DAT_145a651a0;
void* FUN_140a77e30(void*, void*);

void FUN_140a77220(void* apArg1)
{
    if (DAT_145a651a0 == 0)
    {
        DAT_145a651a0 = FUN_140a77e30(DAT_145a65290, apArg1);
    }
}
}   // namespace f4m_140a77220

// @f4 0x140a77250
namespace f4m_140a77250 {
extern unsigned char DAT_145a651b0[];
extern void* DAT_145a65190;
void* FUN_140a77ee0(void*, void*);

void FUN_140a77250(void* apArg1)
{
    if (DAT_145a65190 == 0)
    {
        DAT_145a65190 = FUN_140a77ee0(DAT_145a651b0, apArg1);
    }
}
}   // namespace f4m_140a77250

// @f4 0x140a77280
namespace f4m_140a77280 {
extern unsigned char DAT_145a65220[];
extern void* DAT_145a65198;
void* FUN_140a77f90(void*, void*);

void FUN_140a77280(void* apArg1)
{
    if (DAT_145a65198 == 0)
    {
        DAT_145a65198 = FUN_140a77f90(DAT_145a65220, apArg1);
    }
}
}   // namespace f4m_140a77280

// @f4 0x140a772b0
namespace f4m_140a772b0 {
extern unsigned char DAT_145a65300[];
extern void* DAT_145a651a8;
void* FUN_140a78040(void*, void*);

void FUN_140a772b0(void* apArg1)
{
    if (DAT_145a651a8 == 0)
    {
        DAT_145a651a8 = FUN_140a78040(DAT_145a65300, apArg1);
    }
}
}   // namespace f4m_140a772b0

// @f4 0x140a772e0
namespace f4m_140a772e0 {
uint64_t FUN_1420f0a60(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);

void FUN_140a772e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value1 = 0;
    localState1.value2 = 6;
    FUN_1420f0a60(arg1, arg2, 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value5 = localState1.value2;
    if ((static_cast<uint8_t>((value5 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value6 = localState1.value3;
    const uint64_t value7 = localState1.value1;
    FUN_1420b9c80(value7, reinterpret_cast<uintptr_t>(&localState1), value6);
    return;
}
}   // namespace f4m_140a772e0

// @f4 0x140a77340
namespace f4m_140a77340 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* a, const BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*& key, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77340

// @f4 0x140a773a0
namespace f4m_140a773a0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a773a0

// @f4 0x140a77400
namespace f4m_140a77400 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStateEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState* a, const BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*& key, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77400

// @f4 0x140a77460
namespace f4m_140a77460 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77460

// @f4 0x140a774c0
namespace f4m_140a774c0 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDPerkVaultBoySwfDisplayEvent* a, const BSTEventSinkHUDPerkVaultBoySwfDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*& key, BSTEventSinkHUDPerkVaultBoySwfDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a774c0

// @f4 0x140a77520
namespace f4m_140a77520 {
// Private type for FUN_140a77520 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140a77520(PointerArray* self, void* const* candidate)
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
}   // namespace f4m_140a77520

// @f4 0x140a77580
namespace f4m_140a77580 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState>*, BSTEventSink<ShowingPerkVaultBoyState>*>: tells whether two items are the same.
struct BSTEventSinkShowingPerkVaultBoyStateEqualFunctor {
    bool operator()(const BSTEventSinkShowingPerkVaultBoyState* a, const BSTEventSinkShowingPerkVaultBoyState* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkShowingPerkVaultBoyState*& key, BSTEventSinkShowingPerkVaultBoyStateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingPerkVaultBoyState**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77580

// @f4 0x140a775e0
namespace f4m_140a775e0 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkShowingPerkVaultBoyState*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingPerkVaultBoyState**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a775e0

// @f4 0x140a77640
namespace f4m_140a77640 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a651a0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65290;
Owner* FUN_140a77e30(Pool* pool, Part* part);
void FUN_140a79800(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a77640(Item* item)
{
    if (!DAT_145a651a0)
        DAT_145a651a0 = FUN_140a77e30(&DAT_145a65290, &DAT_1458cec18->part);
    FUN_140a79800(&DAT_145a651a0->part, item);
}
}   // namespace f4m_140a77640

// @f4 0x140a77690
namespace f4m_140a77690 {
struct Manager140a77690 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a77690 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a77690* DAT_145a651a8;
extern Source140a77690* DAT_1458cec18;
extern char DAT_145a65300[];
Manager140a77690* FUN_140a78040(void* storage, void* source);
void FUN_140a79b00(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a77690(void* item)
{
    Manager140a77690* manager = DAT_145a651a8;
    if (manager == NULL)
    {
        manager = FUN_140a78040(DAT_145a65300, DAT_1458cec18->data);
        DAT_145a651a8 = manager;
    }
    FUN_140a79b00(manager->items, item);
}
}   // namespace f4m_140a77690

// @f4 0x140a777c0
namespace f4m_140a777c0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* array);
struct HeapArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// src: reasoned name; constructs the heap allocator and array count.
HeapArrayStorage* InitializeHeapArrayStorage(HeapArrayStorage* array)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    return array;
}
}   // namespace f4m_140a777c0

// @f4 0x140a777e0
namespace f4m_140a777e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a777e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a777e0

// @f4 0x140a77800
namespace f4m_140a77800 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a77800(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a77800

// @f4 0x140a77820
namespace f4m_140a77820 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a77820(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a77820

// @f4 0x140a778a0
namespace f4m_140a778a0 {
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
struct LockedLists140A778A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A778A0();
};

// Starts unlocked with empty lists.
LockedLists140A778A0::LockedLists140A778A0() : flag(false)
{
}
}   // namespace f4m_140a778a0

// @f4 0x140a77910
namespace f4m_140a77910 {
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
struct LockedLists140A77910 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A77910();
};

// Starts unlocked with empty lists.
LockedLists140A77910::LockedLists140A77910() : flag(false)
{
}
}   // namespace f4m_140a77910

// @f4 0x140a77980
namespace f4m_140a77980 {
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
struct LockedLists140A77980 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A77980();
};

// Starts unlocked with empty lists.
LockedLists140A77980::LockedLists140A77980() : flag(false)
{
}
}   // namespace f4m_140a77980

// @f4 0x140a779f0
namespace f4m_140a779f0 {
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
struct LockedLists140A779F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A779F0();
};

// Starts unlocked with empty lists.
LockedLists140A779F0::LockedLists140A779F0() : flag(false)
{
}
}   // namespace f4m_140a779f0

// @f4 0x140a77a60
namespace f4m_140a77a60 {
extern uint8_t DAT_142d17cc0[];
void FUN_1420f0490(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
FUN_140a77a60(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  FUN_1420f0490((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d17cc0;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140a77a60

// @f4 0x140a77ad0
namespace f4m_140a77ad0 {
extern "C" void FUN_141b41d70(void* self);

struct Cls_140a77ad0 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13[5];
    uint8_t flag18;
};

extern "C" Cls_140a77ad0* FUN_140a77ad0(Cls_140a77ad0* self, Cls_140a77ad0* src)
{
    self->flag18 = 0;
    if (src->flag18 != 0) {
        FUN_141b41d70(self);
        self->unk08 = src->unk08;
        self->unk10 = src->unk10;
        self->unk11 = src->unk11;
        self->unk12 = src->unk12;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flag18 = 1;
    }
    return self;
}
}   // namespace f4m_140a77ad0

// @f4 0x140a77cf0
namespace f4m_140a77cf0 {
// vtable of BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> (src: RTTI)
extern const void* const DAT_142d17c40[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a77cf0 {
    const void* const* vtable;
    SinkVtableSlot140a77cf0() : vtable(DAT_142d17c40) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a77cf0 {
    bool value;
    SinkFlag140a77cf0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a77cf0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a77cf0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
public: // members
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();

    SinkVtableSlot140a77cf0 vtable;
    uint8_t value[24];
    SinkFlag140a77cf0 hasValue;
    uint8_t pad21[7];
    SinkFlag140a77cf0 pending;
    uint8_t pad29[7];
    SinkLock140a77cf0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a65198;
extern char* DAT_145a651a0;
extern uint8_t DAT_145a65220[];
extern uint8_t DAT_145a65290[];
extern char* DAT_1458cec18;
char* FUN_140a77f90(void* storage, void* heap);
char* FUN_140a77e30(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a7a3f0(void* source, BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent* sink);
void FUN_140a79800(void* source, BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent::BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent()
{
    char* source = DAT_145a65198;
    if (!source) {
        source = FUN_140a77f90(DAT_145a65220, DAT_1458cec18 + 0x10);
        DAT_145a65198 = source;
    }
    FUN_140a7a3f0(source + 0x10, this);
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent* self = this;
    char* requests = DAT_145a651a0;
    if (!requests) {
        requests = FUN_140a77e30(DAT_145a65290, DAT_1458cec18 + 0x10);
        DAT_145a651a0 = requests;
    }
    FUN_140a79800(requests + 0x10, &self);
}
}   // namespace f4m_140a77cf0
