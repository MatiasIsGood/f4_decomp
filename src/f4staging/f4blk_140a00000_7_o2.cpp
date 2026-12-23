// src/f4staging/f4blk_140a00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a07190
namespace f4m_140a07190 {
// Does nothing (an empty override or callback).
void FUN_140a07190()
{
}
}   // namespace f4m_140a07190

// @f4 0x140a071a0
namespace f4m_140a071a0 {
enum EffectIconColor
{
    EFFECT_ICON_COLOR_DEFAULT = 0,
    EFFECT_ICON_COLOR_POSITIVE = 1,
    EFFECT_ICON_COLOR_NEGATIVE = 2,
    EFFECT_ICON_COLOR_WARNING = 3
};

enum HUDColorTypes
{
    HUD_COLOR_TYPE_STANDARD = 2,
    HUD_COLOR_TYPE_WARNING = 5
};

class BSGFxShaderFXTarget
{
public:
    void CreateAndSetFiltersToHUD(HUDColorTypes aType, float afBrightness);
    void CreateAndSetFiltersToColor(unsigned int auiR, unsigned int auiG, unsigned int auiB, float afBrightness);
};

class HUDActiveEffectsDisplay
{
private:
    void SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor);
};

extern unsigned int DAT_143805f80;
extern unsigned int DAT_143805f98;
extern unsigned int DAT_143805fb0;
extern unsigned int DAT_143806010;
extern unsigned int DAT_143806028;
extern unsigned int DAT_143806040;

// src: PC_PDB_2019 0x140a071a0
void HUDActiveEffectsDisplay::SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor)
{
    switch (eColor)
    {
    case EFFECT_ICON_COLOR_DEFAULT:
        arClip.CreateAndSetFiltersToHUD(HUD_COLOR_TYPE_STANDARD, 1.0f);
        break;
    case EFFECT_ICON_COLOR_POSITIVE:
        arClip.CreateAndSetFiltersToColor(DAT_143805f80, DAT_143805f98, DAT_143805fb0, 1.0f);
        break;
    case EFFECT_ICON_COLOR_NEGATIVE:
        arClip.CreateAndSetFiltersToColor(DAT_143806010, DAT_143806028, DAT_143806040, 1.0f);
        break;
    case EFFECT_ICON_COLOR_WARNING:
        arClip.CreateAndSetFiltersToHUD(HUD_COLOR_TYPE_WARNING, 1.0f);
        break;
    default:
        break;
    }
}
}   // namespace f4m_140a071a0

// @f4 0x140a07260
namespace f4m_140a07260 {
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
bool FUN_140a07260(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a07260

// @f4 0x140a072e0
namespace f4m_140a072e0 {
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
bool FUN_140a072e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a072e0

// @f4 0x140a07370
namespace f4m_140a07370 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a07370(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a07370

// @f4 0x140a073c0
namespace f4m_140a073c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a073c0(ManagedObject* const& object)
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
}   // namespace f4m_140a073c0

// @f4 0x140a07440
namespace f4m_140a07440 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a07440(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a07440

// @f4 0x140a07460
namespace f4m_140a07460 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a07460(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a07460

// @f4 0x140a07490
namespace f4m_140a07490 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a07490 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a07490(PointerArray_140a07490* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a07490

// @f4 0x140a07660
namespace f4m_140a07660 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a07660(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a07660

// @f4 0x140a076b0
namespace f4m_140a076b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a076b0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a076b0

// @f4 0x140a07700
namespace f4m_140a07700 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a07700(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a07700

// @f4 0x140a07750
namespace f4m_140a07750 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a07750(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a07750

// @f4 0x140a077a0
namespace f4m_140a077a0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a07e50(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a603e0;   // the static object
extern LazyResult* DAT_145a60368;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a077a0(LazyArgument* argument)
{
    if (!DAT_145a60368) {
        DAT_145a60368 = FUN_140a07e50(&DAT_145a603e0, argument);
    }
}
}   // namespace f4m_140a077a0

// @f4 0x140a077d0
namespace f4m_140a077d0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a07f00(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60370;   // the static object
extern LazyResult* DAT_145a60360;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a077d0(LazyArgument* argument)
{
    if (!DAT_145a60360) {
        DAT_145a60360 = FUN_140a07f00(&DAT_145a60370, argument);
    }
}
}   // namespace f4m_140a077d0

// @f4 0x140a07800
namespace f4m_140a07800 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a07e50(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a603e0;   // the static object
extern LazyResult* DAT_145a60368;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a07800(LazyArgument* argument)
{
    if (!DAT_145a60368) {
        DAT_145a60368 = FUN_140a07e50(&DAT_145a603e0, argument);
    }
}
}   // namespace f4m_140a07800

// @f4 0x140a07830
namespace f4m_140a07830 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a07f00(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60370;   // the static object
extern LazyResult* DAT_145a60360;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a07830(LazyArgument* argument)
{
    if (!DAT_145a60360) {
        DAT_145a60360 = FUN_140a07f00(&DAT_145a60370, argument);
    }
}
}   // namespace f4m_140a07830

// @f4 0x140a07860
namespace f4m_140a07860 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a07860(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a07860

// @f4 0x140a078c0
namespace f4m_140a078c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a078c0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a078c0

// @f4 0x140a07920
namespace f4m_140a07920 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a07920(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a07920

// @f4 0x140a07980
namespace f4m_140a07980 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a07980(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a07980

// @f4 0x140a079e0
namespace f4m_140a079e0 {
// 0x140a079e0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60360;
extern "C" char DAT_145a60370;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a07f00(void*, void*);
extern "C" void FUN_140a09170(void*, void*);

void FUN_140a079e0(void* self) {
    void* p = DAT_145a60360;
    if (!p) {
        p = FUN_140a07f00(&DAT_145a60370, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60360 = p;
    }
    FUN_140a09170((char*)p + 0x10, self);
}
}   // namespace f4m_140a079e0

// @f4 0x140a07a30
namespace f4m_140a07a30 {
struct RegistryData
{
    void* lock;
};
struct RegistryKey;
struct RegistryStorage;
struct RegistrySource
{
    void* dispatch;
    uint64_t state;
    RegistryKey* key;
};
struct Registry
{
    void* dispatch;
    uint64_t state;
    RegistryData data;
};
struct RegistryListener;

extern Registry* DAT_145a60368;
extern RegistrySource* DAT_1458cec18;
extern RegistryStorage DAT_145a603e0;

Registry* FUN_140a07e50(RegistryStorage* storage, RegistryKey** key);
void FUN_140a09700(RegistryData* data, RegistryListener* listener);

void FUN_140a07a30(RegistryListener* listener)
{
    Registry* registry = DAT_145a60368;
    if (!registry)
    {
        registry = FUN_140a07e50(&DAT_145a603e0, &DAT_1458cec18->key);
        DAT_145a60368 = registry;
    }
    return FUN_140a09700(&registry->data, listener);
}
}   // namespace f4m_140a07a30

// @f4 0x140a07aa0
namespace f4m_140a07aa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a07aa0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a07aa0* FUN_140a07aa0();
};

extern void FUN_141b10d00(void*);

Cls140a07aa0* Cls140a07aa0::FUN_140a07aa0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140a07aa0

// @f4 0x140a07ad0
namespace f4m_140a07ad0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a07ad0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a07ad0

// @f4 0x140a07af0
namespace f4m_140a07af0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a07af0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a07af0

// @f4 0x140a07b10
namespace f4m_140a07b10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a07b10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a07b10* FUN_140a07b10();
};

extern void FUN_141b10d00(void*);

Cls140a07b10* Cls140a07b10::FUN_140a07b10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140a07b10

// @f4 0x140a07b40
namespace f4m_140a07b40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a07b40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a07b40

// @f4 0x140a07b90
namespace f4m_140a07b90 {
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
struct LockedLists140A07B90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A07B90();
};

// Starts unlocked with empty lists.
LockedLists140A07B90::LockedLists140A07B90() : flag(false)
{
}
}   // namespace f4m_140a07b90

// @f4 0x140a07c00
namespace f4m_140a07c00 {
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
struct LockedLists140A07C00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A07C00();
};

// Starts unlocked with empty lists.
LockedLists140A07C00::LockedLists140A07C00() : flag(false)
{
}
}   // namespace f4m_140a07c00

// @f4 0x140a07c70
namespace f4m_140a07c70 {
// src: reasoned name. An optional value with its flag at +0x20.
struct OptionalCopiedF20 {
    char value[0x20];  // 00
    bool present;       // 20
};

void FUN_140a09f60(OptionalCopiedF20* optional, const OptionalCopiedF20* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF20* FUN_140a07c70(OptionalCopiedF20* optional, const OptionalCopiedF20* other)
{
    optional->present = false;
    if (other->present) {
        FUN_140a09f60(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140a07c70

// @f4 0x140a07d90
namespace f4m_140a07d90 {
// vtable of BSTValueEventSink<PlayerActiveEffectIconsEvent> (src: RTTI)
extern const void* const DAT_142d13968[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a07d90 {
    const void* const* vtable;
    SinkVtableSlot140a07d90() : vtable(DAT_142d13968) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a07d90 {
    bool value;
    SinkFlag140a07d90() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a07d90 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a07d90() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<PlayerActiveEffectIconsEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_PlayerActiveEffectIconsEvent {
public: // members
    BSTValueEventSink_PlayerActiveEffectIconsEvent();

    SinkVtableSlot140a07d90 vtable;
    uint8_t value[0x20];
    SinkFlag140a07d90 hasValue;
    uint8_t pad29[7];
    SinkFlag140a07d90 pending;
    uint8_t pad31[7];
    SinkLock140a07d90 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60368;
extern char* DAT_145a60360;
extern uint8_t DAT_145a603e0[];
extern uint8_t DAT_145a60370[];
extern char* DAT_1458cec18;
char* FUN_140a07e50(void* storage, void* heap);
char* FUN_140a07f00(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a09700(void* source, BSTValueEventSink_PlayerActiveEffectIconsEvent* sink);
void FUN_140a09170(void* source, BSTValueEventSink_PlayerActiveEffectIconsEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<PlayerActiveEffectIconsEvent> (registers with the value event source)
BSTValueEventSink_PlayerActiveEffectIconsEvent::BSTValueEventSink_PlayerActiveEffectIconsEvent()
{
    char* source = DAT_145a60368;
    if (!source) {
        source = FUN_140a07e50(DAT_145a603e0, DAT_1458cec18 + 0x10);
        DAT_145a60368 = source;
    }
    FUN_140a09700(source + 0x10, this);
    BSTValueEventSink_PlayerActiveEffectIconsEvent* self = this;
    char* requests = DAT_145a60360;
    if (!requests) {
        requests = FUN_140a07f00(DAT_145a60370, DAT_1458cec18 + 0x10);
        DAT_145a60360 = requests;
    }
    FUN_140a09170(requests + 0x10, &self);
}
}   // namespace f4m_140a07d90

// @f4 0x140a07fe0
namespace f4m_140a07fe0 {
// src: reasoned name. An optional 0x20-byte value (flag at +0x20) followed by a byte at +0x28.
struct OptionalWithByte_20_28 {
    char value[0x20];      // 00
    bool present;           // 20
    char unk21[0x7];  // 21
    uint8_t trailing;       // 28
};

void FUN_140a09f60(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_20_28* FUN_140a07fe0(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other)
{
    optional->present = false;
    if (other->present) {
        FUN_140a09f60(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140a07fe0
