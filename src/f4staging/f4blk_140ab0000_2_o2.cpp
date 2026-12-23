// src/f4staging/f4blk_140ab0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ab2050
namespace f4m_140ab2050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ab2050(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ab2050

// @f4 0x140ab20d0
namespace f4m_140ab20d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ab20d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ab20d0

// @f4 0x140ab2160
namespace f4m_140ab2160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ab2160(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ab2160

// @f4 0x140ab21b0
namespace f4m_140ab21b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ab21b0(ManagedObject* const& object)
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
}   // namespace f4m_140ab21b0

// @f4 0x140ab2230
namespace f4m_140ab2230 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ab2230(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ab2230

// @f4 0x140ab2250
namespace f4m_140ab2250 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140ab2250(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ab2250

// @f4 0x140ab2380
namespace f4m_140ab2380 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ab2380(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2380

// @f4 0x140ab23d0
namespace f4m_140ab23d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ab23d0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab23d0

// @f4 0x140ab2420
namespace f4m_140ab2420 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ab2420(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2420

// @f4 0x140ab2470
namespace f4m_140ab2470 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ab2470(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2470

// @f4 0x140ab24c0
namespace f4m_140ab24c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ab24c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab24c0

// @f4 0x140ab2510
namespace f4m_140ab2510 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ab2510(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2510

// @f4 0x140ab2560
namespace f4m_140ab2560 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ab2560(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2560

// @f4 0x140ab25b0
namespace f4m_140ab25b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ab25b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab25b0

// @f4 0x140ab2600
namespace f4m_140ab2600 {
extern unsigned char DAT_145a66180[];
extern void* DAT_145a660f8;
void* FUN_140ab3230(void*, void*);

void FUN_140ab2600(void* apArg1)
{
    if (DAT_145a660f8 == 0)
    {
        DAT_145a660f8 = FUN_140ab3230(DAT_145a66180, apArg1);
    }
}
}   // namespace f4m_140ab2600

// @f4 0x140ab2630
namespace f4m_140ab2630 {
extern unsigned char DAT_145a66260[];
extern void* DAT_145a66108;
void* FUN_140ab32e0(void*, void*);

void FUN_140ab2630(void* apArg1)
{
    if (DAT_145a66108 == 0)
    {
        DAT_145a66108 = FUN_140ab32e0(DAT_145a66260, apArg1);
    }
}
}   // namespace f4m_140ab2630

// @f4 0x140ab2660
namespace f4m_140ab2660 {
extern unsigned char DAT_145a66110[];
extern void* DAT_145a660f0;
void* FUN_140ab3390(void*, void*);

void FUN_140ab2660(void* apArg1)
{
    if (DAT_145a660f0 == 0)
    {
        DAT_145a660f0 = FUN_140ab3390(DAT_145a66110, apArg1);
    }
}
}   // namespace f4m_140ab2660

// @f4 0x140ab2690
namespace f4m_140ab2690 {
extern unsigned char DAT_145a661f0[];
extern void* DAT_145a66100;
void* FUN_140ab3440(void*, void*);

void FUN_140ab2690(void* apArg1)
{
    if (DAT_145a66100 == 0)
    {
        DAT_145a66100 = FUN_140ab3440(DAT_145a661f0, apArg1);
    }
}
}   // namespace f4m_140ab2690

// @f4 0x140ab26c0
namespace f4m_140ab26c0 {
extern unsigned char DAT_145a66180[];
extern void* DAT_145a660f8;
void* FUN_140ab3230(void*, void*);

void FUN_140ab26c0(void* apArg1)
{
    if (DAT_145a660f8 == 0)
    {
        DAT_145a660f8 = FUN_140ab3230(DAT_145a66180, apArg1);
    }
}
}   // namespace f4m_140ab26c0

// @f4 0x140ab26f0
namespace f4m_140ab26f0 {
extern unsigned char DAT_145a66260[];
extern void* DAT_145a66108;
void* FUN_140ab32e0(void*, void*);

void FUN_140ab26f0(void* apArg1)
{
    if (DAT_145a66108 == 0)
    {
        DAT_145a66108 = FUN_140ab32e0(DAT_145a66260, apArg1);
    }
}
}   // namespace f4m_140ab26f0

// @f4 0x140ab2720
namespace f4m_140ab2720 {
extern unsigned char DAT_145a66110[];
extern void* DAT_145a660f0;
void* FUN_140ab3390(void*, void*);

void FUN_140ab2720(void* apArg1)
{
    if (DAT_145a660f0 == 0)
    {
        DAT_145a660f0 = FUN_140ab3390(DAT_145a66110, apArg1);
    }
}
}   // namespace f4m_140ab2720

// @f4 0x140ab2750
namespace f4m_140ab2750 {
extern unsigned char DAT_145a661f0[];
extern void* DAT_145a66100;
void* FUN_140ab3440(void*, void*);

void FUN_140ab2750(void* apArg1)
{
    if (DAT_145a66100 == 0)
    {
        DAT_145a66100 = FUN_140ab3440(DAT_145a661f0, apArg1);
    }
}
}   // namespace f4m_140ab2750

// @f4 0x140ab2780
namespace f4m_140ab2780 {
struct ListedObject;

// BSTArray<ListedObject*>.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    static const uint32_t NOT_FOUND = 0xffffffff;

    ListedObject** items() const { return (ListedObject**)data; }

    bool FUN_140ab2780(ListedObject* const& object) const;
};

// Returns whether object is in the array.
bool ObjectPointerArray::FUN_140ab2780(ListedObject* const& object) const
{
    uint32_t index = NOT_FOUND;
    for (uint32_t i = 0; i < size && index == NOT_FOUND; ++i)
    {
        if (items()[i] == object)
            index = i;
    }
    return index != NOT_FOUND;
}
}   // namespace f4m_140ab2780

// @f4 0x140ab27e0
namespace f4m_140ab27e0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab27e0

// @f4 0x140ab2840
namespace f4m_140ab2840 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent* a, const BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray& array, BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*& key, BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2840

// @f4 0x140ab28a0
namespace f4m_140ab28a0 {
struct PointerArray
{
    void** entries;
    size_t capacity;
    uint32_t count;
};

bool FUN_140ab28a0(const PointerArray* array, void* const& sought)
{
    const uint32_t count = array->count;
    int32_t match = -1;
    uint32_t index = 0;
    if (count)
    {
        do
        {
            if (match != -1)
                break;
            if (array->entries[index] == sought)
                match = index;
            ++index;
        } while (index < count);
    }
    return match != -1;
}
}   // namespace f4m_140ab28a0

// @f4 0x140ab2900
namespace f4m_140ab2900 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent>*, BSTEventSink<HUDRolloverStateEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDRolloverStateEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDRolloverStateEvent* a, const BSTEventSinkHUDRolloverStateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDRolloverStateEventPtrArray& array, BSTEventSinkHUDRolloverStateEvent*& key, BSTEventSinkHUDRolloverStateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDRolloverStateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2900

// @f4 0x140ab2960
namespace f4m_140ab2960 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDRolloverStateEventPtrArray& array, BSTEventSinkHUDRolloverStateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDRolloverStateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2960

// @f4 0x140ab29c0
namespace f4m_140ab29c0 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTEventSink<MultiActivateUseRolloverEvent>*>: tells whether two items are the same.
struct BSTEventSinkMultiActivateUseRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkMultiActivateUseRolloverEvent* a, const BSTEventSinkMultiActivateUseRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMultiActivateUseRolloverEventPtrArray& array, BSTEventSinkMultiActivateUseRolloverEvent*& key, BSTEventSinkMultiActivateUseRolloverEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMultiActivateUseRolloverEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab29c0

// @f4 0x140ab2a20
namespace f4m_140ab2a20 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMultiActivateUseRolloverEventPtrArray& array, BSTEventSinkMultiActivateUseRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMultiActivateUseRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2a20

// @f4 0x140ab2a80
namespace f4m_140ab2a80 {
struct Manager140ab2a80 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ab2a80 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ab2a80* DAT_145a660f8;
extern Source140ab2a80* DAT_1458cec18;
extern char DAT_145a66180[];
Manager140ab2a80* FUN_140ab3230(void* storage, void* source);
void FUN_140ab4c00(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ab2a80(void* item)
{
    Manager140ab2a80* manager = DAT_145a660f8;
    if (manager == NULL)
    {
        manager = FUN_140ab3230(DAT_145a66180, DAT_1458cec18->data);
        DAT_145a660f8 = manager;
    }
    FUN_140ab4c00(manager->items, item);
}
}   // namespace f4m_140ab2a80

// @f4 0x140ab2ad0
namespace f4m_140ab2ad0 {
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

extern Owner* DAT_145a66108;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a66260;
Owner* FUN_140ab32e0(Pool* pool, Part* part);
void FUN_140ab4f00(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ab2ad0(Item* item)
{
    if (!DAT_145a66108)
        DAT_145a66108 = FUN_140ab32e0(&DAT_145a66260, &DAT_1458cec18->part);
    FUN_140ab4f00(&DAT_145a66108->part, item);
}
}   // namespace f4m_140ab2ad0

// @f4 0x140ab2c00
namespace f4m_140ab2c00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ab2c00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ab2c00

// @f4 0x140ab2c20
namespace f4m_140ab2c20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ab2c20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ab2c20

// @f4 0x140ab2c40
namespace f4m_140ab2c40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ab2c40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ab2c40

// @f4 0x140ab2c60
namespace f4m_140ab2c60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ab2c60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ab2c60

// @f4 0x140ab2ce0
namespace f4m_140ab2ce0 {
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
struct LockedLists140AB2CE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2CE0();
};

// Starts unlocked with empty lists.
LockedLists140AB2CE0::LockedLists140AB2CE0() : flag(false)
{
}
}   // namespace f4m_140ab2ce0

// @f4 0x140ab2d50
namespace f4m_140ab2d50 {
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
struct LockedLists140AB2D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2D50();
};

// Starts unlocked with empty lists.
LockedLists140AB2D50::LockedLists140AB2D50() : flag(false)
{
}
}   // namespace f4m_140ab2d50

// @f4 0x140ab2dc0
namespace f4m_140ab2dc0 {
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
struct LockedLists140AB2DC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2DC0();
};

// Starts unlocked with empty lists.
LockedLists140AB2DC0::LockedLists140AB2DC0() : flag(false)
{
}
}   // namespace f4m_140ab2dc0

// @f4 0x140ab2e30
namespace f4m_140ab2e30 {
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
struct LockedLists140AB2E30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2E30();
};

// Starts unlocked with empty lists.
LockedLists140AB2E30::LockedLists140AB2E30() : flag(false)
{
}
}   // namespace f4m_140ab2e30

// @f4 0x140ab2ea0
namespace f4m_140ab2ea0 {
// src: reasoned name. An optional value with its flag at +0x28.
struct OptionalCopiedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void FUN_140ab3550(OptionalCopiedF28* optional, const OptionalCopiedF28* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF28* FUN_140ab2ea0(OptionalCopiedF28* optional, const OptionalCopiedF28* other)
{
    optional->present = false;
    if (other->present) {
        FUN_140ab3550(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140ab2ea0
