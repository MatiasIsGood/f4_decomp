// src/f4staging/f4blk_140d40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d44030
namespace f4m_140d44030 {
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

extern Owner* DAT_145a697b0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a697c0;
Owner* FUN_140c2bf30(Pool* pool, Part* part);
void FUN_140d50c40(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140d44030(Item* item)
{
    if (!DAT_145a697b0)
        DAT_145a697b0 = FUN_140c2bf30(&DAT_145a697c0, &DAT_1458cec18->part);
    FUN_140d50c40(&DAT_145a697b0->part, item);
}
}   // namespace f4m_140d44030

// @f4 0x140d44080
namespace f4m_140d44080 {
struct Manager140d44080 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140d44080 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140d44080* DAT_145a66968;
extern Source140d44080* DAT_1458cec18;
extern char DAT_145a669e0[];
Manager140d44080* FUN_140ad6b20(void* storage, void* source);
void FUN_140d51240(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140d44080(void* item)
{
    Manager140d44080* manager = DAT_145a66968;
    if (manager == NULL)
    {
        manager = FUN_140ad6b20(DAT_145a669e0, DAT_1458cec18->data);
        DAT_145a66968 = manager;
    }
    FUN_140d51240(manager->items, item);
}
}   // namespace f4m_140d44080

// @f4 0x140d440d0
namespace f4m_140d440d0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140d43060(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140d43170(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140d440d0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140d43060(list, key, 0, last);
            if (found != 0) {
                FUN_140d43170(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140d43170(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140d440d0

// @f4 0x140d441c0
namespace f4m_140d441c0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d441c0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140d441c0* FUN_140d441c0(UnkObject_140d441c0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d441c0

// @f4 0x140d441f0
namespace f4m_140d441f0 {
void FUN_142936d38(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140d441f0(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = 0;
    FUN_142936d38((arg0 + 0x8), 0, 0x80);
    return arg0;
}
}   // namespace f4m_140d441f0

// @f4 0x140d44220
namespace f4m_140d44220 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44220(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44220

// @f4 0x140d44240
namespace f4m_140d44240 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44240(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44240

// @f4 0x140d44260
namespace f4m_140d44260 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44260(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44260

// @f4 0x140d44280
namespace f4m_140d44280 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44280(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44280

// @f4 0x140d442a0
namespace f4m_140d442a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d442a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d442a0

// @f4 0x140d442c0
namespace f4m_140d442c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d442c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d442c0

// @f4 0x140d442e0
namespace f4m_140d442e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d442e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d442e0

// @f4 0x140d44300
namespace f4m_140d44300 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44300(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44300

// @f4 0x140d44320
namespace f4m_140d44320 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44320(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44320

// @f4 0x140d44340
namespace f4m_140d44340 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44340(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44340

// @f4 0x140d44360
namespace f4m_140d44360 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44360(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44360

// @f4 0x140d44380
namespace f4m_140d44380 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d44380(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d44380

// @f4 0x140d443a0
namespace f4m_140d443a0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d443a0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140d443a0* FUN_140d443a0(UnkObject_140d443a0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d443a0

// @f4 0x140d443d0
namespace f4m_140d443d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d443d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d443d0

// @f4 0x140d443f0
namespace f4m_140d443f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d443f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d443f0

// @f4 0x140d445c0
namespace f4m_140d445c0 {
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
struct LockedLists140D445C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D445C0();
};

// Starts unlocked with empty lists.
LockedLists140D445C0::LockedLists140D445C0() : flag(false)
{
}
}   // namespace f4m_140d445c0

// @f4 0x140d44630
namespace f4m_140d44630 {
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
struct LockedLists140D44630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44630();
};

// Starts unlocked with empty lists.
LockedLists140D44630::LockedLists140D44630() : flag(false)
{
}
}   // namespace f4m_140d44630

// @f4 0x140d446a0
namespace f4m_140d446a0 {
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
struct LockedLists140D446A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D446A0();
};

// Starts unlocked with empty lists.
LockedLists140D446A0::LockedLists140D446A0() : flag(false)
{
}
}   // namespace f4m_140d446a0

// @f4 0x140d44710
namespace f4m_140d44710 {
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
struct LockedLists140D44710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44710();
};

// Starts unlocked with empty lists.
LockedLists140D44710::LockedLists140D44710() : flag(false)
{
}
}   // namespace f4m_140d44710

// @f4 0x140d44780
namespace f4m_140d44780 {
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
struct LockedLists140D44780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44780();
};

// Starts unlocked with empty lists.
LockedLists140D44780::LockedLists140D44780() : flag(false)
{
}
}   // namespace f4m_140d44780

// @f4 0x140d447f0
namespace f4m_140d447f0 {
// FUN_140d447f0: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140d447f0 {
    Array_140d447f0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_140d447f0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140d447f0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140d447f0 {
    Object_140d447f0* FUN_140d447f0();

    Lock_140d447f0  lock;    // 00
    Array_140d447f0 first;   // 08
    Array_140d447f0 second;  // 20
    Array_140d447f0 third;   // 38
    bool            flag;    // 50
};

Object_140d447f0* Object_140d447f0::FUN_140d447f0()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140d447f0::Array_140d447f0();
    second.Array_140d447f0::Array_140d447f0();
    third.Array_140d447f0::Array_140d447f0();
    flag = false;
    return this;
}
}   // namespace f4m_140d447f0

// @f4 0x140d44910
namespace f4m_140d44910 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140d44910(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140d44910

// @f4 0x140d44950
namespace f4m_140d44950 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140d44950(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140d44950

// @f4 0x140d44990
namespace f4m_140d44990 {
extern "C" void FUN_141b42770(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* FUN_140d44990(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    FUN_141b42770(self, other);
    FUN_141b42770(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d44990

// @f4 0x140d44f20
namespace f4m_140d44f20 {
extern "C" void FUN_141b42770(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* FUN_140d44f20(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    FUN_141b42770(self, other);
    FUN_141b42770(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d44f20

// @f4 0x140d44f70
namespace f4m_140d44f70 {
extern "C" void* DAT_142d3bb60[];
extern "C" uint8_t* DAT_145a66960;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a66970[];
extern "C" uint8_t* FUN_140ad6a70(void* guard, uint8_t* arg);
extern "C" void FUN_140d52b00(void* mgrPlus10, void* self);
extern "C" void FUN_140d4b150(void* self);

struct LockFields_140d44f70 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140d44f70() : owningThread(0), lockCount(0) {}
};

struct PadBase_140d44f70 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140d44f70() { flag = 0; }
};

struct EventSink_140d44f70 {
    void* vtbl;
    EventSink_140d44f70() { vtbl = DAT_142d3bb60; }
};

struct EventSource_140d44f70 : EventSink_140d44f70, PadBase_140d44f70 {
    uint8_t pad_mid[0x7];
    LockFields_140d44f70 lock;
    EventSource_140d44f70();
};

// Constructs the 7_BSTValueEventSource_VHUDSubtitleDisplayEvent_6 value event source and registers it with its manager.
// src: reasoned name
EventSource_140d44f70::EventSource_140d44f70()
{
    if (!DAT_145a66960) {
        DAT_145a66960 = FUN_140ad6a70(DAT_145a66970, DAT_1458cec18 + 0x10);
    }
    FUN_140d52b00(DAT_145a66960 + 0x10, this);
    FUN_140d4b150(this);
}
}   // namespace f4m_140d44f70
