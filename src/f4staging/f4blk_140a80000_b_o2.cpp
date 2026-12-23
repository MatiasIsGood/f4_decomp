// src/f4staging/f4blk_140a80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a8b230
namespace f4m_140a8b230 {
// addr: 0x140a8b230
// src: public PC_PDB_2019 0x140a8b230
extern "C" void FUN_1420f0780(void*, const void*);
extern "C" void FUN_1420b9c80(void*, void*, void*);
struct Arr_140a8b230 { unsigned int flags; char pad[4]; void* data; };
struct Val_140a8b230 { void* obj; unsigned int type; unsigned int pad; void* extra; };
void FUN_140a8b230(Arr_140a8b230* self, unsigned int idx, unsigned int n, Val_140a8b230* v) {
    char* base = (self->flags & 0x80000000) ? (char*)self + 8 : (char*)self->data;
    char* p = base + (unsigned long long)idx * 0x38;
    if (n) {
        unsigned long long i = n;
        do {
            if (p) FUN_1420f0780(p, v);
            p += 0x38;
        } while (--i);
    }
    unsigned int t = v->type >> 6;
    if ((unsigned char)t & 1) {
        FUN_1420b9c80(v->obj, v, v->extra);
        v->obj = 0;
    }
    v->type = 0;
}
}   // namespace f4m_140a8b230

// @f4 0x140a8b300
namespace f4m_140a8b300 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a8b300(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b300

// @f4 0x140a8b350
namespace f4m_140a8b350 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a8b350(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b350

// @f4 0x140a8b3a0
namespace f4m_140a8b3a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a8b3a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b3a0

// @f4 0x140a8b3f0
namespace f4m_140a8b3f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a8b3f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b3f0

// @f4 0x140a8b440
namespace f4m_140a8b440 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a8b440(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b440

// @f4 0x140a8b490
namespace f4m_140a8b490 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a8b490(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b490

// @f4 0x140a8b4e0
namespace f4m_140a8b4e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a8b4e0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b4e0

// @f4 0x140a8b530
namespace f4m_140a8b530 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a8b530(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a8b530

// @f4 0x140a8b580
namespace f4m_140a8b580 {
extern unsigned char DAT_145a659d0[];
extern void* DAT_145a65878;
void* FUN_140a8c2a0(void*, void*);

void FUN_140a8b580(void* apArg1)
{
    if (DAT_145a65878 == 0)
    {
        DAT_145a65878 = FUN_140a8c2a0(DAT_145a659d0, apArg1);
    }
}
}   // namespace f4m_140a8b580

// @f4 0x140a8b5b0
namespace f4m_140a8b5b0 {
extern unsigned char DAT_145a65880[];
extern void* DAT_145a65860;
void* FUN_140a8c350(void*, void*);

void FUN_140a8b5b0(void* apArg1)
{
    if (DAT_145a65860 == 0)
    {
        DAT_145a65860 = FUN_140a8c350(DAT_145a65880, apArg1);
    }
}
}   // namespace f4m_140a8b5b0

// @f4 0x140a8b5e0
namespace f4m_140a8b5e0 {
extern unsigned char DAT_145a65960[];
extern void* DAT_145a65870;
void* FUN_140a8c400(void*, void*);

void FUN_140a8b5e0(void* apArg1)
{
    if (DAT_145a65870 == 0)
    {
        DAT_145a65870 = FUN_140a8c400(DAT_145a65960, apArg1);
    }
}
}   // namespace f4m_140a8b5e0

// @f4 0x140a8b610
namespace f4m_140a8b610 {
extern unsigned char DAT_145a658f0[];
extern void* DAT_145a65868;
void* FUN_140a8c4b0(void*, void*);

void FUN_140a8b610(void* apArg1)
{
    if (DAT_145a65868 == 0)
    {
        DAT_145a65868 = FUN_140a8c4b0(DAT_145a658f0, apArg1);
    }
}
}   // namespace f4m_140a8b610

// @f4 0x140a8b640
namespace f4m_140a8b640 {
extern unsigned char DAT_145a659d0[];
extern void* DAT_145a65878;
void* FUN_140a8c2a0(void*, void*);

void FUN_140a8b640(void* apArg1)
{
    if (DAT_145a65878 == 0)
    {
        DAT_145a65878 = FUN_140a8c2a0(DAT_145a659d0, apArg1);
    }
}
}   // namespace f4m_140a8b640

// @f4 0x140a8b670
namespace f4m_140a8b670 {
extern unsigned char DAT_145a65880[];
extern void* DAT_145a65860;
void* FUN_140a8c350(void*, void*);

void FUN_140a8b670(void* apArg1)
{
    if (DAT_145a65860 == 0)
    {
        DAT_145a65860 = FUN_140a8c350(DAT_145a65880, apArg1);
    }
}
}   // namespace f4m_140a8b670

// @f4 0x140a8b6a0
namespace f4m_140a8b6a0 {
extern unsigned char DAT_145a65960[];
extern void* DAT_145a65870;
void* FUN_140a8c400(void*, void*);

void FUN_140a8b6a0(void* apArg1)
{
    if (DAT_145a65870 == 0)
    {
        DAT_145a65870 = FUN_140a8c400(DAT_145a65960, apArg1);
    }
}
}   // namespace f4m_140a8b6a0

// @f4 0x140a8b6d0
namespace f4m_140a8b6d0 {
extern unsigned char DAT_145a658f0[];
extern void* DAT_145a65868;
void* FUN_140a8c4b0(void*, void*);

void FUN_140a8b6d0(void* apArg1)
{
    if (DAT_145a65868 == 0)
    {
        DAT_145a65868 = FUN_140a8c4b0(DAT_145a658f0, apArg1);
    }
}
}   // namespace f4m_140a8b6d0

// @f4 0x140a8b760
namespace f4m_140a8b760 {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventControlsRemappedEvent* a, const BSTEventSinkBSTValueRequestEventControlsRemappedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray& array, BSTEventSinkBSTValueRequestEventControlsRemappedEvent*& key, BSTEventSinkBSTValueRequestEventControlsRemappedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventControlsRemappedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8b760

// @f4 0x140a8b7c0
namespace f4m_140a8b7c0 {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray& array, BSTEventSinkBSTValueRequestEventControlsRemappedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventControlsRemappedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8b7c0

// @f4 0x140a8b820
namespace f4m_140a8b820 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventQuickContainerStateEvent* a, const BSTEventSinkBSTValueRequestEventQuickContainerStateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray& array, BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*& key, BSTEventSinkBSTValueRequestEventQuickContainerStateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8b820

// @f4 0x140a8b880
namespace f4m_140a8b880 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray& array, BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8b880

// @f4 0x140a8b8e0
namespace f4m_140a8b8e0 {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent>*, BSTEventSink<ControlsRemappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkControlsRemappedEventEqualFunctor {
    bool operator()(const BSTEventSinkControlsRemappedEvent* a, const BSTEventSinkControlsRemappedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkControlsRemappedEventPtrArray& array, BSTEventSinkControlsRemappedEvent*& key, BSTEventSinkControlsRemappedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkControlsRemappedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8b8e0

// @f4 0x140a8b940
namespace f4m_140a8b940 {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkControlsRemappedEventPtrArray& array, BSTEventSinkControlsRemappedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkControlsRemappedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8b940

// @f4 0x140a8b9a0
namespace f4m_140a8b9a0 {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<QuickContainerStateEvent>*, BSTEventSink<QuickContainerStateEvent>*>: tells whether two items are the same.
struct BSTEventSinkQuickContainerStateEventEqualFunctor {
    bool operator()(const BSTEventSinkQuickContainerStateEvent* a, const BSTEventSinkQuickContainerStateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkQuickContainerStateEventPtrArray& array, BSTEventSinkQuickContainerStateEvent*& key, BSTEventSinkQuickContainerStateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkQuickContainerStateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8b9a0

// @f4 0x140a8ba00
namespace f4m_140a8ba00 {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkQuickContainerStateEventPtrArray& array, BSTEventSinkQuickContainerStateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkQuickContainerStateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a8ba00

// @f4 0x140a8ba60
namespace f4m_140a8ba60 {
struct Manager140a8ba60 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a8ba60 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a8ba60* DAT_145a65878;
extern Source140a8ba60* DAT_1458cec18;
extern char DAT_145a659d0[];
Manager140a8ba60* FUN_140a8c2a0(void* storage, void* source);
void FUN_140a8e280(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a8ba60(void* item)
{
    Manager140a8ba60* manager = DAT_145a65878;
    if (manager == NULL)
    {
        manager = FUN_140a8c2a0(DAT_145a659d0, DAT_1458cec18->data);
        DAT_145a65878 = manager;
    }
    FUN_140a8e280(manager->items, item);
}
}   // namespace f4m_140a8ba60

// @f4 0x140a8bab0
namespace f4m_140a8bab0 {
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

extern Owner* DAT_145a65860;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65880;
Owner* FUN_140a8c350(Pool* pool, Part* part);
void FUN_140a8e580(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a8bab0(Item* item)
{
    if (!DAT_145a65860)
        DAT_145a65860 = FUN_140a8c350(&DAT_145a65880, &DAT_1458cec18->part);
    FUN_140a8e580(&DAT_145a65860->part, item);
}
}   // namespace f4m_140a8bab0

// @f4 0x140a8bbe0
namespace f4m_140a8bbe0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a8bbe0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a8bbe0

// @f4 0x140a8bc00
namespace f4m_140a8bc00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a8bc00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a8bc00

// @f4 0x140a8bc20
namespace f4m_140a8bc20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a8bc20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a8bc20

// @f4 0x140a8bc40
namespace f4m_140a8bc40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a8bc40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a8bc40

// @f4 0x140a8bc60
namespace f4m_140a8bc60 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x118 bytes inline (count after the inline space).
struct SmallArray118 : public BSTSmallArrayHeapAllocator<0x118>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray118* FUN_140a8bc60(SmallArray118* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140a8bc60

// @f4 0x140a8bd10
namespace f4m_140a8bd10 {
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
struct LockedLists140A8BD10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BD10();
};

// Starts unlocked with empty lists.
LockedLists140A8BD10::LockedLists140A8BD10() : flag(false)
{
}
}   // namespace f4m_140a8bd10

// @f4 0x140a8bd80
namespace f4m_140a8bd80 {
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
struct LockedLists140A8BD80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BD80();
};

// Starts unlocked with empty lists.
LockedLists140A8BD80::LockedLists140A8BD80() : flag(false)
{
}
}   // namespace f4m_140a8bd80

// @f4 0x140a8bdf0
namespace f4m_140a8bdf0 {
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
struct LockedLists140A8BDF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BDF0();
};

// Starts unlocked with empty lists.
LockedLists140A8BDF0::LockedLists140A8BDF0() : flag(false)
{
}
}   // namespace f4m_140a8bdf0

// @f4 0x140a8be60
namespace f4m_140a8be60 {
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
struct LockedLists140A8BE60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BE60();
};

// Starts unlocked with empty lists.
LockedLists140A8BE60::LockedLists140A8BE60() : flag(false)
{
}
}   // namespace f4m_140a8be60

// @f4 0x140a8bed0
namespace f4m_140a8bed0 {
// src: reasoned name. An optional value with its flag at +0xb8.
struct OptionalCopiedFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void FUN_140a8f960(OptionalCopiedFb8* optional, const OptionalCopiedFb8* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedFb8* FUN_140a8bed0(OptionalCopiedFb8* optional, const OptionalCopiedFb8* other)
{
    optional->present = false;
    if (other->present) {
        FUN_140a8f960(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140a8bed0
