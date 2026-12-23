// src/f4staging/f4blk_140a00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140a00030
namespace f4m_140a00030 {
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

extern RegistryHost* DAT_1458d0800;  // the host singleton

void FUN_14010d0b0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a00030(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14010d0b0(DAT_1458d0800->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a00030

// @f4 0x140a000b0
namespace f4m_140a000b0 {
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

extern RegistryHost* DAT_1458cf070;  // the host singleton

void FUN_14010ced0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a000b0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14010ced0(DAT_1458cf070->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a000b0

// @f4 0x140a00140
namespace f4m_140a00140 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a00140 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a00140 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a00140* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a00140* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a00140(void* context, Entry140a00140** item)
{
    EntryManager140a00140* manager = DAT_1438ccfd0;
    Entry140a00140* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a00140

// @f4 0x140a00190
namespace f4m_140a00190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a00190(ManagedObject* const& object)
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
}   // namespace f4m_140a00190

// @f4 0x140a00210
namespace f4m_140a00210 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a00210(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a00210

// @f4 0x140a00230
namespace f4m_140a00230 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a00230(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a00230

// @f4 0x140a00260
namespace f4m_140a00260 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a00260 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a00260 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a00260* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a00260* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a00260(void* context, Entry140a00260** item)
{
    EntryManager140a00260* manager = DAT_1458cd0a0;
    Entry140a00260* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a00260

// @f4 0x140a002b0
namespace f4m_140a002b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a002b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a002b0

// @f4 0x140a00310
namespace f4m_140a00310 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140a00310(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140a00310

// @f4 0x140a00330
namespace f4m_140a00330 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a00330(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140a00330

// @f4 0x140a00360
namespace f4m_140a00360 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140a00360(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140a00360

// @f4 0x140a00380
namespace f4m_140a00380 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a00380(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140a00380

// @f4 0x140a003f0
namespace f4m_140a003f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140a003f0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a003f0

// @f4 0x140a00430
namespace f4m_140a00430 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_140a00430(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_140a00430

// @f4 0x140a00470
namespace f4m_140a00470 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140a00470(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a00470

// @f4 0x140a004e0
namespace f4m_140a004e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a004e0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a004e0

// @f4 0x140a00530
namespace f4m_140a00530 {
struct ListEntry;

struct EntryList
{
    ListEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    int32_t FUN_140a00530(ListEntry* const& entry) const;
};

int32_t EntryList::FUN_140a00530(ListEntry* const& entry) const
{
    int32_t foundIndex = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (foundIndex != -1)
        {
            break;
        }
        if (entries[index] == entry)
        {
            foundIndex = index;
        }
    }
    return foundIndex;
}
}   // namespace f4m_140a00530

// @f4 0x140a00580
namespace f4m_140a00580 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a00870(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60080;   // the static object
extern LazyResult* DAT_145a60070;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a00580(LazyArgument* argument)
{
    if (!DAT_145a60070) {
        DAT_145a60070 = FUN_140a00870(&DAT_145a60080, argument);
    }
}
}   // namespace f4m_140a00580

// @f4 0x140a005b0
namespace f4m_140a005b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a00870(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60080;   // the static object
extern LazyResult* DAT_145a60070;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a005b0(LazyArgument* argument)
{
    if (!DAT_145a60070) {
        DAT_145a60070 = FUN_140a00870(&DAT_145a60080, argument);
    }
}
}   // namespace f4m_140a005b0

// @f4 0x140a005e0
namespace f4m_140a005e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a005e0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a005e0

// @f4 0x140a00640
namespace f4m_140a00640 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a00640(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a00640

// @f4 0x140a006a0
namespace f4m_140a006a0 {
// 0x140a006a0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60070;
extern "C" char DAT_145a60080;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a00870(void*, void*);
extern "C" void FUN_140a00df0(void*, void*);

void FUN_140a006a0(void* self) {
    void* p = DAT_145a60070;
    if (!p) {
        p = FUN_140a00870(&DAT_145a60080, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60070 = p;
    }
    FUN_140a00df0((char*)p + 0x10, self);
}
}   // namespace f4m_140a006a0

// @f4 0x140a006f0
namespace f4m_140a006f0 {
// BSTArrayHeapAllocator and BSTArrayBase constructors (not declared in BSTArray.h yet).  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// An array: the heap block first, then the element count.  src: modding community (BSTArray layout)
struct ArrayHolder {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    ArrayHolder* FUN_140a006f0();
};

// Constructs an empty array.
ArrayHolder* ArrayHolder::FUN_140a006f0()
{
    FUN_141b10fd0(&heap);
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_140a006f0

// @f4 0x140a00730
namespace f4m_140a00730 {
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
struct LockedLists140A00730 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A00730();
};

// Starts unlocked with empty lists.
LockedLists140A00730::LockedLists140A00730() : flag(false)
{
}
}   // namespace f4m_140a00730

// @f4 0x140a00940
namespace f4m_140a00940 {
struct BSTEventSinkCompanionMenuEnabled;  // BSTEventSink<CompanionMenuEnabled>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CompanionMenuEnabled>*, BSTArrayHeapAllocator>
struct BSTEventSinkCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a00940();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCompanionMenuEnabledPtrArray::FUN_140a00940()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a00940

// @f4 0x140a009a0
namespace f4m_140a009a0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

void FUN_141b111f0(ArrayStorage* storage) throw();
void FUN_141b10fc0(uint32_t* count) throw();
void FUN_141b11250(ArrayStorage* storage) throw();

struct ManagedArray
{
    ArrayStorage storage;
    uint32_t count;

    __forceinline ~ManagedArray() throw()
    {
        if (storage.entries)
        {
            FUN_141b111f0(&storage);
            count = 0;
        }
        FUN_141b10fc0(&count);
        FUN_141b11250(&storage);
    }
};

struct ArrayBundle
{
    void* owner;
    ManagedArray primary;
    ManagedArray secondary;
    ManagedArray deferred;

    __forceinline ~ArrayBundle() throw() {}
    void FUN_140a009a0();
};

void ArrayBundle::FUN_140a009a0()
{
    this->ArrayBundle::~ArrayBundle();
}
}   // namespace f4m_140a009a0

// @f4 0x140a00a70
namespace f4m_140a00a70 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60070;

struct EventSource140a00a70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a00a70();
};
// BSTEventSource destructor.
void FUN_140a009a0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a00a70::FUN_140a00a70()
{
    FUN_140a009a0(source);
    vftable = DAT_142c4b900;
    DAT_145a60070 = NULL;
}
}   // namespace f4m_140a00a70

// @f4 0x140a00b00
namespace f4m_140a00b00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60070;

struct EventSource140a00b00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a00b00* FUN_140a00b00(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a009a0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a00b00* EventSource140a00b00::FUN_140a00b00(uint32_t flags)
{
    FUN_140a009a0(source);
    vftable = DAT_142c4b900;
    DAT_145a60070 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a00b00

// @f4 0x140a00b70
namespace f4m_140a00b70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a00b70(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a00b70

// @f4 0x140a00bd0
namespace f4m_140a00bd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a00bd0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a00bd0

// @f4 0x140a00c10
namespace f4m_140a00c10 {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;

    void Release()
    {
        const long previousDepth = depth;
        const long remaining = previousDepth - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previousDepth);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

struct StateChange
{
    uint8_t state;
    bool hasState;

    StateChange() : hasState(false) {}
    explicit StateChange(uint8_t state) : state(state), hasState(true) {}
};

struct EventSource;

struct GlobalEventSource
{
    void* sinkVtable;
    void* registration;
    EventSource* Source() { return reinterpret_cast<EventSource*>(this + 1); }
};

struct EventRegistry
{
    void* registryVtable;
    void* registration;
    uint8_t sinks;
};

extern GlobalEventSource* DAT_145a60070;
extern GlobalEventSource DAT_145a60080;
extern EventRegistry* DAT_1458cec18;

GlobalEventSource* FUN_140a00870(GlobalEventSource* source, void* sinks);
void FUN_140a00df0(EventSource* source, const StateChange& change);

inline GlobalEventSource* GetEventSource()
{
    if (!DAT_145a60070)
        DAT_145a60070 = FUN_140a00870(&DAT_145a60080, &DAT_1458cec18->sinks);
    return DAT_145a60070;
}

struct StatePublisher
{
    void* dispatch;
    uint8_t state;
    bool hasState;
    SpinLock lock;

    void FUN_140a00c10();
};

void StatePublisher::FUN_140a00c10()
{
    LockScope guard;
    guard.Enter(&lock);
    if (hasState)
    {
        StateChange change(state);
        FUN_140a00df0(GetEventSource()->Source(), change);
    }
    else
    {
        StateChange change;
        FUN_140a00df0(GetEventSource()->Source(), change);
    }
    guard.Leave();
}
}   // namespace f4m_140a00c10

// @f4 0x140a00ce0
namespace f4m_140a00ce0 {
struct BSTEventSinkCompanionMenuEnabled;  // BSTEventSink<CompanionMenuEnabled>

// BSTArray<BSTEventSink<CompanionMenuEnabled>*, BSTArrayHeapAllocator>
struct BSTEventSinkCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCompanionMenuEnabledPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a00ce0

// @f4 0x140a00d60
namespace f4m_140a00d60 {
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceCompanionMenuEnabled* g_145a60070;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCompanionMenuEnabledSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCompanionMenuEnabledSingleton::KillSDM()
{
    if (g_145a60070) {
        g_145a60070->~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
        g_145a60070 = nullptr;
    }
}
}   // namespace f4m_140a00d60

// @f4 0x140a00d90
namespace f4m_140a00d90 {
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceCompanionMenuEnabled* g_145a60070;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>
struct BSTGlobalEvent_EventSourceCompanionMenuEnabledSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCompanionMenuEnabledSDMBase::KillSDM()
{
    if (g_145a60070) {
        g_145a60070->~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
        g_145a60070 = nullptr;
    }
}
}   // namespace f4m_140a00d90

// @f4 0x140a00dc0
namespace f4m_140a00dc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a00dc0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a00dc0

// @f4 0x140a00df0
namespace f4m_140a00df0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a00df0Functor {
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
        Unknown140a00df0Functor functor;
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

class UnknownEvent140a00df0;
class Unknown140a00df0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a00df0 {
public:
    virtual ~UnknownSink140a00df0();
    virtual int ProcessEvent(const UnknownEvent140a00df0* event, Unknown140a00df0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a00df0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a00df0*> sinks;
    BSTArray<UnknownSink140a00df0*> pendingRegisters;
    BSTArray<UnknownSink140a00df0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a00df0(const UnknownEvent140a00df0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a00df0::FUN_140a00df0(const UnknownEvent140a00df0* event)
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
}   // namespace f4m_140a00df0
