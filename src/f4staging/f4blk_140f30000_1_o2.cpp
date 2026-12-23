// src/f4staging/f4blk_140f30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f310e0
namespace f4m_140f310e0 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void* FUN_1424ff1f0();
extern "C" void* FUN_14253b1c0();
extern "C" void* FUN_1425429c0();
extern "C" void FUN_140f37320(void* self, void* arg);
extern "C" void FUN_140f37170(void* self, void* arg);
extern "C" void* DAT_145ac6120;

struct Cls_140f310e0 {
    uint32_t unk00;
    uint8_t unk04[0x44];
    uint32_t unk48;
    uint8_t unk4c[0x4];
    uint32_t unk50;
    uint8_t unk54[0x104];
    uint8_t unk158[0x8];
    uint8_t unk160[0x8];
};

extern "C" void* FUN_140f310e0(Cls_140f310e0* self)
{
    self->unk00 = 0x80000000U;
    FUN_141b10d00(&self->unk48);
    self->unk50 = 0x80000000U;
    FUN_141b10d00(self->unk158);
    uint8_t* rax = self->unk160;
    if (rax != nullptr) {
        DAT_145ac6120 = rax - 0x160;
    } else {
        DAT_145ac6120 = nullptr;
    }
    FUN_140f37320(self, FUN_1424ff1f0());
    FUN_140f37320(self, FUN_14253b1c0());
    FUN_140f37170(&self->unk50, FUN_1425429c0());
    return self;
}
}   // namespace f4m_140f310e0

// @f4 0x140f31180
namespace f4m_140f31180 {
// A part of a table that sets itself up out of line.  src: reasoned
struct TableTail;
void FUN_141b10d00(TableTail* tail);

struct TableTail {
    TableTail() { FUN_141b10d00(this); }

    void* data;
};

// A small table with an inline header.  src: reasoned
struct SmallTable {
    SmallTable() : head(0x80000000) {}

    uint32_t head;
    uint8_t storage[0x44];
    TableTail tail;
};

// A larger table with an inline header.  src: reasoned
struct LargeTable {
    LargeTable() : head(0x80000000) {}

    uint32_t head;
    uint8_t storage[0x104];
    TableTail tail;
};

struct Registry;
extern Registry* DAT_145ac6128;

// Records the one live registry when it is built.  src: reasoned
template <class T>
struct Singleton {
    Singleton() { DAT_145ac6128 = static_cast<T*>(this); }
};

void* FUN_1424ff1f0();
void* FUN_14253b1c0();
void* FUN_1425429c0();
void* FUN_14253fff0();
void FUN_140f37170(LargeTable* table, void* entry);

// Owns two tables of entries and registers the built-in ones.  src: reasoned
struct RegistryBase {
    SmallTable first;
    LargeTable second;
};

struct Registry : RegistryBase, Singleton<Registry> {
    Registry();

    void FUN_140f37320(void* entry);
};

Registry::Registry()
{
    FUN_140f37320(FUN_1424ff1f0());
    FUN_140f37320(FUN_14253b1c0());
    FUN_140f37170(&second, FUN_1425429c0());
    FUN_140f37170(&second, FUN_14253fff0());
}
}   // namespace f4m_140f31180

// @f4 0x140f31230
namespace f4m_140f31230 {
struct BSFixedString { const char* value; };
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b41d70(BSFixedString*, const BSFixedString*);
void FUN_141b41e60(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void FUN_141b11be0(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c54408, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c54408), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { FUN_141b10d00(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) FUN_141b41d70(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { FUN_141b41e60(item++); } while (--remaining);
            }
            FUN_141b11be0(&storage);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6130;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString DAT_146594918;
extern const char DAT_142d479ac[];
const BSFixedString* FUN_140f39710();
const BSFixedString* FUN_140f3a950();
const BSFixedString* FUN_140f3ce80();
const BSFixedString* FUN_1424e7e90();
const BSFixedString* FUN_1424f66f0();
const BSFixedString* FUN_1424ff1f0();
const BSFixedString* FUN_1425028e0();
const BSFixedString* FUN_1425049a0();
const BSFixedString* FUN_14252e3b0();
const BSFixedString* FUN_142539410();
const BSFixedString* FUN_14253b1c0();
const BSFixedString* FUN_14253f280();
const BSFixedString* FUN_142543e70();
const BSFixedString* FUN_1425492f0();
const BSFixedString* FUN_14254b4c0();
const BSFixedString* FUN_142550a50();
const BSFixedString* FUN_142551470();
void FUN_140f35dd0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35ec0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35fb0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f360a0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* FUN_140f31230(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    FUN_141b10d00(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    FUN_141b10d00(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6130 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(FUN_142550a50());
    names.Append(FUN_1425049a0());
    names.Append(FUN_140f3a950());
    names.Append(FUN_140f39710());
    names.Append(FUN_142551470());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(0);
    BufferWriter flagWriter(registry->secondValue, 8);
    flagWriter.WriteCount(0);
    flagWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(0);
    BufferWriter(registry->fourthValue, 8).WriteCount(0);
    void* flagData = StoreFlag(registry->flagValue, true);
    FUN_140f35fb0(registry, FUN_1424ff1f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_14253b1c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f360a0(registry, FUN_1424e7e90(), &DAT_146594918, defaults->names);
    FUN_140f35fb0(registry, FUN_1424f66f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_142539410(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_140f39710(), &DAT_146594918, registry->fourthValue);
    FUN_140f35ec0(registry, FUN_1425049a0(), &DAT_146594918, registry->thirdValue);
    FUN_140f35ec0(registry, FUN_142543e70(), &DAT_146594918, registry->firstValue);
    FUN_140f35dd0(registry, FUN_1425492f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_14252e3b0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_14254b4c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_1425028e0(), &DAT_146594918, registry->secondValue);
    FUN_140f35dd0(registry, FUN_14253f280(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140f3a950(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140f3ce80(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_142550a50(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_142551470(), &DAT_146594918, flagData);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f31230

// @f4 0x140f31c30
namespace f4m_140f31c30 {
struct BSFixedString { const char* value; };
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b41d70(BSFixedString*, const BSFixedString*);
void FUN_141b41e60(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void FUN_141b11be0(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c6ca70, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c6ca70), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { FUN_141b10d00(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) FUN_141b41d70(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { FUN_141b41e60(item++); } while (--remaining);
            }
            FUN_141b11be0(&storage);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6140;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString DAT_146594918;
extern const char DAT_142d479ac[];
const BSFixedString* FUN_140282d10();
const BSFixedString* FUN_140f39710();
const BSFixedString* FUN_140f3ce80();
const BSFixedString* FUN_1424e7e90();
const BSFixedString* FUN_1424f66f0();
const BSFixedString* FUN_1424ff1f0();
const BSFixedString* FUN_1425028e0();
const BSFixedString* FUN_142539410();
const BSFixedString* FUN_14253b1c0();
const BSFixedString* FUN_142543e70();
const BSFixedString* FUN_14254b4c0();
const BSFixedString* FUN_14254d7d0();
const BSFixedString* FUN_14254f8e0();
const BSFixedString* FUN_142550a50();
void FUN_140f35dd0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35ec0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35fb0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f360a0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* FUN_140f31c30(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    FUN_141b10d00(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    FUN_141b10d00(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6140 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(FUN_142550a50());
    names.Append(FUN_140f39710());
    names.Append(FUN_140282d10());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    void* flagData = StoreFlag(registry->fourthValue, false);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    FUN_140f35fb0(registry, FUN_1424ff1f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_14253b1c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f360a0(registry, FUN_1424e7e90(), &DAT_146594918, defaults->names);
    FUN_140f35fb0(registry, FUN_1424f66f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_142539410(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_140f39710(), &DAT_146594918, countData);
    FUN_140f35ec0(registry, FUN_1425028e0(), &DAT_146594918, registry->secondValue);
    FUN_140f35dd0(registry, FUN_14254b4c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_14254f8e0(), &DAT_146594918, flagData);
    FUN_140f35dd0(registry, FUN_140282d10(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_142543e70(), &DAT_146594918, registry->firstValue);
    FUN_140f35dd0(registry, FUN_14254d7d0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140f3ce80(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_142550a50(), &DAT_146594918, DAT_142d479ac);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f31c30
