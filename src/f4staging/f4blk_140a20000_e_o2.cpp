// src/f4staging/f4blk_140a20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a2e010
namespace f4m_140a2e010 {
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
bool FUN_140a2e010(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e010

// @f4 0x140a2e090
namespace f4m_140a2e090 {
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
bool FUN_140a2e090(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e090

// @f4 0x140a2e120
namespace f4m_140a2e120 {
struct ResourceEntry
{
    void* unk00;
    uint32_t unk08;
    volatile uint32_t flags;

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ResourceLoader
{
    void FUN_1400041b0(ResourceEntry* entry);
};

struct ResourceManager
{
    // The loader is embedded at +0x100; the fields before it are not used here.
    ResourceLoader* GetLoader() { return reinterpret_cast<ResourceLoader*>(reinterpret_cast<uint8_t*>(this) + 0x100); }

    // Hands the entry to the loader and returns the entry's resulting state.
    uint32_t Process(ResourceEntry* entry)
    {
        GetLoader()->FUN_1400041b0(entry);
        return entry->GetState();
    }
};

extern ResourceManager* DAT_1438ccfd0;

struct PendingVisitor
{
    bool FUN_140a2e120(ResourceEntry*& entry);
};

// Visitor step: entries in state 1 or 2 are handed to the manager's loader; always continues.
bool PendingVisitor::FUN_140a2e120(ResourceEntry*& entry)
{
    ResourceEntry* current = entry;
    ResourceManager* manager = DAT_1438ccfd0;
    uint32_t state = current->GetState();
    if (state == 0x10000000 || state == 0x20000000)
        manager->Process(current);
    return true;
}
}   // namespace f4m_140a2e120

// @f4 0x140a2e170
namespace f4m_140a2e170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a2e170(ManagedObject* const& object)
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
}   // namespace f4m_140a2e170

// @f4 0x140a2e1f0
namespace f4m_140a2e1f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a2e1f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a2e1f0

// @f4 0x140a2e210
namespace f4m_140a2e210 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a2e210(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a2e210

// @f4 0x140a2e2e0
namespace f4m_140a2e2e0 {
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

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a2e2e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e2e0

// @f4 0x140a2e330
namespace f4m_140a2e330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a2e330(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a2e330

// @f4 0x140a2e510
namespace f4m_140a2e510 {
extern "C" void* DAT_142d156f8;
extern "C" void* DAT_142d15748;
extern "C" void* DAT_142d156e0;
extern "C" void* DAT_142d156c8;
extern "C" void* DAT_145a61110;
extern "C" void FUN_140a306a0(void* self, void* sink);
extern "C" void FUN_1420f16d0(void* self);
extern "C" void FUN_140a04fa0(void* self);

struct Cls_140a2e510 {
    uint8_t unk00[0x50];
    uint8_t unk50[0x1a8];
    uint8_t unk1f8[0x60];
    uint8_t unk258[0x60];
    uint8_t unk2b8[0x50];
    uint8_t unk308[0xb0];
    uint8_t unk3b8[0x14];
    uint8_t unk3cc;
};

extern "C" void FUN_140a2e510(Cls_140a2e510* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142d156f8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x50) = &DAT_142d15748;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &DAT_142d156e0;
    void* rcx = DAT_145a61110;
    if (rcx != nullptr) {
        FUN_140a306a0(reinterpret_cast<uint8_t*>(rcx) + 0x10, reinterpret_cast<uint8_t*>(self) + 0x3b8);
    }
    if (self->unk3cc != 0) {
        self->unk3cc = 0;
    }
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &DAT_142d156c8;
    FUN_1420f16d0(reinterpret_cast<uint8_t*>(self) + 0x308);
    FUN_1420f16d0(reinterpret_cast<uint8_t*>(self) + 0x258);
    FUN_1420f16d0(reinterpret_cast<uint8_t*>(self) + 0x1a8);
    FUN_1420f16d0(reinterpret_cast<uint8_t*>(self) + 0xf8);
    FUN_140a04fa0(self);
}
}   // namespace f4m_140a2e510

// @f4 0x140a2e8b0
namespace f4m_140a2e8b0 {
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
bool FUN_140a2e8b0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e8b0

// @f4 0x140a2e930
namespace f4m_140a2e930 {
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
bool FUN_140a2e930(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e930

// @f4 0x140a2e9c0
namespace f4m_140a2e9c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a2e9c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a2e9c0

// @f4 0x140a2e9e0
namespace f4m_140a2e9e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a2e9e0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a2e9e0

// @f4 0x140a2ea30
namespace f4m_140a2ea30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a2ea30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a2ea30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a2ea30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a2ea30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a2ea30(void* context, Entry140a2ea30** item)
{
    EntryManager140a2ea30* manager = DAT_1438ccfd0;
    Entry140a2ea30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a2ea30

// @f4 0x140a2ea80
namespace f4m_140a2ea80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a2ea80(ManagedObject* const& object)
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
}   // namespace f4m_140a2ea80

// @f4 0x140a2eb60
namespace f4m_140a2eb60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a2eb60(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2eb60

// @f4 0x140a2ebb0
namespace f4m_140a2ebb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a2ebb0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2ebb0

// @f4 0x140a2ec00
namespace f4m_140a2ec00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a2ec00(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2ec00

// @f4 0x140a2ec50
namespace f4m_140a2ec50 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_140a2ec50(void* const& key) const;
};

uint32_t PointerArray::FUN_140a2ec50(void* const& key) const
{
    uint32_t position = UINT32_MAX;
    const uint32_t length = count;
    for (uint32_t index = 0; index < length; ++index)
    {
        if (position != UINT32_MAX)
            break;
        if (entries[index] == key)
            position = index;
    }
    return position;
}
}   // namespace f4m_140a2ec50

// @f4 0x140a2eca0
namespace f4m_140a2eca0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a2f2d0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61190;   // the static object
extern LazyResult* DAT_145a61118;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a2eca0(LazyArgument* argument)
{
    if (!DAT_145a61118) {
        DAT_145a61118 = FUN_140a2f2d0(&DAT_145a61190, argument);
    }
}
}   // namespace f4m_140a2eca0

// @f4 0x140a2ecd0
namespace f4m_140a2ecd0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a2f380(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61120;   // the static object
extern LazyResult* DAT_145a61110;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a2ecd0(LazyArgument* argument)
{
    if (!DAT_145a61110) {
        DAT_145a61110 = FUN_140a2f380(&DAT_145a61120, argument);
    }
}
}   // namespace f4m_140a2ecd0

// @f4 0x140a2ed00
namespace f4m_140a2ed00 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a2f2d0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61190;   // the static object
extern LazyResult* DAT_145a61118;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a2ed00(LazyArgument* argument)
{
    if (!DAT_145a61118) {
        DAT_145a61118 = FUN_140a2f2d0(&DAT_145a61190, argument);
    }
}
}   // namespace f4m_140a2ed00

// @f4 0x140a2ed30
namespace f4m_140a2ed30 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a2f380(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61120;   // the static object
extern LazyResult* DAT_145a61110;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a2ed30(LazyArgument* argument)
{
    if (!DAT_145a61110) {
        DAT_145a61110 = FUN_140a2f380(&DAT_145a61120, argument);
    }
}
}   // namespace f4m_140a2ed30

// @f4 0x140a2ed60
namespace f4m_140a2ed60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a2ed60(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2ed60

// @f4 0x140a2edc0
namespace f4m_140a2edc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a2edc0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2edc0

// @f4 0x140a2ee20
namespace f4m_140a2ee20 {
// Private type for FUN_140a2ee20 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140a2ee20(PointerArray* self, void* const* candidate)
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
}   // namespace f4m_140a2ee20

// @f4 0x140a2ee80
namespace f4m_140a2ee80 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a2ee80(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2ee80

// @f4 0x140a2eee0
namespace f4m_140a2eee0 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a61118;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a61190[];

Singleton* FUN_140a2f2d0(void* source, void* descriptor);
void* FUN_140a2fe80(void* object, void* context);

void* FUN_140a2eee0(void* context)
{
    Singleton* singleton = DAT_145a61118;
    if (singleton == NULL)
    {
        singleton = FUN_140a2f2d0(DAT_145a61190, &DAT_1458cec18->unknown010);
        DAT_145a61118 = singleton;
    }
    return FUN_140a2fe80(&singleton->unknown010, context);
}
}   // namespace f4m_140a2eee0

// @f4 0x140a2efa0
namespace f4m_140a2efa0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a2efa0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a2efa0

// @f4 0x140a2efc0
namespace f4m_140a2efc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a2efc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a2efc0
