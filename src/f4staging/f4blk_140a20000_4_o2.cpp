// src/f4staging/f4blk_140a20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140a24330
namespace f4m_140a24330 {
extern int DAT_145a60ce8;
extern unsigned char DAT_145a60ce0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8790();

void* FUN_140a24330()
{
    if ((DAT_145a60ce8 & 1) == 0)
    {
        DAT_145a60ce8 = DAT_145a60ce8 | 1;
        FUN_141b42740(DAT_145a60ce0, "requestedState");
        FUN_142936bcc(FUN_142bc8790);
    }
    return DAT_145a60ce0;
}
}   // namespace f4m_140a24330

// @f4 0x140a24390
namespace f4m_140a24390 {
extern int DAT_145a60cf8;
extern unsigned char DAT_145a60cf0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8730();

void* FUN_140a24390()
{
    if ((DAT_145a60cf8 & 1) == 0)
    {
        DAT_145a60cf8 = DAT_145a60cf8 | 1;
        FUN_141b42740(DAT_145a60cf0, "None");
        FUN_142936bcc(FUN_142bc8730);
    }
    return DAT_145a60cf0;
}
}   // namespace f4m_140a24390

// @f4 0x140a243f0
namespace f4m_140a243f0 {
extern int DAT_145a60d08;
extern unsigned char DAT_145a60d00[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8740();

void* FUN_140a243f0()
{
    if ((DAT_145a60d08 & 1) == 0)
    {
        DAT_145a60d08 = DAT_145a60d08 | 1;
        FUN_141b42740(DAT_145a60d00, "Standard");
        FUN_142936bcc(FUN_142bc8740);
    }
    return DAT_145a60d00;
}
}   // namespace f4m_140a243f0

// @f4 0x140a24450
namespace f4m_140a24450 {
extern int DAT_145a60d18;
extern unsigned char DAT_145a60d10[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8700();

void* FUN_140a24450()
{
    if ((DAT_145a60d18 & 1) == 0)
    {
        DAT_145a60d18 = DAT_145a60d18 | 1;
        FUN_141b42740(DAT_145a60d10, "Activate");
        FUN_142936bcc(FUN_142bc8700);
    }
    return DAT_145a60d10;
}
}   // namespace f4m_140a24450

// @f4 0x140a244b0
namespace f4m_140a244b0 {
extern int DAT_145a60d28;
extern unsigned char DAT_145a60d20[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8710();

void* FUN_140a244b0()
{
    if ((DAT_145a60d28 & 1) == 0)
    {
        DAT_145a60d28 = DAT_145a60d28 | 1;
        FUN_141b42740(DAT_145a60d20, "Command");
        FUN_142936bcc(FUN_142bc8710);
    }
    return DAT_145a60d20;
}
}   // namespace f4m_140a244b0

// @f4 0x140a24510
namespace f4m_140a24510 {
extern int DAT_145a60d38;
extern unsigned char DAT_145a60d30[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8720();

void* FUN_140a24510()
{
    if ((DAT_145a60d38 & 1) == 0)
    {
        DAT_145a60d38 = DAT_145a60d38 | 1;
        FUN_141b42740(DAT_145a60d30, "Dot");
        FUN_142936bcc(FUN_142bc8720);
    }
    return DAT_145a60d30;
}
}   // namespace f4m_140a24510

// @f4 0x140a24580
namespace f4m_140a24580 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a24580(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a24580

// @f4 0x140a24600
namespace f4m_140a24600 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a24600(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a24600

// @f4 0x140a24690
namespace f4m_140a24690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a24690(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a24690

// @f4 0x140a246e0
namespace f4m_140a246e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a246e0(ManagedObject* const& object)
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
}   // namespace f4m_140a246e0

// @f4 0x140a24760
namespace f4m_140a24760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a24760(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a24760

// @f4 0x140a24780
namespace f4m_140a24780 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a24780(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a24780

// @f4 0x140a247b0
namespace f4m_140a247b0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a247b0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a247b0

// @f4 0x140a24810
namespace f4m_140a24810 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a24810 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a24810(PointerArray_140a24810* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a24810

// @f4 0x140a24950
namespace f4m_140a24950 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a24950(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a24950

// @f4 0x140a249a0
namespace f4m_140a249a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a249a0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a249a0

// @f4 0x140a249f0
namespace f4m_140a249f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a249f0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a249f0

// @f4 0x140a24a40
namespace f4m_140a24a40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a24a40(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a24a40

// @f4 0x140a24a90
namespace f4m_140a24a90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a25080(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60d50;   // the static object
extern LazyResult* DAT_145a60d40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a24a90(LazyArgument* argument)
{
    if (!DAT_145a60d40) {
        DAT_145a60d40 = FUN_140a25080(&DAT_145a60d50, argument);
    }
}
}   // namespace f4m_140a24a90

// @f4 0x140a24ac0
namespace f4m_140a24ac0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a25130(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60dc0;   // the static object
extern LazyResult* DAT_145a60d48;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a24ac0(LazyArgument* argument)
{
    if (!DAT_145a60d48) {
        DAT_145a60d48 = FUN_140a25130(&DAT_145a60dc0, argument);
    }
}
}   // namespace f4m_140a24ac0

// @f4 0x140a24af0
namespace f4m_140a24af0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a25080(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60d50;   // the static object
extern LazyResult* DAT_145a60d40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a24af0(LazyArgument* argument)
{
    if (!DAT_145a60d40) {
        DAT_145a60d40 = FUN_140a25080(&DAT_145a60d50, argument);
    }
}
}   // namespace f4m_140a24af0

// @f4 0x140a24b20
namespace f4m_140a24b20 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a25130(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60dc0;   // the static object
extern LazyResult* DAT_145a60d48;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a24b20(LazyArgument* argument)
{
    if (!DAT_145a60d48) {
        DAT_145a60d48 = FUN_140a25130(&DAT_145a60dc0, argument);
    }
}
}   // namespace f4m_140a24b20

// @f4 0x140a24b50
namespace f4m_140a24b50 {
struct EventSink;

struct EventSinkArray
{
    EventSink** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool FUN_140a24b50(EventSink* const& sink) const;
};

bool EventSinkArray::FUN_140a24b50(EventSink* const& sink) const
{
    const uint32_t size = count;
    int32_t found = -1;
    uint32_t index = 0;
    if (size)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
            {
                break;
            }
            if (*reinterpret_cast<EventSink* const*>(
                    reinterpret_cast<const char*>(entries) + byteOffset) == sink)
            {
                found = index;
            }
            ++index;
            byteOffset += sizeof(EventSink*);
        } while (index < size);
    }
    return found != -1;
}
}   // namespace f4m_140a24b50

// @f4 0x140a24bb0
namespace f4m_140a24bb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a24bb0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a24bb0

// @f4 0x140a24c10
namespace f4m_140a24c10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a24c10(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a24c10

// @f4 0x140a24c70
namespace f4m_140a24c70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a24c70(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a24c70

// @f4 0x140a24cd0
namespace f4m_140a24cd0 {
struct Manager140a24cd0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a24cd0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a24cd0* DAT_145a60d48;
extern Source140a24cd0* DAT_1458cec18;
extern char DAT_145a60dc0[];
Manager140a24cd0* FUN_140a25130(void* storage, void* source);
void FUN_140a26240(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a24cd0(void* item)
{
    Manager140a24cd0* manager = DAT_145a60d48;
    if (manager == NULL)
    {
        manager = FUN_140a25130(DAT_145a60dc0, DAT_1458cec18->data);
        DAT_145a60d48 = manager;
    }
    FUN_140a26240(manager->items, item);
}
}   // namespace f4m_140a24cd0

// @f4 0x140a24d20
namespace f4m_140a24d20 {
struct Manager140a24d20 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a24d20 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a24d20* DAT_145a60d40;
extern Source140a24d20* DAT_1458cec18;
extern char DAT_145a60d50[];
Manager140a24d20* FUN_140a25080(void* storage, void* source);
void FUN_140a26740(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a24d20(void* item)
{
    Manager140a24d20* manager = DAT_145a60d40;
    if (manager == NULL)
    {
        manager = FUN_140a25080(DAT_145a60d50, DAT_1458cec18->data);
        DAT_145a60d40 = manager;
    }
    FUN_140a26740(manager->items, item);
}
}   // namespace f4m_140a24d20

// @f4 0x140a24d90
namespace f4m_140a24d90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a24d90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a24d90

// @f4 0x140a24db0
namespace f4m_140a24db0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a24db0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a24db0

// @f4 0x140a24e00
namespace f4m_140a24e00 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a24e00 {
public:
    BSTEventSource_140a24e00();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a24e00::BSTEventSource_140a24e00() : notifying(false)
{
}
}   // namespace f4m_140a24e00

// @f4 0x140a24e70
namespace f4m_140a24e70 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a24e70 {
public:
    BSTEventSource_140a24e70();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a24e70::BSTEventSource_140a24e70() : notifying(false)
{
}
}   // namespace f4m_140a24e70

// @f4 0x140a24fc0
namespace f4m_140a24fc0 {
// vtable of BSTValueEventSink<HUDRolloverIsCrime> (src: RTTI)
extern const void* const DAT_142d150e0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a24fc0 {
    const void* const* vtable;
    SinkVtableSlot140a24fc0() : vtable(DAT_142d150e0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a24fc0 {
    bool value;
    SinkFlag140a24fc0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a24fc0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a24fc0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDRolloverIsCrime>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDRolloverIsCrime {
public: // members
    BSTValueEventSink_HUDRolloverIsCrime();

    SinkVtableSlot140a24fc0 vtable;
    uint8_t value[1];
    SinkFlag140a24fc0 hasValue;
    SinkFlag140a24fc0 pending;
    uint8_t pad0b[1];
    SinkLock140a24fc0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60d40;
extern char* DAT_145a60d48;
extern uint8_t DAT_145a60d50[];
extern uint8_t DAT_145a60dc0[];
extern char* DAT_1458cec18;
char* FUN_140a25080(void* storage, void* heap);
char* FUN_140a25130(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a26740(void* source, BSTValueEventSink_HUDRolloverIsCrime* sink);
void FUN_140a26240(void* source, BSTValueEventSink_HUDRolloverIsCrime** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDRolloverIsCrime> (registers with the value event source)
BSTValueEventSink_HUDRolloverIsCrime::BSTValueEventSink_HUDRolloverIsCrime()
{
    char* source = DAT_145a60d40;
    if (!source) {
        source = FUN_140a25080(DAT_145a60d50, DAT_1458cec18 + 0x10);
        DAT_145a60d40 = source;
    }
    FUN_140a26740(source + 0x10, this);
    BSTValueEventSink_HUDRolloverIsCrime* self = this;
    char* requests = DAT_145a60d48;
    if (!requests) {
        requests = FUN_140a25130(DAT_145a60dc0, DAT_1458cec18 + 0x10);
        DAT_145a60d48 = requests;
    }
    FUN_140a26240(requests + 0x10, &self);
}
}   // namespace f4m_140a24fc0
